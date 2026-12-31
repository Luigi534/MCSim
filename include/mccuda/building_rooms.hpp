// The inside of Carpenter: each piece of the game's coded buildings, translated from its postProcess (Minecraft 26.4.1)
MCCUDA_HD_FN void hold_chest_corridor() {
        stones(0, 0, 0, 4, 4, 6, true); small_door(p.a, 1, 1, 0);
        small_door(0, 1, 1, 6); box(3, 1, 2, 3, 1, 4, S(STONE_BRICKS));
        put(S(STONE_BRICK_SLAB), 3, 1, 1); put(S(STONE_BRICK_SLAB), 3, 1, 5); put(S(STONE_BRICK_SLAB), 3, 2, 2); put(S(STONE_BRICK_SLAB), 3, 2, 4);
        for (int z = 2; z <= 4; z++) put(S(STONE_BRICK_SLAB), 2, 1, z);
        if (!p.b && bb.holds(world(3, 2, 3))) { p.b = 1; chest(3, 2, 3); }
}
MCCUDA_HD_FN void hold_filler_corridor() {
        for (int i = 0; i < p.a; i++) {
            put(S(STONE_BRICKS), 0, 0, i); put(S(STONE_BRICKS), 1, 0, i); put(S(STONE_BRICKS), 2, 0, i); put(S(STONE_BRICKS), 3, 0, i); put(S(STONE_BRICKS), 4, 0, i);
            for (int y = 1; y <= 3; y++) {
                put(S(STONE_BRICKS), 0, y, i); put(S(CAVE_AIR), 1, y, i); put(S(CAVE_AIR), 2, y, i); put(S(CAVE_AIR), 3, y, i); put(S(STONE_BRICKS), 4, y, i);
            }
            put(S(STONE_BRICKS), 0, 4, i); put(S(STONE_BRICKS), 1, 4, i); put(S(STONE_BRICKS), 2, 4, i); put(S(STONE_BRICKS), 3, 4, i); put(S(STONE_BRICKS), 4, 4, i);
        }
}
MCCUDA_HD_FN void hold_five_crossing() {
        stones(0, 0, 0, 9, 8, 10, true); small_door(p.a, 4, 3, 0);
        if (p.b & 1) box(0, 3, 1, 0, 5, 3, S(CAVE_AIR));
        if (p.b & 4) box(9, 3, 1, 9, 5, 3, S(CAVE_AIR));
        if (p.b & 2) box(0, 5, 7, 0, 7, 9, S(CAVE_AIR));
        if (p.b & 8) box(9, 5, 7, 9, 7, 9, S(CAVE_AIR));
        box(5, 1, 10, 7, 3, 10, S(CAVE_AIR)); stones(1, 2, 1, 8, 2, 6); stones(4, 1, 5, 4, 4, 9); stones(8, 1, 5, 8, 4, 9); stones(1, 4, 7, 3, 4, 9);
        stones(1, 3, 5, 3, 3, 6); box(1, 3, 4, 3, 3, 4, S(SMOOTH_STONE_SLAB)); box(1, 4, 6, 3, 4, 6, S(SMOOTH_STONE_SLAB)); stones(5, 1, 7, 7, 1, 8);
        box(5, 1, 9, 7, 1, 9, S(SMOOTH_STONE_SLAB)); box(5, 2, 7, 7, 2, 7, S(SMOOTH_STONE_SLAB)); box(4, 5, 7, 4, 5, 9, S(SMOOTH_STONE_SLAB));
        box(8, 5, 7, 8, 5, 9, S(SMOOTH_STONE_SLAB));
        box(5, 5, 7, 7, 5, 9, with(S(SMOOTH_STONE_SLAB), P_TYPE, PropValue::TYPE_DOUBLE), with(S(SMOOTH_STONE_SLAB), P_TYPE, PropValue::TYPE_DOUBLE));
        put(with(S(WALL_TORCH), P_FACING, SOUTH), 6, 5, 6);
}
MCCUDA_HD_FN void hold_left_turn() {
        stones(0, 0, 0, 4, 4, 4, true); small_door(p.a, 1, 1, 0); int orientation = p.facing;
        if (orientation != NORTH && orientation != EAST) {
            box(4, 1, 1, 4, 3, 3, S(CAVE_AIR));
        } else { box(0, 1, 1, 0, 3, 3, S(CAVE_AIR)); }
}
MCCUDA_HD_FN void hold_library() {
        bool isTall = p.box.high.y - p.box.low.y + 1 > 6;
    int currentHeight = 11;
        if (!isTall) currentHeight = 6;
        stones(0, 0, 0, 13, currentHeight - 1, 14, true); small_door(p.a, 4, 1, 0);
        maybe_box(0.07f, 2, 1, 1, 11, 4, 13, S(COBWEB), S(COBWEB), false);
        int bookLeft = 1;
        int bookRight = 12;
        for (int d = 1; d <= 13; d++) {
            if ((d - 1) % 4 == 0) {
                box(1, 1, d, 1, 4, d, S(OAK_PLANKS)); box(12, 1, d, 12, 4, d, S(OAK_PLANKS)); put(with(S(WALL_TORCH), P_FACING, EAST), 2, 3, d);
                put(with(S(WALL_TORCH), P_FACING, WEST), 11, 3, d);
                if (isTall) { box(1, 6, d, 1, 9, d, S(OAK_PLANKS)); box(12, 6, d, 12, 9, d, S(OAK_PLANKS)); }
            } else {
                box(1, 1, d, 1, 4, d, S(BOOKSHELF)); box(12, 1, d, 12, 4, d, S(BOOKSHELF));
                if (isTall) { box(1, 6, d, 1, 9, d, S(BOOKSHELF)); box(12, 6, d, 12, 9, d, S(BOOKSHELF)); }
            }
        }
        for (int d = 3; d < 12; d += 2) { box(3, 1, d, 4, 3, d, S(BOOKSHELF)); box(6, 1, d, 7, 3, d, S(BOOKSHELF)); box(9, 1, d, 10, 3, d, S(BOOKSHELF)); }
        if (isTall) {
            box(1, 5, 1, 3, 5, 13, S(OAK_PLANKS)); box(10, 5, 1, 12, 5, 13, S(OAK_PLANKS)); box(4, 5, 1, 9, 5, 2, S(OAK_PLANKS));
            box(4, 5, 12, 9, 5, 13, S(OAK_PLANKS)); put(S(OAK_PLANKS), 9, 5, 11); put(S(OAK_PLANKS), 8, 5, 11); put(S(OAK_PLANKS), 9, 5, 10);
            int weFence = with(with(S(OAK_FENCE), P_WEST, 1), P_EAST, 1);
            int nsFence = with(with(S(OAK_FENCE), P_NORTH, 1), P_SOUTH, 1);
            box(3, 6, 3, 3, 6, 11, nsFence); box(10, 6, 3, 10, 6, 9, nsFence); box(4, 6, 2, 9, 6, 2, weFence); box(4, 6, 12, 7, 6, 12, weFence);
            put(with(with(S(OAK_FENCE), P_NORTH, 1), P_EAST, 1), 3, 6, 2); put(with(with(S(OAK_FENCE), P_SOUTH, 1), P_EAST, 1), 3, 6, 12);
            put(with(with(S(OAK_FENCE), P_NORTH, 1), P_WEST, 1), 10, 6, 2);
            for (int i = 0; i <= 2; i++) {
                put(with(with(S(OAK_FENCE), P_SOUTH, 1), P_WEST, 1), 8 + i, 6, 12 - i);
                if (i != 2) put(with(with(S(OAK_FENCE), P_NORTH, 1), P_EAST, 1), 8 + i, 6, 11 - i);
            }
            int ladder = with(S(LADDER), P_FACING, SOUTH);
            put(ladder, 10, 1, 13); put(ladder, 10, 2, 13); put(ladder, 10, 3, 13); put(ladder, 10, 4, 13); put(ladder, 10, 5, 13); put(ladder, 10, 6, 13);
            put(ladder, 10, 7, 13);
            int x = 7;
            int z = 7;
            int eFence = with(S(OAK_FENCE), P_EAST, 1);
            put(eFence, 6, 9, 7);
            int wFence = with(S(OAK_FENCE), P_WEST, 1);
            put(wFence, 7, 9, 7); put(eFence, 6, 8, 7); put(wFence, 7, 8, 7);
            int nsweFence = with(with(nsFence, P_WEST, 1), P_EAST, 1);
            put(nsweFence, 6, 7, 7); put(nsweFence, 7, 7, 7); put(eFence, 5, 7, 7); put(wFence, 8, 7, 7); put(with(eFence, P_NORTH, 1), 6, 7, 6);
            put(with(eFence, P_SOUTH, 1), 6, 7, 8); put(with(wFence, P_NORTH, 1), 7, 7, 6); put(with(wFence, P_SOUTH, 1), 7, 7, 8);
            int torch = S(TORCH);
            put(torch, 5, 8, 7); put(torch, 8, 8, 7); put(torch, 6, 8, 6); put(torch, 6, 8, 8); put(torch, 7, 8, 6); put(torch, 7, 8, 8);
        }
        chest(3, 3, 5);
        if (isTall) { put(S(CAVE_AIR), 12, 9, 1); chest(12, 8, 1); }
}
MCCUDA_HD_FN void hold_portal_room() {
        stones(0, 0, 0, 10, 7, 15); small_door(3, 4, 1, 0);
        int y = 6;
        stones(1, 6, 1, 1, 6, 14); stones(9, 6, 1, 9, 6, 14); stones(2, 6, 1, 8, 6, 2); stones(2, 6, 14, 8, 6, 14); stones(1, 1, 1, 2, 1, 4);
        stones(8, 1, 1, 9, 1, 4); box(1, 1, 1, 1, 1, 3, S(LAVA)); box(9, 1, 1, 9, 1, 3, S(LAVA)); stones(3, 1, 8, 7, 1, 12); box(4, 1, 9, 6, 1, 11, S(LAVA));
        int nsBars = with(with(S(IRON_BARS), P_NORTH, 1), P_SOUTH, 1);
        int weBars = with(with(S(IRON_BARS), P_WEST, 1), P_EAST, 1);
        for (int z = 3; z < 14; z += 2) { box(0, 3, z, 0, 4, z, nsBars); box(10, 3, z, 10, 4, z, nsBars); }
        for (int x = 2; x < 9; x += 2) box(x, 3, 15, x, 4, 15, weBars);
        int blockState = with(S(STONE_BRICK_STAIRS), P_FACING, NORTH);
        stones(4, 1, 5, 6, 1, 7); stones(4, 2, 6, 6, 2, 7); stones(4, 3, 7, 6, 3, 7);
        for (int x = 4; x <= 6; x++) { put(blockState, x, 1, 4); put(blockState, x, 2, 5); put(blockState, x, 3, 6); }
        int northFrame = with(S(END_PORTAL_FRAME), P_FACING, NORTH);
        int southFrame = with(S(END_PORTAL_FRAME), P_FACING, SOUTH);
        int eastFrame = with(S(END_PORTAL_FRAME), P_FACING, EAST);
        int westFrame = with(S(END_PORTAL_FRAME), P_FACING, WEST);
        bool allEyes = true;
        bool eyes[12];
        for (int i = 0; i < 12; i++) { eyes[i] = r.next_float() > 0.9f; allEyes &= eyes[i]; }
        put(with(northFrame, P_EYE, eyes[0]), 4, 3, 8); put(with(northFrame, P_EYE, eyes[1]), 5, 3, 8); put(with(northFrame, P_EYE, eyes[2]), 6, 3, 8);
        put(with(southFrame, P_EYE, eyes[3]), 4, 3, 12); put(with(southFrame, P_EYE, eyes[4]), 5, 3, 12); put(with(southFrame, P_EYE, eyes[5]), 6, 3, 12);
        put(with(eastFrame, P_EYE, eyes[6]), 3, 3, 9); put(with(eastFrame, P_EYE, eyes[7]), 3, 3, 10); put(with(eastFrame, P_EYE, eyes[8]), 3, 3, 11);
        put(with(westFrame, P_EYE, eyes[9]), 7, 3, 9); put(with(westFrame, P_EYE, eyes[10]), 7, 3, 10); put(with(westFrame, P_EYE, eyes[11]), 7, 3, 11);
        if (allEyes) {
            int portal = S(END_PORTAL);
            put(portal, 4, 3, 9); put(portal, 5, 3, 9); put(portal, 6, 3, 9); put(portal, 4, 3, 10); put(portal, 5, 3, 10); put(portal, 6, 3, 10);
            put(portal, 4, 3, 11); put(portal, 5, 3, 11); put(portal, 6, 3, 11);
        }
        spawner(5, 3, 6);
}
MCCUDA_HD_FN void hold_prison_hall() {
        stones(0, 0, 0, 8, 4, 10, true); small_door(p.a, 1, 1, 0); box(1, 1, 10, 3, 3, 10, S(CAVE_AIR)); stones(4, 1, 1, 4, 3, 1);
        stones(4, 1, 3, 4, 3, 3); stones(4, 1, 7, 4, 3, 7); stones(4, 1, 9, 4, 3, 9);
        for (int y = 1; y <= 3; y++) {
            put(with(with(S(IRON_BARS), P_NORTH, 1), P_SOUTH, 1), 4, y, 4); put(with(with(with(S(IRON_BARS), P_NORTH, 1), P_SOUTH, 1), P_EAST, 1), 4, y, 5);
            put(with(with(S(IRON_BARS), P_NORTH, 1), P_SOUTH, 1), 4, y, 6); put(with(with(S(IRON_BARS), P_WEST, 1), P_EAST, 1), 5, y, 5);
            put(with(with(S(IRON_BARS), P_WEST, 1), P_EAST, 1), 6, y, 5); put(with(with(S(IRON_BARS), P_WEST, 1), P_EAST, 1), 7, y, 5);
        }
        put(with(with(S(IRON_BARS), P_NORTH, 1), P_SOUTH, 1), 4, 3, 2); put(with(with(S(IRON_BARS), P_NORTH, 1), P_SOUTH, 1), 4, 3, 8);
        int doorBottom = with(S(IRON_DOOR), P_FACING, WEST);
        int doorTop = with(with(S(IRON_DOOR), P_FACING, WEST), P_HALF, PropValue::HALF_UPPER);
        put(doorBottom, 4, 1, 2); put(doorTop, 4, 2, 2); put(doorBottom, 4, 1, 8); put(doorTop, 4, 2, 8);
}
MCCUDA_HD_FN void hold_right_turn() {
        stones(0, 0, 0, 4, 4, 4, true); small_door(p.a, 1, 1, 0); int orientation = p.facing;
        if (orientation != NORTH && orientation != EAST) {
            box(0, 1, 1, 0, 3, 3, S(CAVE_AIR));
        } else { box(4, 1, 1, 4, 3, 3, S(CAVE_AIR)); }
}
MCCUDA_HD_FN void hold_room_crossing() {
        stones(0, 0, 0, 10, 6, 10, true); small_door(p.a, 4, 1, 0); box(4, 1, 10, 6, 3, 10, S(CAVE_AIR)); box(0, 1, 4, 0, 3, 6, S(CAVE_AIR));
        box(10, 1, 4, 10, 3, 6, S(CAVE_AIR));
        switch (p.b) {
            case 0:
                put(S(STONE_BRICKS), 5, 1, 5); put(S(STONE_BRICKS), 5, 2, 5); put(S(STONE_BRICKS), 5, 3, 5); put(with(S(WALL_TORCH), P_FACING, WEST), 4, 3, 5);
                put(with(S(WALL_TORCH), P_FACING, EAST), 6, 3, 5); put(with(S(WALL_TORCH), P_FACING, SOUTH), 5, 3, 4);
                put(with(S(WALL_TORCH), P_FACING, NORTH), 5, 3, 6); put(S(SMOOTH_STONE_SLAB), 4, 1, 4); put(S(SMOOTH_STONE_SLAB), 4, 1, 5);
                put(S(SMOOTH_STONE_SLAB), 4, 1, 6); put(S(SMOOTH_STONE_SLAB), 6, 1, 4); put(S(SMOOTH_STONE_SLAB), 6, 1, 5); put(S(SMOOTH_STONE_SLAB), 6, 1, 6);
                put(S(SMOOTH_STONE_SLAB), 5, 1, 4); put(S(SMOOTH_STONE_SLAB), 5, 1, 6);
                break;
            case 1:
                for (int i = 0; i < 5; i++) {
                    put(S(STONE_BRICKS), 3, 1, 3 + i); put(S(STONE_BRICKS), 7, 1, 3 + i); put(S(STONE_BRICKS), 3 + i, 1, 3); put(S(STONE_BRICKS), 3 + i, 1, 7);
                }
                put(S(STONE_BRICKS), 5, 1, 5); put(S(STONE_BRICKS), 5, 2, 5); put(S(STONE_BRICKS), 5, 3, 5); put(S(WATER), 5, 4, 5);
                break;
            case 2:
                for (int z = 1; z <= 9; z++) { put(S(COBBLESTONE), 1, 3, z); put(S(COBBLESTONE), 9, 3, z); }
                for (int x = 1; x <= 9; x++) { put(S(COBBLESTONE), x, 3, 1); put(S(COBBLESTONE), x, 3, 9); }
                put(S(COBBLESTONE), 5, 1, 4); put(S(COBBLESTONE), 5, 1, 6); put(S(COBBLESTONE), 5, 3, 4); put(S(COBBLESTONE), 5, 3, 6); put(S(COBBLESTONE), 4, 1, 5);
                put(S(COBBLESTONE), 6, 1, 5); put(S(COBBLESTONE), 4, 3, 5); put(S(COBBLESTONE), 6, 3, 5);
                for (int y = 1; y <= 3; y++) { put(S(COBBLESTONE), 4, y, 4); put(S(COBBLESTONE), 6, y, 4); put(S(COBBLESTONE), 4, y, 6); put(S(COBBLESTONE), 6, y, 6); }
                put(S(WALL_TORCH), 5, 3, 5);
                for (int z = 2; z <= 8; z++) {
                    put(S(OAK_PLANKS), 2, 3, z); put(S(OAK_PLANKS), 3, 3, z);
                    if (z <= 3 || z >= 7) { put(S(OAK_PLANKS), 4, 3, z); put(S(OAK_PLANKS), 5, 3, z); put(S(OAK_PLANKS), 6, 3, z); }
                    put(S(OAK_PLANKS), 7, 3, z); put(S(OAK_PLANKS), 8, 3, z);
                }
                int ladder = with(S(LADDER), P_FACING, WEST);
                put(ladder, 9, 1, 3); put(ladder, 9, 2, 3); put(ladder, 9, 3, 3); chest(3, 4, 8);
        }
}
MCCUDA_HD_FN void hold_stairs_down() {
        stones(0, 0, 0, 4, 10, 4, true); small_door(p.a, 1, 7, 0);
        small_door(0, 1, 1, 4); put(S(STONE_BRICKS), 2, 6, 1); put(S(STONE_BRICKS), 1, 5, 1);
        put(S(SMOOTH_STONE_SLAB), 1, 6, 1); put(S(STONE_BRICKS), 1, 5, 2); put(S(STONE_BRICKS), 1, 4, 3); put(S(SMOOTH_STONE_SLAB), 1, 5, 3);
        put(S(STONE_BRICKS), 2, 4, 3); put(S(STONE_BRICKS), 3, 3, 3); put(S(SMOOTH_STONE_SLAB), 3, 4, 3); put(S(STONE_BRICKS), 3, 3, 2);
        put(S(STONE_BRICKS), 3, 2, 1); put(S(SMOOTH_STONE_SLAB), 3, 3, 1); put(S(STONE_BRICKS), 2, 2, 1); put(S(STONE_BRICKS), 1, 1, 1);
        put(S(SMOOTH_STONE_SLAB), 1, 2, 1); put(S(STONE_BRICKS), 1, 1, 2); put(S(SMOOTH_STONE_SLAB), 1, 1, 3);
}
MCCUDA_HD_FN void hold_straight() {
        stones(0, 0, 0, 4, 4, 6, true); small_door(p.a, 1, 1, 0);
        small_door(0, 1, 1, 6);
        int eastTorch = with(S(WALL_TORCH), P_FACING, EAST);
        int westTorch = with(S(WALL_TORCH), P_FACING, WEST);
        maybe(0.1f, 1, 2, 1, eastTorch); maybe(0.1f, 3, 2, 1, westTorch); maybe(0.1f, 1, 2, 5, eastTorch);
        maybe(0.1f, 3, 2, 5, westTorch);
        if (p.b & 1) box(0, 1, 2, 0, 3, 4, S(CAVE_AIR));
        if (p.b & 2) box(4, 1, 2, 4, 3, 4, S(CAVE_AIR));
}
MCCUDA_HD_FN void hold_straight_stairs_down() {
        stones(0, 0, 0, 4, 10, 7, true); small_door(p.a, 1, 7, 0);
        small_door(0, 1, 1, 7);
        int stairs = with(S(COBBLESTONE_STAIRS), P_FACING, SOUTH);
        for (int i = 0; i < 6; i++) {
            put(stairs, 1, 6 - i, 1 + i); put(stairs, 2, 6 - i, 1 + i); put(stairs, 3, 6 - i, 1 + i);
            if (i < 5) { put(S(STONE_BRICKS), 1, 5 - i, 1 + i); put(S(STONE_BRICKS), 2, 5 - i, 1 + i); put(S(STONE_BRICKS), 3, 5 - i, 1 + i); }
        }
}
MCCUDA_HD_FN void fort_bridge_crossing() {
        box(7, 3, 0, 11, 4, 18, S(NETHER_BRICKS)); box(0, 3, 7, 18, 4, 11, S(NETHER_BRICKS)); box(8, 5, 0, 10, 7, 18, S(AIR)); box(0, 5, 8, 18, 7, 10, S(AIR));
        box(7, 5, 0, 7, 5, 7, S(NETHER_BRICKS)); box(7, 5, 11, 7, 5, 18, S(NETHER_BRICKS)); box(11, 5, 0, 11, 5, 7, S(NETHER_BRICKS));
        box(11, 5, 11, 11, 5, 18, S(NETHER_BRICKS)); box(0, 5, 7, 7, 5, 7, S(NETHER_BRICKS)); box(11, 5, 7, 18, 5, 7, S(NETHER_BRICKS));
        box(0, 5, 11, 7, 5, 11, S(NETHER_BRICKS)); box(11, 5, 11, 18, 5, 11, S(NETHER_BRICKS)); box(7, 2, 0, 11, 2, 5, S(NETHER_BRICKS));
        box(7, 2, 13, 11, 2, 18, S(NETHER_BRICKS)); box(7, 0, 0, 11, 1, 3, S(NETHER_BRICKS)); box(7, 0, 15, 11, 1, 18, S(NETHER_BRICKS));
        for (int x = 7; x <= 11; x++) {
            for (int z = 0; z <= 2; z++) { down(S(NETHER_BRICKS), x, -1, z); down(S(NETHER_BRICKS), x, -1, 18 - z); }
        }
        box(0, 2, 7, 5, 2, 11, S(NETHER_BRICKS)); box(13, 2, 7, 18, 2, 11, S(NETHER_BRICKS)); box(0, 0, 7, 3, 1, 11, S(NETHER_BRICKS));
        box(15, 0, 7, 18, 1, 11, S(NETHER_BRICKS));
        for (int x = 0; x <= 2; x++) {
            for (int z = 7; z <= 11; z++) { down(S(NETHER_BRICKS), x, -1, z); down(S(NETHER_BRICKS), 18 - x, -1, z); }
        }
}
MCCUDA_HD_FN void fort_bridge_end_filler() {
        LegacyRandomSource self = LegacyRandomSource::from_seed(p.a);
        for (int x = 0; x <= 4; x++) {
            for (int y = 3; y <= 4; y++) {
                int z = self.next_int(8);
                box(x, y, 0, x, y, z, S(NETHER_BRICKS));
            }
        }
        int z = self.next_int(8);
        box(0, 5, 0, 0, 5, z, S(NETHER_BRICKS)); z = self.next_int(8); box(4, 5, 0, 4, 5, z, S(NETHER_BRICKS));
        for (int x = 0; x <= 4; x++) {
            int zx = self.next_int(5);
            box(x, 2, 0, x, 2, zx, S(NETHER_BRICKS));
        }
        for (int x = 0; x <= 4; x++) {
            for (int y = 0; y <= 1; y++) {
                int zx = self.next_int(3);
                box(x, y, 0, x, y, zx, S(NETHER_BRICKS));
            }
        }
}
MCCUDA_HD_FN void fort_bridge_straight() {
        box(0, 3, 0, 4, 4, 18, S(NETHER_BRICKS)); box(1, 5, 0, 3, 7, 18, S(AIR)); box(0, 5, 0, 0, 5, 18, S(NETHER_BRICKS)); box(4, 5, 0, 4, 5, 18, S(NETHER_BRICKS));
        box(0, 2, 0, 4, 2, 5, S(NETHER_BRICKS)); box(0, 2, 13, 4, 2, 18, S(NETHER_BRICKS)); box(0, 0, 0, 4, 1, 3, S(NETHER_BRICKS));
        box(0, 0, 15, 4, 1, 18, S(NETHER_BRICKS));
        for (int x = 0; x <= 4; x++) {
            for (int z = 0; z <= 2; z++) { down(S(NETHER_BRICKS), x, -1, z); down(S(NETHER_BRICKS), x, -1, 18 - z); }
        }
        int nsFence = with(with(S(NETHER_BRICK_FENCE), P_NORTH, 1), P_SOUTH, 1);
        int nseFence = with(nsFence, P_EAST, 1);
        int nswFence = with(nsFence, P_WEST, 1);
        box(0, 1, 1, 0, 4, 1, nseFence); box(0, 3, 4, 0, 4, 4, nseFence); box(0, 3, 14, 0, 4, 14, nseFence); box(0, 1, 17, 0, 4, 17, nseFence);
        box(4, 1, 1, 4, 4, 1, nswFence); box(4, 3, 4, 4, 4, 4, nswFence); box(4, 3, 14, 4, 4, 14, nswFence); box(4, 1, 17, 4, 4, 17, nswFence);
}
MCCUDA_HD_FN void fort_castle_corridor_stairs() {
        int stairs = with(S(NETHER_BRICK_STAIRS), P_FACING, SOUTH);
        int nsFence = with(with(S(NETHER_BRICK_FENCE), P_NORTH, 1), P_SOUTH, 1);
        for (int step = 0; step <= 9; step++) {
            int floor = imax(1, 7 - step);
            int roof = imin(imax(floor + 5, 14 - step), 13);
            int z = step;
            box(0, 0, z, 4, floor, z, S(NETHER_BRICKS)); box(1, floor + 1, z, 3, roof - 1, z, S(AIR));
            if (step <= 6) { put(stairs, 1, floor + 1, z); put(stairs, 2, floor + 1, z); put(stairs, 3, floor + 1, z); }
            box(0, roof, z, 4, roof, z, S(NETHER_BRICKS)); box(0, floor + 1, z, 0, roof - 1, z, S(NETHER_BRICKS));
            box(4, floor + 1, z, 4, roof - 1, z, S(NETHER_BRICKS));
            if ((step & 1) == 0) { box(0, floor + 2, z, 0, floor + 3, z, nsFence); box(4, floor + 2, z, 4, floor + 3, z, nsFence); }
            for (int x = 0; x <= 4; x++) down(S(NETHER_BRICKS), x, -1, z);
        }
}
MCCUDA_HD_FN void fort_castle_corridor_t_balcony() {
        int nsFence = with(with(S(NETHER_BRICK_FENCE), P_NORTH, 1), P_SOUTH, 1);
        int weFence = with(with(S(NETHER_BRICK_FENCE), P_WEST, 1), P_EAST, 1);
        box(0, 0, 0, 8, 1, 8, S(NETHER_BRICKS)); box(0, 2, 0, 8, 5, 8, S(AIR)); box(0, 6, 0, 8, 6, 5, S(NETHER_BRICKS)); box(0, 2, 0, 2, 5, 0, S(NETHER_BRICKS));
        box(6, 2, 0, 8, 5, 0, S(NETHER_BRICKS)); box(1, 3, 0, 1, 4, 0, weFence); box(7, 3, 0, 7, 4, 0, weFence); box(0, 2, 4, 8, 2, 8, S(NETHER_BRICKS));
        box(1, 1, 4, 2, 2, 4, S(AIR)); box(6, 1, 4, 7, 2, 4, S(AIR)); box(1, 3, 8, 7, 3, 8, weFence);
        put(with(with(S(NETHER_BRICK_FENCE), P_EAST, 1), P_SOUTH, 1), 0, 3, 8); put(with(with(S(NETHER_BRICK_FENCE), P_WEST, 1), P_SOUTH, 1), 8, 3, 8);
        box(0, 3, 6, 0, 3, 7, nsFence); box(8, 3, 6, 8, 3, 7, nsFence); box(0, 3, 4, 0, 5, 5, S(NETHER_BRICKS)); box(8, 3, 4, 8, 5, 5, S(NETHER_BRICKS));
        box(1, 3, 5, 2, 5, 5, S(NETHER_BRICKS)); box(6, 3, 5, 7, 5, 5, S(NETHER_BRICKS)); box(1, 4, 5, 1, 5, 5, weFence); box(7, 4, 5, 7, 5, 5, weFence);
        for (int z = 0; z <= 5; z++) {
            for (int x = 0; x <= 8; x++) down(S(NETHER_BRICKS), x, -1, z);
        }
}
MCCUDA_HD_FN void fort_castle_entrance() {
        box(0, 3, 0, 12, 4, 12, S(NETHER_BRICKS)); box(0, 5, 0, 12, 13, 12, S(AIR)); box(0, 5, 0, 1, 12, 12, S(NETHER_BRICKS));
        box(11, 5, 0, 12, 12, 12, S(NETHER_BRICKS)); box(2, 5, 11, 4, 12, 12, S(NETHER_BRICKS)); box(8, 5, 11, 10, 12, 12, S(NETHER_BRICKS));
        box(5, 9, 11, 7, 12, 12, S(NETHER_BRICKS)); box(2, 5, 0, 4, 12, 1, S(NETHER_BRICKS)); box(8, 5, 0, 10, 12, 1, S(NETHER_BRICKS));
        box(5, 9, 0, 7, 12, 1, S(NETHER_BRICKS)); box(2, 11, 2, 10, 12, 10, S(NETHER_BRICKS)); box(5, 8, 0, 7, 8, 0, S(NETHER_BRICK_FENCE));
        int weFence = with(with(S(NETHER_BRICK_FENCE), P_WEST, 1), P_EAST, 1);
        int nsFence = with(with(S(NETHER_BRICK_FENCE), P_NORTH, 1), P_SOUTH, 1);
        for (int i = 1; i <= 11; i += 2) {
            box(i, 10, 0, i, 11, 0, weFence); box(i, 10, 12, i, 11, 12, weFence); box(0, 10, i, 0, 11, i, nsFence); box(12, 10, i, 12, 11, i, nsFence);
            put(S(NETHER_BRICKS), i, 13, 0); put(S(NETHER_BRICKS), i, 13, 12); put(S(NETHER_BRICKS), 0, 13, i); put(S(NETHER_BRICKS), 12, 13, i);
            if (i != 11) { put(weFence, i + 1, 13, 0); put(weFence, i + 1, 13, 12); put(nsFence, 0, 13, i + 1); put(nsFence, 12, 13, i + 1); }
        }
        put(with(with(S(NETHER_BRICK_FENCE), P_NORTH, 1), P_EAST, 1), 0, 13, 0); put(with(with(S(NETHER_BRICK_FENCE), P_SOUTH, 1), P_EAST, 1), 0, 13, 12);
        put(with(with(S(NETHER_BRICK_FENCE), P_SOUTH, 1), P_WEST, 1), 12, 13, 12); put(with(with(S(NETHER_BRICK_FENCE), P_NORTH, 1), P_WEST, 1), 12, 13, 0);
        for (int z = 3; z <= 9; z += 2) {
            box(1, 7, z, 1, 8, z, with(nsFence, P_WEST, 1), with(nsFence, P_WEST, 1)); box(11, 7, z, 11, 8, z, with(nsFence, P_EAST, 1), with(nsFence, P_EAST, 1));
        }
        box(4, 2, 0, 8, 2, 12, S(NETHER_BRICKS)); box(0, 2, 4, 12, 2, 8, S(NETHER_BRICKS)); box(4, 0, 0, 8, 1, 3, S(NETHER_BRICKS));
        box(4, 0, 9, 8, 1, 12, S(NETHER_BRICKS)); box(0, 0, 4, 3, 1, 8, S(NETHER_BRICKS)); box(9, 0, 4, 12, 1, 8, S(NETHER_BRICKS));
        for (int x = 4; x <= 8; x++) {
            for (int z = 0; z <= 2; z++) { down(S(NETHER_BRICKS), x, -1, z); down(S(NETHER_BRICKS), x, -1, 12 - z); }
        }
        for (int x = 0; x <= 2; x++) {
            for (int z = 4; z <= 8; z++) { down(S(NETHER_BRICKS), x, -1, z); down(S(NETHER_BRICKS), 12 - x, -1, z); }
        }
        box(5, 5, 5, 7, 5, 7, S(NETHER_BRICKS)); box(6, 1, 6, 6, 4, 6, S(AIR)); put(S(NETHER_BRICKS), 6, 0, 6); put(S(LAVA), 6, 5, 6);
}
MCCUDA_HD_FN void fort_castle_small_corridor_crossing() {
        box(0, 0, 0, 4, 1, 4, S(NETHER_BRICKS)); box(0, 2, 0, 4, 5, 4, S(AIR)); box(0, 2, 0, 0, 5, 0, S(NETHER_BRICKS)); box(4, 2, 0, 4, 5, 0, S(NETHER_BRICKS));
        box(0, 2, 4, 0, 5, 4, S(NETHER_BRICKS)); box(4, 2, 4, 4, 5, 4, S(NETHER_BRICKS)); box(0, 6, 0, 4, 6, 4, S(NETHER_BRICKS));
        for (int x = 0; x <= 4; x++) {
            for (int z = 0; z <= 4; z++) down(S(NETHER_BRICKS), x, -1, z);
        }
}
MCCUDA_HD_FN void fort_castle_small_corridor_left_turn() {
        box(0, 0, 0, 4, 1, 4, S(NETHER_BRICKS)); box(0, 2, 0, 4, 5, 4, S(AIR));
        int weFence = with(with(S(NETHER_BRICK_FENCE), P_WEST, 1), P_EAST, 1);
        int nsFence = with(with(S(NETHER_BRICK_FENCE), P_NORTH, 1), P_SOUTH, 1);
        box(4, 2, 0, 4, 5, 4, S(NETHER_BRICKS)); box(4, 3, 1, 4, 4, 1, nsFence); box(4, 3, 3, 4, 4, 3, nsFence); box(0, 2, 0, 0, 5, 0, S(NETHER_BRICKS));
        box(0, 2, 4, 3, 5, 4, S(NETHER_BRICKS)); box(1, 3, 4, 1, 4, 4, weFence); box(3, 3, 4, 3, 4, 4, weFence);
        if (p.b && bb.holds(world(3, 2, 3))) { p.b = 0; chest(3, 2, 3); }
        box(0, 6, 0, 4, 6, 4, S(NETHER_BRICKS));
        for (int x = 0; x <= 4; x++) {
            for (int z = 0; z <= 4; z++) down(S(NETHER_BRICKS), x, -1, z);
        }
}
MCCUDA_HD_FN void fort_castle_small_corridor() {
        box(0, 0, 0, 4, 1, 4, S(NETHER_BRICKS)); box(0, 2, 0, 4, 5, 4, S(AIR));
        int nsFence = with(with(S(NETHER_BRICK_FENCE), P_NORTH, 1), P_SOUTH, 1);
        box(0, 2, 0, 0, 5, 4, S(NETHER_BRICKS)); box(4, 2, 0, 4, 5, 4, S(NETHER_BRICKS)); box(0, 3, 1, 0, 4, 1, nsFence); box(0, 3, 3, 0, 4, 3, nsFence);
        box(4, 3, 1, 4, 4, 1, nsFence); box(4, 3, 3, 4, 4, 3, nsFence); box(0, 6, 0, 4, 6, 4, S(NETHER_BRICKS));
        for (int x = 0; x <= 4; x++) {
            for (int z = 0; z <= 4; z++) down(S(NETHER_BRICKS), x, -1, z);
        }
}
MCCUDA_HD_FN void fort_castle_small_corridor_right_turn() {
        box(0, 0, 0, 4, 1, 4, S(NETHER_BRICKS)); box(0, 2, 0, 4, 5, 4, S(AIR));
        int weFence = with(with(S(NETHER_BRICK_FENCE), P_WEST, 1), P_EAST, 1);
        int nsFence = with(with(S(NETHER_BRICK_FENCE), P_NORTH, 1), P_SOUTH, 1);
        box(0, 2, 0, 0, 5, 4, S(NETHER_BRICKS)); box(0, 3, 1, 0, 4, 1, nsFence); box(0, 3, 3, 0, 4, 3, nsFence); box(4, 2, 0, 4, 5, 0, S(NETHER_BRICKS));
        box(1, 2, 4, 4, 5, 4, S(NETHER_BRICKS)); box(1, 3, 4, 1, 4, 4, weFence); box(3, 3, 4, 3, 4, 4, weFence);
        if (p.b && bb.holds(world(1, 2, 3))) { p.b = 0; chest(1, 2, 3); }
        box(0, 6, 0, 4, 6, 4, S(NETHER_BRICKS));
        for (int x = 0; x <= 4; x++) {
            for (int z = 0; z <= 4; z++) down(S(NETHER_BRICKS), x, -1, z);
        }
}
MCCUDA_HD_FN void fort_castle_stalk_room() {
        box(0, 3, 0, 12, 4, 12, S(NETHER_BRICKS)); box(0, 5, 0, 12, 13, 12, S(AIR)); box(0, 5, 0, 1, 12, 12, S(NETHER_BRICKS));
        box(11, 5, 0, 12, 12, 12, S(NETHER_BRICKS)); box(2, 5, 11, 4, 12, 12, S(NETHER_BRICKS)); box(8, 5, 11, 10, 12, 12, S(NETHER_BRICKS));
        box(5, 9, 11, 7, 12, 12, S(NETHER_BRICKS)); box(2, 5, 0, 4, 12, 1, S(NETHER_BRICKS)); box(8, 5, 0, 10, 12, 1, S(NETHER_BRICKS));
        box(5, 9, 0, 7, 12, 1, S(NETHER_BRICKS)); box(2, 11, 2, 10, 12, 10, S(NETHER_BRICKS));
        int weFence = with(with(S(NETHER_BRICK_FENCE), P_WEST, 1), P_EAST, 1);
        int nsFence = with(with(S(NETHER_BRICK_FENCE), P_NORTH, 1), P_SOUTH, 1);
        int nswFence = with(nsFence, P_WEST, 1);
        int nseFence = with(nsFence, P_EAST, 1);
        for (int i = 1; i <= 11; i += 2) {
            box(i, 10, 0, i, 11, 0, weFence); box(i, 10, 12, i, 11, 12, weFence); box(0, 10, i, 0, 11, i, nsFence); box(12, 10, i, 12, 11, i, nsFence);
            put(S(NETHER_BRICKS), i, 13, 0); put(S(NETHER_BRICKS), i, 13, 12); put(S(NETHER_BRICKS), 0, 13, i); put(S(NETHER_BRICKS), 12, 13, i);
            if (i != 11) { put(weFence, i + 1, 13, 0); put(weFence, i + 1, 13, 12); put(nsFence, 0, 13, i + 1); put(nsFence, 12, 13, i + 1); }
        }
        put(with(with(S(NETHER_BRICK_FENCE), P_NORTH, 1), P_EAST, 1), 0, 13, 0); put(with(with(S(NETHER_BRICK_FENCE), P_SOUTH, 1), P_EAST, 1), 0, 13, 12);
        put(with(with(S(NETHER_BRICK_FENCE), P_SOUTH, 1), P_WEST, 1), 12, 13, 12); put(with(with(S(NETHER_BRICK_FENCE), P_NORTH, 1), P_WEST, 1), 12, 13, 0);
        for (int z = 3; z <= 9; z += 2) { box(1, 7, z, 1, 8, z, nswFence); box(11, 7, z, 11, 8, z, nseFence); }
        int stairs = with(S(NETHER_BRICK_STAIRS), P_FACING, NORTH);
        for (int i = 0; i <= 6; i++) {
            int z = i + 4;
            for (int x = 5; x <= 7; x++) put(stairs, x, 5 + i, z);
            if (z >= 5 && z <= 8) {
                box(5, 5, z, 7, i + 4, z, S(NETHER_BRICKS));
            } else if (z >= 9 && z <= 10) { box(5, 8, z, 7, i + 4, z, S(NETHER_BRICKS)); }
            if (i >= 1) box(5, 6 + i, z, 7, 9 + i, z, S(AIR));
        }
        for (int x = 5; x <= 7; x++) put(stairs, x, 12, 11);
        box(5, 6, 7, 5, 7, 7, nseFence); box(7, 6, 7, 7, 7, 7, nswFence); box(5, 13, 12, 7, 13, 12, S(AIR)); box(2, 5, 2, 3, 5, 3, S(NETHER_BRICKS));
        box(2, 5, 9, 3, 5, 10, S(NETHER_BRICKS)); box(2, 5, 4, 2, 5, 8, S(NETHER_BRICKS)); box(9, 5, 2, 10, 5, 3, S(NETHER_BRICKS));
        box(9, 5, 9, 10, 5, 10, S(NETHER_BRICKS)); box(10, 5, 4, 10, 5, 8, S(NETHER_BRICKS));
        int eastStairs = with(stairs, P_FACING, EAST);
        int westStairs = with(stairs, P_FACING, WEST);
        put(westStairs, 4, 5, 2); put(westStairs, 4, 5, 3); put(westStairs, 4, 5, 9); put(westStairs, 4, 5, 10); put(eastStairs, 8, 5, 2); put(eastStairs, 8, 5, 3);
        put(eastStairs, 8, 5, 9); put(eastStairs, 8, 5, 10); box(3, 4, 4, 4, 4, 8, S(SOUL_SAND)); box(8, 4, 4, 9, 4, 8, S(SOUL_SAND));
        box(3, 5, 4, 4, 5, 8, S(NETHER_WART)); box(8, 5, 4, 9, 5, 8, S(NETHER_WART)); box(4, 2, 0, 8, 2, 12, S(NETHER_BRICKS));
        box(0, 2, 4, 12, 2, 8, S(NETHER_BRICKS)); box(4, 0, 0, 8, 1, 3, S(NETHER_BRICKS)); box(4, 0, 9, 8, 1, 12, S(NETHER_BRICKS));
        box(0, 0, 4, 3, 1, 8, S(NETHER_BRICKS)); box(9, 0, 4, 12, 1, 8, S(NETHER_BRICKS));
        for (int x = 4; x <= 8; x++) {
            for (int z = 0; z <= 2; z++) { down(S(NETHER_BRICKS), x, -1, z); down(S(NETHER_BRICKS), x, -1, 12 - z); }
        }
        for (int x = 0; x <= 2; x++) {
            for (int z = 4; z <= 8; z++) { down(S(NETHER_BRICKS), x, -1, z); down(S(NETHER_BRICKS), 12 - x, -1, z); }
        }
}
MCCUDA_HD_FN void fort_monster_throne() {
        box(0, 2, 0, 6, 7, 7, S(AIR)); box(1, 0, 0, 5, 1, 7, S(NETHER_BRICKS)); box(1, 2, 1, 5, 2, 7, S(NETHER_BRICKS)); box(1, 3, 2, 5, 3, 7, S(NETHER_BRICKS));
        box(1, 4, 3, 5, 4, 7, S(NETHER_BRICKS)); box(1, 2, 0, 1, 4, 2, S(NETHER_BRICKS)); box(5, 2, 0, 5, 4, 2, S(NETHER_BRICKS));
        box(1, 5, 2, 1, 5, 3, S(NETHER_BRICKS)); box(5, 5, 2, 5, 5, 3, S(NETHER_BRICKS)); box(0, 5, 3, 0, 5, 8, S(NETHER_BRICKS));
        box(6, 5, 3, 6, 5, 8, S(NETHER_BRICKS)); box(1, 5, 8, 5, 5, 8, S(NETHER_BRICKS));
        int weFence = with(with(S(NETHER_BRICK_FENCE), P_WEST, 1), P_EAST, 1);
        int nsFence = with(with(S(NETHER_BRICK_FENCE), P_NORTH, 1), P_SOUTH, 1);
        put(with(S(NETHER_BRICK_FENCE), P_WEST, 1), 1, 6, 3); put(with(S(NETHER_BRICK_FENCE), P_EAST, 1), 5, 6, 3);
        put(with(with(S(NETHER_BRICK_FENCE), P_EAST, 1), P_NORTH, 1), 0, 6, 3); put(with(with(S(NETHER_BRICK_FENCE), P_WEST, 1), P_NORTH, 1), 6, 6, 3);
        box(0, 6, 4, 0, 6, 7, nsFence); box(6, 6, 4, 6, 6, 7, nsFence); put(with(with(S(NETHER_BRICK_FENCE), P_EAST, 1), P_SOUTH, 1), 0, 6, 8);
        put(with(with(S(NETHER_BRICK_FENCE), P_WEST, 1), P_SOUTH, 1), 6, 6, 8); box(1, 6, 8, 5, 6, 8, weFence); put(with(S(NETHER_BRICK_FENCE), P_EAST, 1), 1, 7, 8);
        box(2, 7, 8, 4, 7, 8, weFence); put(with(S(NETHER_BRICK_FENCE), P_WEST, 1), 5, 7, 8); put(with(S(NETHER_BRICK_FENCE), P_EAST, 1), 2, 8, 8);
        put(weFence, 3, 8, 8); put(with(S(NETHER_BRICK_FENCE), P_WEST, 1), 4, 8, 8);
        spawner(3, 5, 5);
    for (int x = 0; x <= 6; x++) {
            for (int z = 0; z <= 6; z++) down(S(NETHER_BRICKS), x, -1, z);
        }
}
MCCUDA_HD_FN void fort_room_crossing() {
        box(0, 0, 0, 6, 1, 6, S(NETHER_BRICKS)); box(0, 2, 0, 6, 7, 6, S(AIR)); box(0, 2, 0, 1, 6, 0, S(NETHER_BRICKS)); box(0, 2, 6, 1, 6, 6, S(NETHER_BRICKS));
        box(5, 2, 0, 6, 6, 0, S(NETHER_BRICKS)); box(5, 2, 6, 6, 6, 6, S(NETHER_BRICKS)); box(0, 2, 0, 0, 6, 1, S(NETHER_BRICKS));
        box(0, 2, 5, 0, 6, 6, S(NETHER_BRICKS)); box(6, 2, 0, 6, 6, 1, S(NETHER_BRICKS)); box(6, 2, 5, 6, 6, 6, S(NETHER_BRICKS));
        int weFence = with(with(S(NETHER_BRICK_FENCE), P_WEST, 1), P_EAST, 1);
        int nsFence = with(with(S(NETHER_BRICK_FENCE), P_NORTH, 1), P_SOUTH, 1);
        box(2, 6, 0, 4, 6, 0, S(NETHER_BRICKS)); box(2, 5, 0, 4, 5, 0, weFence); box(2, 6, 6, 4, 6, 6, S(NETHER_BRICKS)); box(2, 5, 6, 4, 5, 6, weFence);
        box(0, 6, 2, 0, 6, 4, S(NETHER_BRICKS)); box(0, 5, 2, 0, 5, 4, nsFence); box(6, 6, 2, 6, 6, 4, S(NETHER_BRICKS)); box(6, 5, 2, 6, 5, 4, nsFence);
        for (int x = 0; x <= 6; x++) {
            for (int z = 0; z <= 6; z++) down(S(NETHER_BRICKS), x, -1, z);
        }
}
MCCUDA_HD_FN void fort_stairs_room() {
        box(0, 0, 0, 6, 1, 6, S(NETHER_BRICKS)); box(0, 2, 0, 6, 10, 6, S(AIR)); box(0, 2, 0, 1, 8, 0, S(NETHER_BRICKS)); box(5, 2, 0, 6, 8, 0, S(NETHER_BRICKS));
        box(0, 2, 1, 0, 8, 6, S(NETHER_BRICKS)); box(6, 2, 1, 6, 8, 6, S(NETHER_BRICKS)); box(1, 2, 6, 5, 8, 6, S(NETHER_BRICKS));
        int weFence = with(with(S(NETHER_BRICK_FENCE), P_WEST, 1), P_EAST, 1);
        int nsFence = with(with(S(NETHER_BRICK_FENCE), P_NORTH, 1), P_SOUTH, 1);
        box(0, 3, 2, 0, 5, 4, nsFence); box(6, 3, 2, 6, 5, 2, nsFence); box(6, 3, 4, 6, 5, 4, nsFence); put(S(NETHER_BRICKS), 5, 2, 5);
        box(4, 2, 5, 4, 3, 5, S(NETHER_BRICKS)); box(3, 2, 5, 3, 4, 5, S(NETHER_BRICKS)); box(2, 2, 5, 2, 5, 5, S(NETHER_BRICKS));
        box(1, 2, 5, 1, 6, 5, S(NETHER_BRICKS)); box(1, 7, 1, 5, 7, 4, S(NETHER_BRICKS)); box(6, 8, 2, 6, 8, 4, S(AIR)); box(2, 6, 0, 4, 8, 0, S(NETHER_BRICKS));
        box(2, 5, 0, 4, 5, 0, weFence);
        for (int x = 0; x <= 6; x++) {
            for (int z = 0; z <= 6; z++) down(S(NETHER_BRICKS), x, -1, z);
        }
}
MCCUDA_HD_FN void jungle_temple() {
    int wide = 12, deep = 15;
    if (ground_mean(0)) {
        stones(0, -4, 0, wide - 1, 0, deep - 1); stones(2, 1, 2, 9, 2, 2); stones(2, 1, 12, 9, 2, 12); stones(2, 1, 3, 2, 2, 11); stones(9, 1, 3, 9, 2, 11);
        stones(1, 3, 1, 10, 6, 1); stones(1, 3, 13, 10, 6, 13); stones(1, 3, 2, 1, 6, 12); stones(10, 3, 2, 10, 6, 12); stones(2, 3, 2, 9, 3, 12);
        stones(2, 6, 2, 9, 6, 12); stones(3, 7, 3, 8, 7, 11); stones(4, 8, 4, 7, 8, 10); air(3, 1, 3, 8, 2, 11); air(4, 3, 6, 7, 3, 9); air(2, 4, 2, 9, 5, 12);
        air(4, 6, 5, 7, 6, 9); air(5, 7, 6, 6, 7, 8); air(5, 1, 2, 6, 2, 2); air(5, 2, 12, 6, 2, 12); air(5, 5, 1, 6, 5, 1); air(5, 5, 13, 6, 5, 13);
        put(S(AIR), 1, 5, 5); put(S(AIR), 10, 5, 5); put(S(AIR), 1, 5, 9); put(S(AIR), 10, 5, 9);
        for (int z = 0; z <= 14; z += 14) { stones(2, 4, z, 2, 5, z); stones(4, 4, z, 4, 5, z); stones(7, 4, z, 7, 5, z); stones(9, 4, z, 9, 5, z); }
        stones(5, 6, 0, 6, 6, 0);
        for (int x = 0; x <= 11; x += 11) {
            for (int z = 2; z <= 12; z += 2) stones(x, 4, z, x, 5, z);
            stones(x, 6, 5, x, 6, 5); stones(x, 6, 9, x, 6, 9);
        }
        stones(2, 7, 2, 2, 9, 2); stones(9, 7, 2, 9, 9, 2); stones(2, 7, 12, 2, 9, 12); stones(9, 7, 12, 9, 9, 12); stones(4, 9, 4, 4, 9, 4);
        stones(7, 9, 4, 7, 9, 4); stones(4, 9, 10, 4, 9, 10); stones(7, 9, 10, 7, 9, 10); stones(5, 9, 7, 6, 9, 7);
        int eastStairs = with(S(COBBLESTONE_STAIRS), P_FACING, EAST);
        int westStairs = with(S(COBBLESTONE_STAIRS), P_FACING, WEST);
        int southStairs = with(S(COBBLESTONE_STAIRS), P_FACING, SOUTH);
        int northStairs = with(S(COBBLESTONE_STAIRS), P_FACING, NORTH);
        put(northStairs, 5, 9, 6); put(northStairs, 6, 9, 6); put(southStairs, 5, 9, 8); put(southStairs, 6, 9, 8); put(northStairs, 4, 0, 0);
        put(northStairs, 5, 0, 0); put(northStairs, 6, 0, 0); put(northStairs, 7, 0, 0); put(northStairs, 4, 1, 8); put(northStairs, 4, 2, 9);
        put(northStairs, 4, 3, 10); put(northStairs, 7, 1, 8); put(northStairs, 7, 2, 9); put(northStairs, 7, 3, 10); stones(4, 1, 9, 4, 1, 9);
        stones(7, 1, 9, 7, 1, 9); stones(4, 1, 10, 7, 2, 10); stones(5, 4, 5, 6, 4, 5); put(eastStairs, 4, 4, 5); put(westStairs, 7, 4, 5);
        for (int i = 0; i < 4; i++) { put(southStairs, 5, 0 - i, 6 + i); put(southStairs, 6, 0 - i, 6 + i); air(5, 0 - i, 7 + i, 6, 0 - i, 9 + i); }
        air(1, -3, 12, 10, -1, 13); air(1, -3, 1, 3, -1, 13); air(1, -3, 1, 9, -1, 5);
        for (int z = 1; z <= 13; z += 2) stones(1, -3, z, 1, -2, z);
        for (int z = 2; z <= 12; z += 2) stones(1, -1, z, 3, -1, z);
        stones(2, -2, 1, 5, -2, 1); stones(7, -2, 1, 9, -2, 1); stones(6, -3, 1, 6, -3, 1); stones(6, -1, 1, 6, -1, 1);
        put(with(with(S(TRIPWIRE_HOOK), P_FACING, EAST), P_ATTACHED, 1), 1, -3, 8); put(with(with(S(TRIPWIRE_HOOK), P_FACING, WEST), P_ATTACHED, 1), 4, -3, 8);
        put(with(with(with(S(TRIPWIRE), P_EAST, 1), P_WEST, 1), P_ATTACHED, 1), 2, -3, 8);
        put(with(with(with(S(TRIPWIRE), P_EAST, 1), P_WEST, 1), P_ATTACHED, 1), 3, -3, 8);
        int redstoneWireNS = with(with(S(REDSTONE_WIRE), P_NORTH, PropValue::NORTH_SIDE), P_SOUTH, PropValue::NORTH_SIDE);
        put(redstoneWireNS, 5, -3, 7); put(redstoneWireNS, 5, -3, 6); put(redstoneWireNS, 5, -3, 5); put(redstoneWireNS, 5, -3, 4); put(redstoneWireNS, 5, -3, 3);
        put(redstoneWireNS, 5, -3, 2); put(with(with(S(REDSTONE_WIRE), P_NORTH, PropValue::NORTH_SIDE), P_WEST, PropValue::NORTH_SIDE), 5, -3, 1);
        put(with(with(S(REDSTONE_WIRE), P_EAST, PropValue::NORTH_SIDE), P_WEST, PropValue::NORTH_SIDE), 4, -3, 1); put(S(MOSSY_COBBLESTONE), 3, -3, 1);
        if (!(p.b & 1) && dispenser(3, -2, 1, NORTH)) p.b |= 1;
        put(with(S(VINE), P_SOUTH, 1), 3, -2, 2); put(with(with(S(TRIPWIRE_HOOK), P_FACING, NORTH), P_ATTACHED, 1), 7, -3, 1);
        put(with(with(S(TRIPWIRE_HOOK), P_FACING, SOUTH), P_ATTACHED, 1), 7, -3, 5);
        put(with(with(with(S(TRIPWIRE), P_NORTH, 1), P_SOUTH, 1), P_ATTACHED, 1), 7, -3, 2);
        put(with(with(with(S(TRIPWIRE), P_NORTH, 1), P_SOUTH, 1), P_ATTACHED, 1), 7, -3, 3);
        put(with(with(with(S(TRIPWIRE), P_NORTH, 1), P_SOUTH, 1), P_ATTACHED, 1), 7, -3, 4);
        put(with(with(S(REDSTONE_WIRE), P_EAST, PropValue::NORTH_SIDE), P_WEST, PropValue::NORTH_SIDE), 8, -3, 6);
        put(with(with(S(REDSTONE_WIRE), P_WEST, PropValue::NORTH_SIDE), P_SOUTH, PropValue::NORTH_SIDE), 9, -3, 6);
        put(with(with(S(REDSTONE_WIRE), P_NORTH, PropValue::NORTH_SIDE), P_SOUTH, PropValue::NORTH_UP), 9, -3, 5); put(S(MOSSY_COBBLESTONE), 9, -3, 4);
        put(redstoneWireNS, 9, -2, 4);
        if (!(p.b & 2) && dispenser(9, -2, 3, WEST)) p.b |= 2;
        put(with(S(VINE), P_EAST, 1), 8, -1, 3); put(with(S(VINE), P_EAST, 1), 8, -2, 3);
        if (!(p.b & 4) && chest(8, -3, 3)) p.b |= 4;
        put(S(MOSSY_COBBLESTONE), 9, -3, 2); put(S(MOSSY_COBBLESTONE), 8, -3, 1); put(S(MOSSY_COBBLESTONE), 4, -3, 5); put(S(MOSSY_COBBLESTONE), 5, -2, 5);
        put(S(MOSSY_COBBLESTONE), 5, -1, 5); put(S(MOSSY_COBBLESTONE), 6, -3, 5); put(S(MOSSY_COBBLESTONE), 7, -2, 5); put(S(MOSSY_COBBLESTONE), 7, -1, 5);
        put(S(MOSSY_COBBLESTONE), 8, -3, 5); stones(9, -1, 1, 9, -1, 5); air(8, -3, 8, 10, -1, 10); put(S(CHISELED_STONE_BRICKS), 8, -2, 11);
        put(S(CHISELED_STONE_BRICKS), 9, -2, 11); put(S(CHISELED_STONE_BRICKS), 10, -2, 11);
        int lever = with(with(S(LEVER), P_FACING, NORTH), P_FACE, PropValue::FACE_WALL);
        put(lever, 8, -2, 12); put(lever, 9, -2, 12); put(lever, 10, -2, 12); stones(8, -3, 8, 8, -3, 10); stones(10, -3, 8, 10, -3, 10);
        put(S(MOSSY_COBBLESTONE), 10, -2, 9); put(redstoneWireNS, 8, -2, 9); put(redstoneWireNS, 8, -2, 10);
        put(with(with(with(with(S(REDSTONE_WIRE), P_NORTH, PropValue::NORTH_SIDE), P_SOUTH, PropValue::NORTH_SIDE), P_EAST, PropValue::NORTH_SIDE), P_WEST, PropValue::NORTH_SIDE), 10, -1, 9);
        put(with(S(STICKY_PISTON), P_FACING, UP), 9, -2, 8); put(with(S(STICKY_PISTON), P_FACING, WEST), 10, -2, 8);
        put(with(S(STICKY_PISTON), P_FACING, WEST), 10, -1, 8); put(with(S(REPEATER), P_FACING, NORTH), 10, -2, 10);
        if (!(p.b & 8) && chest(9, -3, 10)) p.b |= 8;
    }
}
MCCUDA_HD_FN void desert_pyramid() {
    int wide = 21, deep = 21;
    if (ground_low(-r.next_int(3))) {
        box(0, -4, 0, wide - 1, 0, deep - 1, S(SANDSTONE));
        for (int pos = 1; pos <= 9; pos++) {
            box(pos, pos, pos, wide - 1 - pos, pos, deep - 1 - pos, S(SANDSTONE)); box(pos + 1, pos, pos + 1, wide - 2 - pos, pos, deep - 2 - pos, S(AIR));
        }
        for (int x = 0; x < wide; x++) {
            for (int z = 0; z < deep; z++) {
                    down(S(SANDSTONE), x, -5, z);
            }
        }
        int northStairs = with(S(SANDSTONE_STAIRS), P_FACING, NORTH);
        int southStairs = with(S(SANDSTONE_STAIRS), P_FACING, SOUTH);
        int eastStairs = with(S(SANDSTONE_STAIRS), P_FACING, EAST);
        int westStairs = with(S(SANDSTONE_STAIRS), P_FACING, WEST);
        box(0, 0, 0, 4, 9, 4, S(SANDSTONE), S(AIR)); box(1, 10, 1, 3, 10, 3, S(SANDSTONE)); put(northStairs, 2, 10, 0); put(southStairs, 2, 10, 4);
        put(eastStairs, 0, 10, 2); put(westStairs, 4, 10, 2); box(wide - 5, 0, 0, wide - 1, 9, 4, S(SANDSTONE), S(AIR));
        box(wide - 4, 10, 1, wide - 2, 10, 3, S(SANDSTONE)); put(northStairs, wide - 3, 10, 0); put(southStairs, wide - 3, 10, 4);
        put(eastStairs, wide - 5, 10, 2); put(westStairs, wide - 1, 10, 2); box(8, 0, 0, 12, 4, 4, S(SANDSTONE), S(AIR)); box(9, 1, 0, 11, 3, 4, S(AIR));
        put(S(CUT_SANDSTONE), 9, 1, 1); put(S(CUT_SANDSTONE), 9, 2, 1); put(S(CUT_SANDSTONE), 9, 3, 1); put(S(CUT_SANDSTONE), 10, 3, 1);
        put(S(CUT_SANDSTONE), 11, 3, 1); put(S(CUT_SANDSTONE), 11, 2, 1); put(S(CUT_SANDSTONE), 11, 1, 1); box(4, 1, 1, 8, 3, 3, S(SANDSTONE), S(AIR));
        box(4, 1, 2, 8, 2, 2, S(AIR)); box(12, 1, 1, 16, 3, 3, S(SANDSTONE), S(AIR)); box(12, 1, 2, 16, 2, 2, S(AIR));
        box(5, 4, 5, wide - 6, 4, deep - 6, S(SANDSTONE)); box(9, 4, 9, 11, 4, 11, S(AIR)); box(8, 1, 8, 8, 3, 8, S(CUT_SANDSTONE));
        box(12, 1, 8, 12, 3, 8, S(CUT_SANDSTONE)); box(8, 1, 12, 8, 3, 12, S(CUT_SANDSTONE)); box(12, 1, 12, 12, 3, 12, S(CUT_SANDSTONE));
        box(1, 1, 5, 4, 4, 11, S(SANDSTONE)); box(wide - 5, 1, 5, wide - 2, 4, 11, S(SANDSTONE)); box(6, 7, 9, 6, 7, 11, S(SANDSTONE));
        box(wide - 7, 7, 9, wide - 7, 7, 11, S(SANDSTONE)); box(5, 5, 9, 5, 7, 11, S(CUT_SANDSTONE)); box(wide - 6, 5, 9, wide - 6, 7, 11, S(CUT_SANDSTONE));
        put(S(AIR), 5, 5, 10); put(S(AIR), 5, 6, 10); put(S(AIR), 6, 6, 10); put(S(AIR), wide - 6, 5, 10); put(S(AIR), wide - 6, 6, 10);
        put(S(AIR), wide - 7, 6, 10); box(2, 4, 4, 2, 6, 4, S(AIR)); box(wide - 3, 4, 4, wide - 3, 6, 4, S(AIR)); put(northStairs, 2, 4, 5);
        put(northStairs, 2, 3, 4); put(northStairs, wide - 3, 4, 5); put(northStairs, wide - 3, 3, 4); box(1, 1, 3, 2, 2, 3, S(SANDSTONE));
        box(wide - 3, 1, 3, wide - 2, 2, 3, S(SANDSTONE)); put(S(SANDSTONE), 1, 1, 2); put(S(SANDSTONE), wide - 2, 1, 2); put(S(SANDSTONE_SLAB), 1, 2, 2);
        put(S(SANDSTONE_SLAB), wide - 2, 2, 2); put(westStairs, 2, 1, 2); put(eastStairs, wide - 3, 1, 2); box(4, 3, 5, 4, 3, 17, S(SANDSTONE));
        box(wide - 5, 3, 5, wide - 5, 3, 17, S(SANDSTONE)); box(3, 1, 5, 4, 2, 16, S(AIR)); box(wide - 6, 1, 5, wide - 5, 2, 16, S(AIR));
        for (int z = 5; z <= 17; z += 2) {
            put(S(CUT_SANDSTONE), 4, 1, z); put(S(CHISELED_SANDSTONE), 4, 2, z); put(S(CUT_SANDSTONE), wide - 5, 1, z); put(S(CHISELED_SANDSTONE), wide - 5, 2, z);
        }
        put(S(ORANGE_TERRACOTTA), 10, 0, 7); put(S(ORANGE_TERRACOTTA), 10, 0, 8); put(S(ORANGE_TERRACOTTA), 9, 0, 9); put(S(ORANGE_TERRACOTTA), 11, 0, 9);
        put(S(ORANGE_TERRACOTTA), 8, 0, 10); put(S(ORANGE_TERRACOTTA), 12, 0, 10); put(S(ORANGE_TERRACOTTA), 7, 0, 10); put(S(ORANGE_TERRACOTTA), 13, 0, 10);
        put(S(ORANGE_TERRACOTTA), 9, 0, 11); put(S(ORANGE_TERRACOTTA), 11, 0, 11); put(S(ORANGE_TERRACOTTA), 10, 0, 12); put(S(ORANGE_TERRACOTTA), 10, 0, 13);
        put(S(BLUE_TERRACOTTA), 10, 0, 10);
        for (int x = 0; x <= wide - 1; x += wide - 1) {
            put(S(CUT_SANDSTONE), x, 2, 1); put(S(ORANGE_TERRACOTTA), x, 2, 2); put(S(CUT_SANDSTONE), x, 2, 3); put(S(CUT_SANDSTONE), x, 3, 1);
            put(S(ORANGE_TERRACOTTA), x, 3, 2); put(S(CUT_SANDSTONE), x, 3, 3); put(S(ORANGE_TERRACOTTA), x, 4, 1); put(S(CHISELED_SANDSTONE), x, 4, 2);
            put(S(ORANGE_TERRACOTTA), x, 4, 3); put(S(CUT_SANDSTONE), x, 5, 1); put(S(ORANGE_TERRACOTTA), x, 5, 2); put(S(CUT_SANDSTONE), x, 5, 3);
            put(S(ORANGE_TERRACOTTA), x, 6, 1); put(S(CHISELED_SANDSTONE), x, 6, 2); put(S(ORANGE_TERRACOTTA), x, 6, 3); put(S(ORANGE_TERRACOTTA), x, 7, 1);
            put(S(ORANGE_TERRACOTTA), x, 7, 2); put(S(ORANGE_TERRACOTTA), x, 7, 3); put(S(CUT_SANDSTONE), x, 8, 1); put(S(CUT_SANDSTONE), x, 8, 2);
            put(S(CUT_SANDSTONE), x, 8, 3);
        }
        for (int x = 2; x <= wide - 3; x += wide - 3 - 2) {
            put(S(CUT_SANDSTONE), x - 1, 2, 0); put(S(ORANGE_TERRACOTTA), x, 2, 0); put(S(CUT_SANDSTONE), x + 1, 2, 0); put(S(CUT_SANDSTONE), x - 1, 3, 0);
            put(S(ORANGE_TERRACOTTA), x, 3, 0); put(S(CUT_SANDSTONE), x + 1, 3, 0); put(S(ORANGE_TERRACOTTA), x - 1, 4, 0); put(S(CHISELED_SANDSTONE), x, 4, 0);
            put(S(ORANGE_TERRACOTTA), x + 1, 4, 0); put(S(CUT_SANDSTONE), x - 1, 5, 0); put(S(ORANGE_TERRACOTTA), x, 5, 0); put(S(CUT_SANDSTONE), x + 1, 5, 0);
            put(S(ORANGE_TERRACOTTA), x - 1, 6, 0); put(S(CHISELED_SANDSTONE), x, 6, 0); put(S(ORANGE_TERRACOTTA), x + 1, 6, 0);
            put(S(ORANGE_TERRACOTTA), x - 1, 7, 0); put(S(ORANGE_TERRACOTTA), x, 7, 0); put(S(ORANGE_TERRACOTTA), x + 1, 7, 0); put(S(CUT_SANDSTONE), x - 1, 8, 0);
            put(S(CUT_SANDSTONE), x, 8, 0); put(S(CUT_SANDSTONE), x + 1, 8, 0);
        }
        box(8, 4, 0, 12, 6, 0, S(CUT_SANDSTONE)); put(S(AIR), 8, 6, 0); put(S(AIR), 12, 6, 0); put(S(ORANGE_TERRACOTTA), 9, 5, 0);
        put(S(CHISELED_SANDSTONE), 10, 5, 0); put(S(ORANGE_TERRACOTTA), 11, 5, 0); box(8, -14, 8, 12, -11, 12, S(CUT_SANDSTONE));
        box(8, -10, 8, 12, -10, 12, S(CHISELED_SANDSTONE)); box(8, -9, 8, 12, -9, 12, S(CUT_SANDSTONE)); box(8, -8, 8, 12, -1, 12, S(SANDSTONE));
        box(9, -11, 9, 11, -1, 11, S(AIR)); put(S(STONE_PRESSURE_PLATE), 10, -11, 10); box(9, -13, 9, 11, -13, 11, S(TNT), S(AIR)); put(S(AIR), 8, -11, 10);
        put(S(AIR), 8, -10, 10); put(S(CHISELED_SANDSTONE), 7, -10, 10); put(S(CUT_SANDSTONE), 7, -11, 10); put(S(AIR), 12, -11, 10); put(S(AIR), 12, -10, 10);
        put(S(CHISELED_SANDSTONE), 13, -10, 10); put(S(CUT_SANDSTONE), 13, -11, 10); put(S(AIR), 10, -11, 8); put(S(AIR), 10, -10, 8);
        put(S(CHISELED_SANDSTONE), 10, -10, 7); put(S(CUT_SANDSTONE), 10, -11, 7); put(S(AIR), 10, -11, 12); put(S(AIR), 10, -10, 12);
        put(S(CHISELED_SANDSTONE), 10, -10, 13); put(S(CUT_SANDSTONE), 10, -11, 13);
        constexpr int sides[] = {NORTH, EAST, SOUTH, WEST};
        for (int d : sides) chest(10 + 2 * step_x(d), -11, 10 + 2 * step_z(d));
        cellar();
    }
}
MCCUDA_HD_FN void swamp_hut() {
    if (ground_mean(0)) {
        box(1, 1, 1, 5, 1, 7, S(SPRUCE_PLANKS)); box(1, 4, 2, 5, 4, 7, S(SPRUCE_PLANKS)); box(2, 1, 0, 4, 1, 0, S(SPRUCE_PLANKS));
        box(2, 2, 2, 3, 3, 2, S(SPRUCE_PLANKS)); box(1, 2, 3, 1, 3, 6, S(SPRUCE_PLANKS)); box(5, 2, 3, 5, 3, 6, S(SPRUCE_PLANKS));
        box(2, 2, 7, 4, 3, 7, S(SPRUCE_PLANKS)); box(1, 0, 2, 1, 3, 2, S(OAK_LOG)); box(5, 0, 2, 5, 3, 2, S(OAK_LOG)); box(1, 0, 7, 1, 3, 7, S(OAK_LOG));
        box(5, 0, 7, 5, 3, 7, S(OAK_LOG)); put(S(OAK_FENCE), 2, 3, 2); put(S(OAK_FENCE), 3, 3, 7); put(S(AIR), 1, 3, 4); put(S(AIR), 5, 3, 4); put(S(AIR), 5, 3, 5);
        put(S(POTTED_RED_MUSHROOM), 1, 3, 5); put(S(CRAFTING_TABLE), 3, 2, 6); put(S(CAULDRON), 4, 2, 6); put(S(OAK_FENCE), 1, 2, 1); put(S(OAK_FENCE), 5, 2, 1);
        int northStairs = with(S(SPRUCE_STAIRS), P_FACING, NORTH);
        int eastStairs = with(S(SPRUCE_STAIRS), P_FACING, EAST);
        int westStairs = with(S(SPRUCE_STAIRS), P_FACING, WEST);
        int southStairs = with(S(SPRUCE_STAIRS), P_FACING, SOUTH);
        box(0, 4, 1, 6, 4, 1, northStairs); box(0, 4, 2, 0, 4, 7, eastStairs); box(6, 4, 2, 6, 4, 7, westStairs); box(0, 4, 8, 6, 4, 8, southStairs);
        put(with(northStairs, P_SHAPE, PropValue::SHAPE_OUTER_RIGHT), 0, 4, 1); put(with(northStairs, P_SHAPE, PropValue::SHAPE_OUTER_LEFT), 6, 4, 1);
        put(with(southStairs, P_SHAPE, PropValue::SHAPE_OUTER_LEFT), 0, 4, 8); put(with(southStairs, P_SHAPE, PropValue::SHAPE_OUTER_RIGHT), 6, 4, 8);
        for (int z = 2; z <= 7; z += 5) {
            for (int x = 1; x <= 5; x += 4) down(S(OAK_LOG), x, -1, z);
        }
    }
}

MCCUDA_HD_FN void place_sand(int, int, int) {}             // the sand comes after all the pieces: see after_place
MCCUDA_HD_FN void cellar() {
    int x = 16, y = -4, z = 13;
    int stairs = with(S(SANDSTONE_STAIRS), P_FACING, WEST);
    put(stairs, 13, -1, 17); put(stairs, 14, -2, 17); put(stairs, 15, -3, 17);
    int sand = S(SAND), stone = S(SANDSTONE);
    bool variant_b = l.own.next_boolean();
    put(sand, x - 4, y + 4, z + 4); put(sand, x - 3, y + 4, z + 4); put(sand, x - 2, y + 4, z + 4); put(sand, x - 1, y + 4, z + 4); put(sand, x, y + 4, z + 4);
    put(sand, x - 2, y + 3, z + 4); put(variant_b ? sand : stone, x - 1, y + 3, z + 4); put(!variant_b ? sand : stone, x, y + 3, z + 4);
    put(sand, x - 1, y + 2, z + 4); put(stone, x, y + 2, z + 4); put(sand, x, y + 1, z + 4);
    int cut = S(CUT_SANDSTONE), carved = S(CHISELED_SANDSTONE);
    box(x - 3, y + 1, z - 3, x - 3, y + 1, z + 2, cut, true); box(x + 3, y + 1, z - 3, x + 3, y + 1, z + 2, cut, true);
    box(x - 3, y + 1, z - 3, x + 3, y + 1, z - 2, cut, true); box(x - 3, y + 1, z + 3, x + 3, y + 1, z + 3, cut, true);
    box(x - 3, y + 2, z - 3, x - 3, y + 2, z + 2, carved, true); box(x + 3, y + 2, z - 3, x + 3, y + 2, z + 2, carved, true);
    box(x - 3, y + 2, z - 3, x + 3, y + 2, z - 2, carved, true); box(x - 3, y + 2, z + 3, x + 3, y + 2, z + 3, carved, true);
    box(x - 3, -1, z - 3, x - 3, -1, z + 2, cut, true); box(x + 3, -1, z - 3, x + 3, -1, z + 2, cut, true);
    box(x - 3, -1, z - 3, x + 3, -1, z - 2, cut, true); box(x - 3, -1, z + 3, x + 3, -1, z + 3, cut, true);
    for (int i = x - 2; i <= x + 2; i++) for (int k = z - 2; k <= z + 2; k++) put(l.own.next_float() < 0.33f ? stone : sand, i, y + 4, k);
    int orange = S(ORANGE_TERRACOTTA);
    put(S(BLUE_TERRACOTTA), x, y, z); put(orange, x + 1, y, z - 1); put(orange, x + 1, y, z + 1); put(orange, x - 1, y, z - 1);
    put(orange, x - 1, y, z + 1); put(orange, x + 2, y, z); put(orange, x - 2, y, z); put(orange, x, y, z + 2);
    put(orange, x, y, z - 2); put(orange, x + 3, y, z); put(cut, x + 4, y + 1, z); put(carved, x + 4, y + 2, z); put(orange, x - 3, y, z);
    put(cut, x - 4, y + 1, z); put(carved, x - 4, y + 2, z); put(orange, x, y, z + 3); put(orange, x, y, z - 3); put(cut, x, y + 1, z - 4);
    put(carved, x, -2, z - 4);
}
MCCUDA_HD_FN void pyramid_sand(int64_t seed) {           // DesertPyramidStructure.afterPlace
    Pos sands[96];
    int n = 0;
    auto add = [&](int x, int y, int z) {
        Pos q = world(x, y, z);
        int i = 0;
        while (i < n && (sands[i].y != q.y ? sands[i].y < q.y : sands[i].z != q.z ? sands[i].z < q.z : sands[i].x < q.x)) i++;
        if (i < n && sands[i].x == q.x && sands[i].y == q.y && sands[i].z == q.z) return;
        for (int k = n; k > i; k--) sands[k] = sands[k - 1];
        sands[i] = q; n++;
    };
    int x = 16, y = -4, z = 13;
    for (int j = y + 1; j <= y + 3; j++) for (int i = x - 2; i <= x + 2; i++) for (int k = z - 2; k <= z + 2; k++) add(i, j, k);
    add(x + 3, y + 1, z); add(x + 3, y + 2, z); add(x - 3, y + 1, z); add(x - 3, y + 2, z); add(x, y + 1, z + 3); add(x, y + 2, z + 3); add(x, y + 1, z - 3); add(x, y + 2, z - 3);
    Pos lo = world(x - 2, y + 4, z - 2), hi = world(x + 2, y + 4, z + 2);
    LegacyRandomSource a = LegacyRandomSource::from_seed(seed);
    LegacyRandomSource roof = random_at(LegacyPositional::fork(a), imin(lo.x, hi.x), lo.y, imin(lo.z, hi.z));
    int rx = imin(lo.x, hi.x) + roof.next_int(iabs(hi.x - lo.x) + 1), rz = imin(lo.z, hi.z) + roof.next_int(iabs(hi.z - lo.z) + 1);
    Pos c = p.box.center();
    LegacyRandomSource b = LegacyRandomSource::from_seed(seed);
    LegacyRandomSource q = random_at(LegacyPositional::fork(b), c.x, c.y, c.z);
    for (int i = n; i > 1; i--) { int k = q.next_int(i); Pos v = sands[i - 1]; sands[i - 1] = sands[k]; sands[k] = v; }
    int suspicious = imin(n, 5 + q.next_int(3));
    for (int i = 0; i < n; i++) if (bb.holds(sands[i])) l.set(sands[i], i < suspicious ? S(SUSPICIOUS_SAND) : S(SAND));
    Pos top{rx, lo.y, rz};
    if (bb.holds(top)) l.set(top, S(SUSPICIOUS_SAND));
}
