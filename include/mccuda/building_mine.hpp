// Part of Carpenter: the pieces of a mineshaft
MCCUDA_HD_FN bool mine_flooded() const {                        // isInInvalidLocation: in the deep dark, or a liquid around it
    Pos lo{imax(p.box.low.x - 1, bb.low.x), imax(p.box.low.y - 1, bb.low.y), imax(p.box.low.z - 1, bb.low.z)};
    Pos hi{imin(p.box.high.x + 1, bb.high.x), imin(p.box.high.y + 1, bb.high.y), imin(p.box.high.z + 1, bb.high.z)};
    if (l.biome({(lo.x + hi.x) / 2, (lo.y + hi.y) / 2, (lo.z + hi.z) / 2}) == OfficialBiomeId::DEEP_DARK) return true;
    for (int x = lo.x; x <= hi.x; x++) for (int z = lo.z; z <= hi.z; z++) if (l.is({x, lo.y, z}, IS_LIQUID_BLOCK) || l.is({x, hi.y, z}, IS_LIQUID_BLOCK)) return true;
    for (int x = lo.x; x <= hi.x; x++) for (int y = lo.y; y <= hi.y; y++) if (l.is({x, y, lo.z}, IS_LIQUID_BLOCK) || l.is({x, y, hi.z}, IS_LIQUID_BLOCK)) return true;
    for (int z = lo.z; z <= hi.z; z++) for (int y = lo.y; y <= hi.y; y++) if (l.is({lo.x, y, z}, IS_LIQUID_BLOCK) || l.is({hi.x, y, z}, IS_LIQUID_BLOCK)) return true;
    return false;
}
MCCUDA_HD bool sturdy(Pos q, int face) const { return state_is(l.at(q), FACE_STURDY + face); }
MCCUDA_HD void web(float chance, int x, int y, int z) {
    if (!interior(x, y, z) || !(r.next_float() < chance)) return;
    Pos q = world(x, y, z);
    int n = 0;
    for (int d = 0; d < 6 && n < 2; d++) if (bb.holds(go(q, d)) && sturdy(go(q, d), opposite(d))) n++;
    if (n >= 2) put(S(COBWEB), x, y, z);
}
MCCUDA_HD_FN void support(int z) {
    for (int x = 0; x <= 2; x++) if (state_is(get(x, 3, z), IS_AIR)) return;
    box(0, 0, z, 0, 1, z, with(fence(), P_WEST, 1), S(CAVE_AIR), false);
    box(2, 0, z, 2, 1, z, with(fence(), P_EAST, 1), S(CAVE_AIR), false);
    if (r.next_int(4) == 0) {
        box(0, 2, z, 0, 2, z, planks(), S(CAVE_AIR), false);
        box(2, 2, z, 2, 2, z, planks(), S(CAVE_AIR), false);
    } else {
        box(0, 2, z, 2, 2, z, planks(), S(CAVE_AIR), false);
        maybe(0.05f, 1, 2, z - 1, with(S(WALL_TORCH), P_FACING, SOUTH));
        maybe(0.05f, 1, 2, z + 1, with(S(WALL_TORCH), P_FACING, NORTH));
    }
}
MCCUDA_HD_FN void column(int s, Pos q, int from, int to) { for (int y = from; y < to; y++) l.set({q.x, y, q.z}, s); }
MCCUDA_HD_FN void pillar(int x, int y, int z) {                  // down to the ground, or a chain up to the ceiling
    Pos q = world(x, y, z);
    if (!bb.holds(q)) return;
    bool below = true, above = true;
    for (int far = 1; below || above; far++) {
        if (below) {
            Pos d{q.x, q.y - far, q.z};
            bool empty = gives_way(d) && l.block(d) != BlockId::LAVA;
            if (!empty && sturdy(d, UP)) { column(wood(), q, q.y - far + 1, q.y); return; }
            below = far <= 20 && empty && d.y > l.low + 1;
        }
        if (above) {
            Pos u{q.x, q.y + far, q.z};
            bool empty = gives_way(u);
            int b = l.block(u);
            if (!empty && state_is(l.at(u), FACE_CENTER + DOWN) && b != BlockId::SAND && b != BlockId::RED_SAND && b != BlockId::GRAVEL) {
                l.set({q.x, q.y + 1, q.z}, fence());
                column(S(IRON_CHAIN), q, q.y + 2, q.y + far);
                return;
            }
            above = far <= 50 && empty && u.y < l.top_y();
        }
    }
}
MCCUDA_HD void pillars(int z) {
    int b = state_block(planks());
    if (state_block(get(0, -1, z)) == b) pillar(0, -1, z);
    if (state_block(get(2, -1, z)) == b) pillar(2, -1, z);
}
MCCUDA_HD_FN void mine_corridor() {
    if (mine_flooded()) return;
    int length = p.a * 5 - 1;
    box(0, 0, 0, 2, 1, length, S(CAVE_AIR));
    maybe_box(0.8f, 0, 2, 0, 2, 2, length, S(CAVE_AIR), S(CAVE_AIR), false);
    if (p.b & 2) maybe_box(0.6f, 0, 0, 0, 2, 1, length, S(COBWEB), S(CAVE_AIR), false, true);
    for (int section = 0; section < p.a; section++) {
        int z = 2 + section * 5;
        support(z);
        web(0.1f, 0, 2, z - 1); web(0.1f, 2, 2, z - 1); web(0.1f, 0, 2, z + 1); web(0.1f, 2, 2, z + 1);
        web(0.05f, 0, 2, z - 2); web(0.05f, 2, 2, z - 2); web(0.05f, 0, 2, z + 2); web(0.05f, 2, 2, z + 2);
        if (r.next_int(100) == 0) cart(2, 0, z - 1);
        if (r.next_int(100) == 0) cart(0, 0, z + 1);
        if ((p.b & 2) && !(p.b & 4)) {
            int at = z - 1 + r.next_int(3);
            if (bb.holds(world(1, 0, at)) && interior(1, 0, at)) { p.b |= 4; spawner(1, 0, at); }
        }
    }
    for (int x = 0; x <= 2; x++) for (int z = 0; z <= length; z++) {
        if (!interior(x, -1, z)) continue;
        Pos q = world(x, -1, z);
        if (!sturdy(q, UP)) l.set(q, planks());
    }
    pillars(2);
    if (p.a > 1) pillars(length - 2);
    if (p.b & 1) for (int z = 0; z <= length; z++) {
        int floor = get(1, -1, z);
        if (!state_is(floor, IS_AIR) && state_is(floor, IS_SOLID_RENDER)) maybe(interior(1, 0, z) ? 0.7f : 0.9f, 1, 0, z, S(RAIL));
    }
}
MCCUDA_HD_FN void cart(int x, int y, int z) {                    // a minecart with a chest, on a rail
    Pos q = world(x, y, z);
    if (!bb.holds(q) || !l.air(q) || l.air({q.x, q.y - 1, q.z})) return;
    put(with(S(RAIL), P_SHAPE, r.next_boolean() ? PropValue::SHAPE_NORTH_SOUTH : PropValue::SHAPE_EAST_WEST), x, y, z);
    r.next_long();
}
MCCUDA_HD void corner(int x, int y0, int z, int y1) { if (!state_is(get(x, y1 + 1, z), IS_AIR)) box(x, y0, z, x, y1, z, planks(), S(CAVE_AIR), false); }
MCCUDA_HD_FN void mine_crossing() {
    if (mine_flooded()) return;
    Pos a = p.box.low, b = p.box.high;
    int hole = S(CAVE_AIR);
    if (b.y - a.y + 1 > 3) {
        box(a.x + 1, a.y, a.z, b.x - 1, a.y + 2, b.z, hole);
        box(a.x, a.y, a.z + 1, b.x, a.y + 2, b.z - 1, hole);
        box(a.x + 1, b.y - 2, a.z, b.x - 1, b.y, b.z, hole);
        box(a.x, b.y - 2, a.z + 1, b.x, b.y, b.z - 1, hole);
        box(a.x + 1, a.y + 3, a.z + 1, b.x - 1, a.y + 3, b.z - 1, hole);
    } else {
        box(a.x + 1, a.y, a.z, b.x - 1, b.y, b.z, hole);
        box(a.x, a.y, a.z + 1, b.x, b.y, b.z - 1, hole);
    }
    corner(a.x + 1, a.y, a.z + 1, b.y);
    corner(a.x + 1, a.y, b.z - 1, b.y);
    corner(b.x - 1, a.y, a.z + 1, b.y);
    corner(b.x - 1, a.y, b.z - 1, b.y);
    for (int x = a.x; x <= b.x; x++) for (int z = a.z; z <= b.z; z++) {
        if (!interior(x, a.y - 1, z)) continue;
        Pos q{x, a.y - 1, z};
        if (!sturdy(q, UP)) l.set(q, planks());
    }
}
MCCUDA_HD_FN void mine_room() {
    if (mine_flooded()) return;
    Pos a = p.box.low, b = p.box.high;
    box(a.x, a.y + 1, a.z, b.x, imin(a.y + 3, b.y), b.z, S(CAVE_AIR));
    for (int i = 0; i < doors; i++) box(entrances[i].low.x, entrances[i].high.y - 2, entrances[i].low.z, entrances[i].high.x, entrances[i].high.y, entrances[i].high.z, S(CAVE_AIR));
    int x0 = a.x, y0 = a.y + 4, z0 = a.z;
    float dx = static_cast<float>(b.x - x0 + 1), dy = static_cast<float>(b.y - y0 + 1), dz = static_cast<float>(b.z - z0 + 1);
    float mx = x0 + dx / 2.0f, mz = z0 + dz / 2.0f;
    for (int y = y0; y <= b.y; y++) {
        float ny = (y - y0) / dy;
        for (int x = x0; x <= b.x; x++) {
            float nx = (x - mx) / (dx * 0.5f);
            for (int z = z0; z <= b.z; z++) {
                float nz = (z - mz) / (dz * 0.5f);
                if (nx * nx + ny * ny + nz * nz <= 1.05f) put(S(CAVE_AIR), x, y, z);
            }
        }
    }
}
MCCUDA_HD_FN void mine_stairs() {
    if (mine_flooded()) return;
    int hole = S(CAVE_AIR);
    box(0, 5, 0, 2, 7, 1, hole);
    box(0, 0, 7, 2, 2, 8, hole);
    for (int i = 0; i < 5; i++) box(0, 5 - i - (i < 4 ? 1 : 0), 2 + i, 2, 7 - i, 2 + i, hole);
}
