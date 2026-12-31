// Part of Carpenter: the pieces made of the game's saved templates, and the few of one block or so
MCCUDA_HD Pos placed(Pos q, Pos pivot) const { Pos v = piece_place(q, p.mirror, p.turn, pivot); return off(p.at, v.x, v.y, v.z); }
MCCUDA_HD_FN bool put_template(const PieceSettings& c, Pos reference) {
    p.box = piece_box(l.made->pieces[p.what], p.at, p.mirror, p.turn, c.pivot);
    if (!place_piece(l, p.what, p.at, reference, c, r)) return false;
    // jigsaw blocks then turn into what they say they become
    const PieceInfo& info = l.made->pieces[p.what];
    for (int i = 0; i < info.joints; i++) {
        const PieceJoint& j = l.made->joints[info.first_joint + i];
        Pos q = placed({j.x, j.y, j.z}, c.pivot);
        if (bb.holds(q)) l.set(q, j.final_state);
    }
    return true;
}
MCCUDA_HD PieceSettings settings(Pos pivot) const {
    PieceSettings c;
    c.mirror = p.mirror; c.turn = p.turn; c.pivot = pivot; c.box = &bb;
    return c;
}
// Every part of the element of a pool, one on the other
MCCUDA_HD_FN void pool_piece(Pos reference) {
    const PoolElement& e = l.made->elements[p.what];
    if (e.kind == ELEMENT_FEATURE) { place_pool_feature(l, r, e.first, p.at); return; }
    if (e.kind != ELEMENT_PIECES) return;
    StructureRule rule = structure_rule(p.a);
    for (int i = 0; i < e.parts; i++) {
        const PoolPart& part = l.made->parts[e.first + i];
        PieceSettings c;
        c.turn = p.turn; c.box = &bb; c.known_shape = true; c.floods = !rule.dry;
        if (!part.legacy) c.add(STEP_NO_MARKS);
        c.add(STEP_JIGSAW);
        if (part.processors >= 0) c.add(STEP_LIST, part.processors);
        if (!e.rigid) c.add(STEP_TO_SURFACE, WORLD_SURFACE_WG, -1.0f);
        if (part.legacy) c.add(STEP_NO_AIR);
        if (!place_piece(l, part.piece, p.at, reference, c, r)) return;
    }
}
MCCUDA_HD_FN void igloo(Pos reference) {
    bool is_top = p.what == Piece::IGLOO_TOP, middle = p.what == Piece::IGLOO_MIDDLE;
    Pos pivot = is_top ? Pos{3, 5, 5} : middle ? Pos{1, 3, 1} : Pos{3, 6, 7};
    Pos offset = is_top ? Pos{0, 0, 0} : middle ? Pos{2, -3, 4} : Pos{0, -3, -2};
    Pos kept = p.at, door = placed({3 - offset.x, 0, -offset.z}, pivot);
    p.at.y += l.top(WORLD_SURFACE_WG, door.x, door.z) - 90 - 1;
    PieceSettings c = settings(pivot);
    c.floods = false;
    c.add(STEP_NO_MARKS);
    if (put_template(c, reference)) {
        template_marks(pivot);
        if (is_top) {
            Pos q = placed({3, 0, 5}, pivot);
            Pos under{q.x, q.y - 1, q.z};
            if (!l.air(under) && l.block(under) != BlockId::LADDER) l.set(q, S(SNOW_BLOCK));
        }
    }
    p.at = kept;
}
MCCUDA_HD_FN void template_marks(Pos pivot) {
    const PieceInfo& t = l.made->pieces[p.what];
    for (int i = 0; i < t.marks; i++) {
        const PieceMark& m = l.made->marks[t.first_mark + i];
        Pos q = placed({m.x, m.y, m.z}, pivot);
        if (!bb.holds(q)) continue;
        Pos under{q.x, q.y - 1, q.z};
        if (p.kind == PIECE_IGLOO) {
            if (m.kind != MARK_CHEST) continue;
            l.set(q, AIR_STATE);
            if (l.block(under) == BlockId::CHEST) r.next_long();
        } else if (p.kind == PIECE_SHIPWRECK) {
            if ((m.kind == MARK_MAP_CHEST || m.kind == MARK_TREASURE_CHEST || m.kind == MARK_SUPPLY_CHEST) && l.is(under, IS_LOOT_CONTAINER)) r.next_long();
        } else if (p.kind == PIECE_OCEAN_RUIN) {
            if (m.kind == MARK_CHEST) { l.set(q, state_with(S(CHEST), P_WATERLOGGED, l.is(q, IS_WET) ? 1 : 0)); r.next_long(); }
            else if (m.kind == MARK_DROWNED) l.set(q, q.y > l.sea ? AIR_STATE : S(WATER));
        }
    }
}
MCCUDA_HD_FN void shipwreck(Pos reference) {
    bool beached = p.a != 0;
    if (!p.settled) {                        // a small one finds its height when first made
        const int32_t* size = l.made->pieces[p.what].size;
        int low = INT_MAX, sum = 0;
        for (int x = p.at.x; x < p.at.x + size[0]; x++) for (int z = p.at.z; z < p.at.z + size[2]; z++) {
            int h = l.top(beached ? WORLD_SURFACE_WG : OCEAN_FLOOR_WG, x, z);
            sum += h; low = imin(low, h);
        }
        p.at.y = beached ? low - size[1] / 2 - r.next_int(3) : sum / (size[0] * size[2]);
        p.settled = true;
    }
    PieceSettings c = settings({4, 0, 15});
    c.add(STEP_NO_AIR);
    if (put_template(c, reference)) template_marks({4, 0, 15});
}
MCCUDA_HD_FN void ocean_ruin(Pos reference) {
    const int32_t* size = l.made->pieces[p.what].size;
    int y = l.top(OCEAN_FLOOR_WG, p.at.x, p.at.z);
    p.at.y = y;
    Pos far = placed({size[0] - 1, size[1] - 1, size[2] - 1}, {0, 0, 0});
    int lowest = 512, area = 0, top = y - 1;
    for (int x = imin(p.at.x, far.x); x <= imax(p.at.x, far.x); x++) for (int z = imin(p.at.z, far.z); z <= imax(p.at.z, far.z); z++) {
        Pos q{x, y - 1, z};
        while (q.y > l.low + 1 && (l.air(q) || l.is(q, IS_WET) || l.block(q) == BlockId::ICE || l.block(q) == BlockId::PACKED_ICE || l.block(q) == BlockId::BLUE_ICE || l.block(q) == BlockId::FROSTED_ICE)) q.y--;
        lowest = imin(lowest, q.y);
        if (q.y < top - 2) area++;
    }
    if (top - lowest > 2 && area > iabs(p.at.x - far.x) - 2) p.at.y = lowest + 1;
    PieceSettings c = settings({0, 0, 0});
    c.add(STEP_ROT, 0, p.f);
    c.add(STEP_NO_AIR);
    c.add(STEP_LIST, p.a ? RUIN_WARM_RULES : RUIN_COLD_RULES);
    if (put_template(c, reference)) template_marks({0, 0, 0});
}
MCCUDA_HD_FN void nether_fossil(Pos reference) {
    Box box = piece_box(l.made->pieces[p.what], p.at, p.mirror, p.turn, {0, 0, 0});
    bb.add(box);
    PieceSettings c = settings({0, 0, 0});
    c.add(STEP_NO_AIR);
    put_template(c, reference);
    LegacyRandomSource a = LegacyRandomSource::from_seed(l.t->seed);
    Pos m = box.center();
    LegacyRandomSource q = random_at(LegacyPositional::fork(a), m.x, m.y, m.z);
    if (!(next_float(q) < 0.5f)) return;
    int x = box.low.x + q.next_int(box.high.x - box.low.x + 1), z = box.low.z + q.next_int(box.high.z - box.low.z + 1);
    Pos ghast{x, box.low.y, z};
    if (l.air(ghast) && bb.holds(ghast)) l.set(ghast, state_turned(S(DRIED_GHAST), MIRROR_NONE, q.next_int(4)));
}
MCCUDA_HD bool portal_may_replace(Pos q, bool nether) const {
    int b = l.block(q);
    return b != BlockId::AIR && b != BlockId::OBSIDIAN && !l.in(q, TAG_FEATURES_CANNOT_REPLACE) && (nether || b != BlockId::LAVA);
}
MCCUDA_HD void netherrack(Pos q) { if (portal_may_replace(q, p.a == PORTAL_IN_NETHER)) l.set(q, !(p.b & 1) && r.next_float() < 0.07f ? S(MAGMA_BLOCK) : S(NETHERRACK)); }
MCCUDA_HD_FN void drip(Pos q) {
    netherrack(q);
    for (int n = 8; n > 0 && r.next_float() < 0.5f; n--) { q.y--; netherrack(q); }
}
MCCUDA_HD void leaves_above(Pos q) {
    if (r.next_float() < 0.5f && l.block(q) == BlockId::NETHERRACK && l.air({q.x, q.y + 1, q.z})) l.set({q.x, q.y + 1, q.z}, state_with(S(JUNGLE_LEAVES), P_PERSISTENT, 1));
}
MCCUDA_HD_FN void ruined_portal(Pos reference) {
    const int32_t* size = l.made->pieces[p.what].size;
    Pos pivot{size[0] / 2, 0, size[2] / 2};
    Box box = piece_box(l.made->pieces[p.what], p.at, p.mirror, p.turn, pivot);
    if (!bb.holds(box.center())) return;
    bb.add(box);
    bool nether = p.a == PORTAL_IN_NETHER, overgrown = p.b & 4, vines = p.b & 8;
    PieceSettings c = settings(pivot);
    c.add(p.b & 2 ? STEP_NO_MARKS : STEP_NO_AIR);
    c.add(STEP_LIST, portal_rules(p.a == PORTAL_ON_OCEAN_FLOOR, p.b & 1));
    c.add(STEP_AGE, 0, p.f);
    c.add(STEP_LIST, PORTAL_GUARD);
    c.add(STEP_IN_LAVA);
    if (p.b & 16) c.add(STEP_BLACKSTONE);
    put_template(c, reference);
    // netherrack around it
    constexpr float chance[] = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.9f, 0.9f, 0.8f, 0.7f, 0.6f, 0.4f, 0.2f};
    bool follow = p.a == PORTAL_ON_LAND || p.a == PORTAL_ON_OCEAN_FLOOR;
    HeightKind kind = p.a == PORTAL_ON_OCEAN_FLOOR ? OCEAN_FLOOR_WG : WORLD_SURFACE_WG;
    Pos m = box.center();
    int width = (box.high.x - box.low.x + 1 + box.high.z - box.low.z + 1) / 2;
    int extra = r.next_int(imax(1, 8 - width / 2));
    for (int x = m.x - 14; x <= m.x + 14; x++) for (int z = m.z - 14; z <= m.z + 14; z++) {
        int far = imax(0, iabs(x - m.x) + iabs(z - m.z) + extra);
        if (far >= 14 || !(r.next_double() < static_cast<double>(chance[far]))) continue;
        int surface = l.top(kind, x, z) - 1;
        Pos q{x, follow ? surface : imin(box.low.y, surface), z};
        if (iabs(q.y - box.low.y) > 3 || !portal_may_replace(q, nether)) continue;
        netherrack(q);
        if (overgrown) leaves_above(q);
        drip({q.x, q.y - 1, q.z});
    }
    for (int x = box.low.x + 1; x < box.high.x; x++) for (int z = box.low.z + 1; z < box.high.z; z++)
        if (l.block({x, box.low.y, z}) == BlockId::NETHERRACK) drip({x, box.low.y - 1, z});
    if (!vines && !overgrown) return;
    for (int z = box.low.z; z <= box.high.z; z++) for (int y = box.low.y; y <= box.high.y; y++) for (int x = box.low.x; x <= box.high.x; x++) {
        Pos q{x, y, z};
        if (vines) {
            int s = l.at(q);
            if (!state_is(s, IS_AIR) && state_block(s) != BlockId::VINE) {
                constexpr int sides[] = {NORTH, EAST, SOUTH, WEST};
                int d = sides[r.next_int(4)];
                if (l.air(go(q, d)) && state_is(s, FACE_ATTACH + d)) l.set(go(q, d), state_with(S(VINE), side_prop(opposite(d)), 1));
            }
        }
        if (overgrown) leaves_above(q);
    }
}
MCCUDA_HD_FN void buried_treasure() {
    int x = p.box.low.x, z = p.box.low.z;
    for (Pos q{x, l.top(OCEAN_FLOOR_WG, x, z), z}; q.y > l.low; q.y--) {
        int here = l.at(q), under = l.at({x, q.y - 1, z}), b = state_block(under);
        if (b != BlockId::SANDSTONE && b != BlockId::STONE && b != BlockId::ANDESITE && b != BlockId::GRANITE && b != BlockId::DIORITE) continue;
        int h = state_block(here), soft = !state_is(here, IS_AIR) && h != BlockId::WATER && h != BlockId::LAVA ? here : S(SAND);
        for (int d = 0; d < 6; d++) {
            Pos n = go(q, d);
            int s = l.at(n);
            if (!state_is(s, IS_AIR) && !state_is(s, IS_LIQUID_BLOCK)) continue;
            int lower = l.at({n.x, n.y - 1, n.z});
            l.set(n, (state_is(lower, IS_AIR) || state_is(lower, IS_LIQUID_BLOCK)) && d != UP ? under : soft);
        }
        p.box = {q, q};
        chest(q.x, q.y, q.z);
        return;
    }
}
