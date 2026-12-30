#pragma once
// Written by verify/generate_shapes.py from the game itself: do not edit.
namespace mccuda {
constexpr int MAX_BOXES = 15;
enum ShapeKind : uint8_t { KIND_BOX, KIND_STAIR, KIND_SLAB, KIND_SNOW, KIND_FENCE, KIND_NETHER_FENCE, KIND_WALL, KIND_PANE, KIND_GATE, KIND_TABLE, KIND_POWDER, KIND_SCAFFOLD, KIND_BAMBOO, KIND_SPIKE };

// Blocks made of several boxes, or whose box turns with the state
MCCUDA_HD int table_boxes(uint16_t id, uint8_t meta, AABB* o) {
    int n = 0;
    auto box = [&](float a, float b, float c, float d, float e, float f) { o[n++] = {a, b, c, d, e, f}; };
    switch (id) {
    case 119: case 120: case 121: case 122: case 123: case 124: case 125: case 126: case 127: case 128: case 129: case 130: case 131: case 132: case 133: case 134:
        switch (meta) {
            case 0: default: box(0.0f, 0.0f, 0.0f, 0.1875f, 0.5625f, 0.1875f); box(0.0f, 0.0f, 0.8125f, 0.1875f, 0.5625f, 1.0f); box(0.0f, 0.1875f, 0.1875f, 1.0f, 0.5625f, 0.8125f); box(0.1875f, 0.1875f, 0.0f, 1.0f, 0.5625f, 0.1875f); box(0.1875f, 0.1875f, 0.8125f, 1.0f, 0.5625f, 1.0f); break;
            case 1: box(0.8125f, 0.0f, 0.0f, 1.0f, 0.5625f, 0.1875f); box(0.8125f, 0.0f, 0.8125f, 1.0f, 0.5625f, 1.0f); box(0.0f, 0.1875f, 0.0f, 0.8125f, 0.5625f, 1.0f); box(0.8125f, 0.1875f, 0.1875f, 1.0f, 0.5625f, 0.8125f); break;
            case 2: box(0.0f, 0.0f, 0.0f, 0.1875f, 0.5625f, 0.1875f); box(0.8125f, 0.0f, 0.0f, 1.0f, 0.5625f, 0.1875f); box(0.0f, 0.1875f, 0.1875f, 1.0f, 0.5625f, 1.0f); box(0.1875f, 0.1875f, 0.0f, 0.8125f, 0.5625f, 0.1875f); break;
            case 3: box(0.0f, 0.0f, 0.8125f, 0.1875f, 0.5625f, 1.0f); box(0.8125f, 0.0f, 0.8125f, 1.0f, 0.5625f, 1.0f); box(0.0f, 0.1875f, 0.0f, 1.0f, 0.5625f, 0.8125f); box(0.1875f, 0.1875f, 0.8125f, 0.8125f, 0.5625f, 1.0f); break;
        } break;
    case 150:
        box(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.25f); box(0.375f, 0.375f, 0.25f, 0.625f, 0.625f, 1.25f); break;
    case 223: case 224: case 225: case 226: case 227: case 228: case 229: case 230: case 231: case 232: case 233: case 234: case 235:
        switch (meta) {
            case 0: default: box(0.0f, 0.0f, 0.0f, 0.3125f, 0.25f, 1.0f); box(0.0f, 0.25f, 0.0f, 0.1875f, 1.0f, 1.0f); box(0.1875f, 0.75f, 0.0f, 0.3125f, 1.0f, 1.0f); break;
            case 1: box(0.6875f, 0.0f, 0.0f, 1.0f, 0.25f, 1.0f); box(0.8125f, 0.25f, 0.0f, 1.0f, 1.0f, 1.0f); box(0.6875f, 0.75f, 0.0f, 0.8125f, 1.0f, 1.0f); break;
            case 2: box(0.0f, 0.0f, 0.0f, 1.0f, 0.25f, 0.3125f); box(0.0f, 0.25f, 0.0f, 1.0f, 1.0f, 0.1875f); box(0.0f, 0.75f, 0.1875f, 1.0f, 1.0f, 0.3125f); break;
            case 3: box(0.0f, 0.0f, 0.6875f, 1.0f, 0.25f, 1.0f); box(0.0f, 0.25f, 0.8125f, 1.0f, 1.0f, 1.0f); box(0.0f, 0.75f, 0.6875f, 1.0f, 1.0f, 0.8125f); break;
        } break;
    case 265: case 308: case 711: case 712: case 713: case 714: case 715: case 716: case 717: case 718: case 719: case 720: case 999: case 1000: case 1190: case 1191: case 1192: case 1193: case 1194: case 1195: case 1196: case 1197:
        switch (meta) {
            case 0: case 7: case 8: case 13: case 16: case 23: case 24: case 29: default: box(0.8125f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f); break;
            case 1: case 4: case 11: case 12: case 17: case 20: case 27: case 28: box(0.0f, 0.0f, 0.8125f, 1.0f, 1.0f, 1.0f); break;
            case 2: case 5: case 10: case 15: case 18: case 21: case 26: case 31: box(0.0f, 0.0f, 0.0f, 0.1875f, 1.0f, 1.0f); break;
            case 3: case 6: case 9: case 14: case 19: case 22: case 25: case 30: box(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.1875f); break;
        } break;
    case 266:
        switch (meta) {
            case 0: default: box(0.0f, 0.0f, 0.0f, 0.1875f, 1.0f, 1.0f); break;
            case 1: box(0.8125f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f); break;
            case 2: box(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.1875f); break;
            case 3: box(0.0f, 0.0f, 0.8125f, 1.0f, 1.0f, 1.0f); break;
        } break;
    case 293: case 294: case 295: case 296: case 297: case 298: case 299: case 300: case 301: case 302: case 303: case 304: case 305:
        switch (meta) {
            case 0: case 1: default: box(0.375f, 0.875f, 0.0f, 0.625f, 1.0f, 1.0f); break;
            case 2: case 3: box(0.0f, 0.875f, 0.375f, 1.0f, 1.0f, 0.625f); break;
        } break;
    case 351:
        switch (meta) {
            case 0: default: box(0.0625f, 0.0f, 0.0625f, 0.9375f, 0.5f, 0.9375f); break;
            case 1: box(0.1875f, 0.0f, 0.0625f, 0.9375f, 0.5f, 0.9375f); break;
            case 2: box(0.3125f, 0.0f, 0.0625f, 0.9375f, 0.5f, 0.9375f); break;
            case 3: box(0.4375f, 0.0f, 0.0625f, 0.9375f, 0.5f, 0.9375f); break;
            case 4: box(0.5625f, 0.0f, 0.0625f, 0.9375f, 0.5f, 0.9375f); break;
            case 5: box(0.6875f, 0.0f, 0.0625f, 0.9375f, 0.5f, 0.9375f); break;
            case 6: box(0.8125f, 0.0f, 0.0625f, 0.9375f, 0.5f, 0.9375f); break;
        } break;
    case 369: case 370: case 371: case 372: case 373: case 374: case 375: case 376: case 377: case 378: case 379: case 584: case 991: case 992: case 1198: case 1199: case 1200: case 1201: case 1202: case 1203: case 1204: case 1205:
        switch (meta) {
            case 0: case 4: case 8: case 12: case 16: case 20: case 24: case 28: default: box(0.0f, 0.0f, 0.0f, 1.0f, 0.1875f, 1.0f); break;
            case 1: case 3: case 17: case 19: box(0.0f, 0.0f, 0.0f, 0.1875f, 1.0f, 1.0f); break;
            case 2: case 6: case 10: case 14: case 18: case 22: case 26: case 30: box(0.0f, 0.8125f, 0.0f, 1.0f, 1.0f, 1.0f); break;
            case 5: case 7: case 21: case 23: box(0.8125f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f); break;
            case 9: case 11: case 25: case 27: box(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.1875f); break;
            case 13: case 15: case 29: case 31: box(0.0f, 0.0f, 0.8125f, 1.0f, 1.0f, 1.0f); break;
        } break;
    case 404: case 405: case 406: case 407: case 408: case 409: case 410: case 411: case 412:
        switch (meta) {
            case 0: default: box(0.40625f, 0.0f, 0.40625f, 0.59375f, 1.0f, 0.59375f); break;
            case 1: box(0.0f, 0.40625f, 0.40625f, 1.0f, 0.59375f, 0.59375f); break;
            case 2: box(0.40625f, 0.40625f, 0.0f, 0.59375f, 0.59375f, 1.0f); break;
        } break;
    case 440:
        box(0.0625f, 0.0f, 0.0625f, 0.9375f, 0.125f, 0.9375f); box(0.4375f, 0.125f, 0.4375f, 0.5625f, 0.875f, 0.5625f); break;
    case 441: case 442: case 443: case 444:
        box(0.0f, 0.0f, 0.0f, 0.125f, 1.0f, 0.25f); box(0.0f, 0.0f, 0.75f, 0.125f, 1.0f, 1.0f); box(0.125f, 0.0f, 0.0f, 0.25f, 1.0f, 0.125f); box(0.125f, 0.0f, 0.875f, 0.25f, 1.0f, 1.0f); box(0.75f, 0.0f, 0.0f, 1.0f, 1.0f, 0.125f); box(0.75f, 0.0f, 0.875f, 1.0f, 1.0f, 1.0f); box(0.875f, 0.0f, 0.125f, 1.0f, 1.0f, 0.25f); box(0.875f, 0.0f, 0.75f, 1.0f, 1.0f, 0.875f); box(0.0f, 0.1875f, 0.25f, 1.0f, 0.25f, 0.75f); box(0.125f, 0.1875f, 0.125f, 0.875f, 0.25f, 0.25f); box(0.125f, 0.1875f, 0.75f, 0.875f, 0.25f, 0.875f); box(0.25f, 0.1875f, 0.0f, 0.75f, 1.0f, 0.125f); box(0.25f, 0.1875f, 0.875f, 0.75f, 1.0f, 1.0f); box(0.0f, 0.25f, 0.25f, 0.125f, 1.0f, 0.75f); box(0.875f, 0.25f, 0.25f, 1.0f, 1.0f, 0.75f); break;
    case 451:
        box(0.3125f, 0.5f, 0.75f, 0.6875f, 0.6875f, 1.0f); box(0.1875f, 0.5625f, 0.5625f, 0.3125f, 0.6875f, 1.0f); box(0.3125f, 0.5625f, 0.5625f, 0.8125f, 0.6875f, 0.75f); box(0.6875f, 0.5625f, 0.75f, 0.8125f, 0.6875f, 1.0f); break;
    case 511: case 513: case 515: case 517: case 519: case 521:
        switch (meta) {
            case 0: default: box(0.0f, 0.25f, 0.25f, 0.5f, 0.75f, 0.75f); break;
            case 1: box(0.5f, 0.25f, 0.25f, 1.0f, 0.75f, 0.75f); break;
            case 2: box(0.25f, 0.25f, 0.0f, 0.75f, 0.75f, 0.5f); break;
            case 3: box(0.25f, 0.25f, 0.5f, 0.75f, 0.75f, 1.0f); break;
        } break;
    case 523:
        switch (meta) {
            case 0: default: box(0.0f, 0.25f, 0.1875f, 0.5f, 0.75f, 0.8125f); break;
            case 1: box(0.5f, 0.25f, 0.1875f, 1.0f, 0.75f, 0.8125f); break;
            case 2: box(0.1875f, 0.25f, 0.0f, 0.8125f, 0.75f, 0.5f); break;
            case 3: box(0.1875f, 0.25f, 0.5f, 0.8125f, 0.75f, 1.0f); break;
        } break;
    case 524: case 525: case 526:
        switch (meta) {
            case 0: case 1: default: box(0.125f, 0.0f, 0.125f, 0.875f, 0.25f, 0.875f); box(0.1875f, 0.25f, 0.25f, 0.8125f, 0.3125f, 0.75f); box(0.25f, 0.3125f, 0.375f, 0.75f, 1.0f, 0.625f); box(0.0f, 0.625f, 0.1875f, 0.25f, 1.0f, 0.8125f); box(0.25f, 0.625f, 0.1875f, 1.0f, 1.0f, 0.375f); box(0.25f, 0.625f, 0.625f, 1.0f, 1.0f, 0.8125f); box(0.75f, 0.625f, 0.375f, 1.0f, 1.0f, 0.625f); break;
            case 2: case 3: box(0.125f, 0.0f, 0.125f, 0.875f, 0.25f, 0.875f); box(0.25f, 0.25f, 0.1875f, 0.75f, 0.3125f, 0.8125f); box(0.375f, 0.3125f, 0.25f, 0.625f, 1.0f, 0.75f); box(0.1875f, 0.625f, 0.0f, 0.375f, 1.0f, 1.0f); box(0.375f, 0.625f, 0.0f, 0.8125f, 1.0f, 0.25f); box(0.375f, 0.625f, 0.75f, 0.8125f, 1.0f, 1.0f); box(0.625f, 0.625f, 0.25f, 0.8125f, 1.0f, 0.75f); break;
        } break;
    case 534:
        switch (meta) {
            case 0: default: box(0.25f, 0.25f, 0.25f, 0.75f, 0.6875f, 0.75f); box(0.75f, 0.25f, 0.375f, 1.0f, 0.5f, 0.625f); box(0.0f, 0.625f, 0.0f, 0.25f, 0.6875f, 1.0f); box(0.25f, 0.625f, 0.0f, 1.0f, 0.6875f, 0.25f); box(0.25f, 0.625f, 0.75f, 1.0f, 0.6875f, 1.0f); box(0.75f, 0.625f, 0.25f, 1.0f, 0.6875f, 0.75f); box(0.0f, 0.6875f, 0.0f, 0.125f, 1.0f, 1.0f); box(0.125f, 0.6875f, 0.0f, 1.0f, 1.0f, 0.125f); box(0.125f, 0.6875f, 0.875f, 1.0f, 1.0f, 1.0f); box(0.875f, 0.6875f, 0.125f, 1.0f, 1.0f, 0.875f); break;
            case 1: box(0.0f, 0.25f, 0.375f, 0.75f, 0.5f, 0.625f); box(0.25f, 0.25f, 0.25f, 0.75f, 0.6875f, 0.375f); box(0.25f, 0.25f, 0.625f, 0.75f, 0.6875f, 0.75f); box(0.25f, 0.5f, 0.375f, 0.75f, 0.6875f, 0.625f); box(0.0f, 0.625f, 0.0f, 0.25f, 0.6875f, 1.0f); box(0.25f, 0.625f, 0.0f, 1.0f, 0.6875f, 0.25f); box(0.25f, 0.625f, 0.75f, 1.0f, 0.6875f, 1.0f); box(0.75f, 0.625f, 0.25f, 1.0f, 0.6875f, 0.75f); box(0.0f, 0.6875f, 0.0f, 0.125f, 1.0f, 1.0f); box(0.125f, 0.6875f, 0.0f, 1.0f, 1.0f, 0.125f); box(0.125f, 0.6875f, 0.875f, 1.0f, 1.0f, 1.0f); box(0.875f, 0.6875f, 0.125f, 1.0f, 1.0f, 0.875f); break;
            case 2: box(0.25f, 0.25f, 0.25f, 0.75f, 0.6875f, 0.75f); box(0.375f, 0.25f, 0.75f, 0.625f, 0.5f, 1.0f); box(0.0f, 0.625f, 0.0f, 0.25f, 0.6875f, 1.0f); box(0.25f, 0.625f, 0.0f, 1.0f, 0.6875f, 0.25f); box(0.25f, 0.625f, 0.75f, 1.0f, 0.6875f, 1.0f); box(0.75f, 0.625f, 0.25f, 1.0f, 0.6875f, 0.75f); box(0.0f, 0.6875f, 0.0f, 0.125f, 1.0f, 1.0f); box(0.125f, 0.6875f, 0.0f, 1.0f, 1.0f, 0.125f); box(0.125f, 0.6875f, 0.875f, 1.0f, 1.0f, 1.0f); box(0.875f, 0.6875f, 0.125f, 1.0f, 1.0f, 0.875f); break;
            case 3: box(0.25f, 0.25f, 0.25f, 0.75f, 0.6875f, 0.75f); box(0.375f, 0.25f, 0.0f, 0.625f, 0.5f, 0.25f); box(0.0f, 0.625f, 0.0f, 0.25f, 0.6875f, 1.0f); box(0.25f, 0.625f, 0.0f, 1.0f, 0.6875f, 0.25f); box(0.25f, 0.625f, 0.75f, 1.0f, 0.6875f, 1.0f); box(0.75f, 0.625f, 0.25f, 1.0f, 0.6875f, 0.75f); box(0.0f, 0.6875f, 0.0f, 0.125f, 1.0f, 1.0f); box(0.125f, 0.6875f, 0.0f, 1.0f, 1.0f, 0.125f); box(0.125f, 0.6875f, 0.875f, 1.0f, 1.0f, 1.0f); box(0.875f, 0.6875f, 0.125f, 1.0f, 1.0f, 0.875f); break;
            case 4: box(0.375f, 0.0f, 0.375f, 0.625f, 0.6875f, 0.625f); box(0.25f, 0.25f, 0.25f, 0.375f, 0.6875f, 0.75f); box(0.375f, 0.25f, 0.25f, 0.75f, 0.6875f, 0.375f); box(0.375f, 0.25f, 0.625f, 0.75f, 0.6875f, 0.75f); box(0.625f, 0.25f, 0.375f, 0.75f, 0.6875f, 0.625f); box(0.0f, 0.625f, 0.0f, 0.25f, 0.6875f, 1.0f); box(0.25f, 0.625f, 0.0f, 1.0f, 0.6875f, 0.25f); box(0.25f, 0.625f, 0.75f, 1.0f, 0.6875f, 1.0f); box(0.75f, 0.625f, 0.25f, 1.0f, 0.6875f, 0.75f); box(0.0f, 0.6875f, 0.0f, 0.125f, 1.0f, 1.0f); box(0.125f, 0.6875f, 0.0f, 1.0f, 1.0f, 0.125f); box(0.125f, 0.6875f, 0.875f, 1.0f, 1.0f, 1.0f); box(0.875f, 0.6875f, 0.125f, 1.0f, 1.0f, 0.875f); break;
        } break;
    case 888:
        switch (meta) {
            case 0: default: box(0.375f, 0.0f, 0.375f, 0.625f, 0.375f, 0.625f); break;
            case 1: box(0.1875f, 0.0f, 0.1875f, 0.8125f, 0.375f, 0.8125f); break;
            case 2: box(0.125f, 0.0f, 0.125f, 0.875f, 0.375f, 0.875f); break;
            case 3: box(0.125f, 0.0f, 0.125f, 0.875f, 0.4375f, 0.875f); break;
        } break;
    case 937:
        box(0.0f, 0.0f, 0.0f, 0.125f, 1.0f, 0.125f); box(0.0f, 0.0f, 0.875f, 0.125f, 1.0f, 1.0f); box(0.875f, 0.0f, 0.0f, 1.0f, 1.0f, 0.125f); box(0.875f, 0.0f, 0.875f, 1.0f, 1.0f, 1.0f); box(0.0f, 0.875f, 0.125f, 1.0f, 1.0f, 0.875f); box(0.125f, 0.875f, 0.0f, 0.875f, 1.0f, 0.125f); box(0.125f, 0.875f, 0.875f, 0.875f, 1.0f, 1.0f); break;
    case 944:
        switch (meta) {
            case 0: default: box(0.25f, 0.125f, 0.25f, 1.0f, 0.875f, 0.75f); box(0.4375f, 0.3125f, 0.125f, 0.8125f, 0.6875f, 0.25f); box(0.4375f, 0.3125f, 0.75f, 0.8125f, 0.6875f, 0.875f); box(0.0f, 0.375f, 0.125f, 0.4375f, 0.625f, 0.25f); box(0.0f, 0.375f, 0.75f, 0.4375f, 0.625f, 0.875f); break;
            case 1: box(0.0f, 0.125f, 0.25f, 0.75f, 0.875f, 0.75f); box(0.1875f, 0.3125f, 0.125f, 0.5625f, 0.6875f, 0.25f); box(0.1875f, 0.3125f, 0.75f, 0.5625f, 0.6875f, 0.875f); box(0.5625f, 0.375f, 0.125f, 1.0f, 0.625f, 0.25f); box(0.5625f, 0.375f, 0.75f, 1.0f, 0.625f, 0.875f); break;
            case 2: box(0.25f, 0.125f, 0.25f, 0.75f, 0.875f, 1.0f); box(0.125f, 0.3125f, 0.4375f, 0.25f, 0.6875f, 0.8125f); box(0.75f, 0.3125f, 0.4375f, 0.875f, 0.6875f, 0.8125f); box(0.125f, 0.375f, 0.0f, 0.25f, 0.625f, 0.4375f); box(0.75f, 0.375f, 0.0f, 0.875f, 0.625f, 0.4375f); break;
            case 3: box(0.25f, 0.125f, 0.0f, 0.75f, 0.875f, 0.75f); box(0.125f, 0.3125f, 0.1875f, 0.25f, 0.6875f, 0.5625f); box(0.75f, 0.3125f, 0.1875f, 0.875f, 0.6875f, 0.5625f); box(0.125f, 0.375f, 0.5625f, 0.25f, 0.625f, 1.0f); box(0.75f, 0.375f, 0.5625f, 0.875f, 0.625f, 1.0f); break;
        } break;
    case 945:
        box(0.0f, 0.0f, 0.0f, 1.0f, 0.125f, 1.0f); box(0.25f, 0.125f, 0.25f, 0.75f, 0.875f, 0.75f); break;
    case 948:
        switch (meta) {
            case 0: case 1: default: box(0.25f, 0.0f, 0.0f, 0.75f, 1.0f, 1.0f); break;
            case 2: case 3: box(0.0f, 0.0f, 0.25f, 1.0f, 1.0f, 0.75f); break;
        } break;
    case 949: case 950: case 951: case 952: case 953: case 954: case 955: case 956: case 957: case 958:
        switch (meta) {
            case 0: default: box(0.3125f, 0.0f, 0.3125f, 0.6875f, 0.4375f, 0.6875f); box(0.375f, 0.4375f, 0.375f, 0.625f, 0.5625f, 0.625f); break;
            case 1: box(0.3125f, 0.0625f, 0.3125f, 0.6875f, 0.5f, 0.6875f); box(0.375f, 0.5f, 0.375f, 0.625f, 0.625f, 0.625f); break;
        } break;
    case 1009:
        box(0.0f, 0.0f, 0.0f, 1.0f, 0.125f, 1.0f); box(0.0f, 0.125f, 0.0f, 0.125f, 1.0f, 1.0f); box(0.125f, 0.125f, 0.0f, 1.0f, 1.0f, 0.125f); box(0.125f, 0.125f, 0.875f, 1.0f, 1.0f, 1.0f); box(0.875f, 0.125f, 0.125f, 1.0f, 1.0f, 0.875f); break;
    case 1044: case 1045: case 1046: case 1047: case 1048: case 1049: case 1050: case 1051: case 1052: case 1053: case 1054: case 1055: case 1056: case 1057: case 1058: case 1059: case 1060:
        switch (meta) {
            case 0: default: box(0.4375f, 0.0f, 0.4375f, 0.5625f, 0.375f, 0.5625f); break;
            case 1: box(0.3125f, 0.0f, 0.375f, 0.6875f, 0.375f, 0.5625f); break;
            case 2: box(0.3125f, 0.0f, 0.375f, 0.625f, 0.375f, 0.6875f); break;
            case 3: box(0.3125f, 0.0f, 0.3125f, 0.6875f, 0.375f, 0.625f); break;
        } break;
    case 1061: case 1062: case 1063: case 1064: case 1065: case 1066: case 1067: case 1068: case 1069: case 1070: case 1071: case 1072: case 1073: case 1074: case 1075: case 1076: case 1077:
        box(0.0625f, 0.0f, 0.0625f, 0.9375f, 0.5f, 0.9375f); box(0.4375f, 0.5f, 0.4375f, 0.5625f, 0.875f, 0.5625f); break;
    case 1079: case 1081:
        switch (meta) {
            case 0: default: box(0.1875f, 0.0f, 0.1875f, 0.8125f, 0.4375f, 0.8125f); break;
            case 1: box(0.1875f, 0.5625f, 0.1875f, 0.8125f, 1.0f, 0.8125f); break;
            case 2: box(0.0f, 0.1875f, 0.1875f, 0.4375f, 0.8125f, 0.8125f); break;
            case 3: box(0.5625f, 0.1875f, 0.1875f, 1.0f, 0.8125f, 0.8125f); break;
            case 4: box(0.1875f, 0.1875f, 0.0f, 0.8125f, 0.8125f, 0.4375f); break;
            case 5: box(0.1875f, 0.1875f, 0.5625f, 0.8125f, 0.8125f, 1.0f); break;
        } break;
    case 1082:
        switch (meta) {
            case 0: default: box(0.1875f, 0.0f, 0.1875f, 0.8125f, 0.3125f, 0.8125f); break;
            case 1: box(0.1875f, 0.6875f, 0.1875f, 0.8125f, 1.0f, 0.8125f); break;
            case 2: box(0.0f, 0.1875f, 0.1875f, 0.3125f, 0.8125f, 0.8125f); break;
            case 3: box(0.6875f, 0.1875f, 0.1875f, 1.0f, 0.8125f, 0.8125f); break;
            case 4: box(0.1875f, 0.1875f, 0.0f, 0.8125f, 0.8125f, 0.3125f); break;
            case 5: box(0.1875f, 0.1875f, 0.6875f, 0.8125f, 0.8125f, 1.0f); break;
        } break;
    case 1083:
        switch (meta) {
            case 0: default: box(0.1875f, 0.0f, 0.1875f, 0.8125f, 0.25f, 0.8125f); break;
            case 1: box(0.1875f, 0.75f, 0.1875f, 0.8125f, 1.0f, 0.8125f); break;
            case 2: box(0.0f, 0.1875f, 0.1875f, 0.25f, 0.8125f, 0.8125f); break;
            case 3: box(0.75f, 0.1875f, 0.1875f, 1.0f, 0.8125f, 0.8125f); break;
            case 4: box(0.1875f, 0.1875f, 0.0f, 0.8125f, 0.8125f, 0.25f); break;
            case 5: box(0.1875f, 0.1875f, 0.75f, 0.8125f, 0.8125f, 1.0f); break;
        } break;
    case 1084:
        switch (meta) {
            case 0: default: box(0.25f, 0.0f, 0.25f, 0.75f, 0.1875f, 0.75f); break;
            case 1: box(0.25f, 0.8125f, 0.25f, 0.75f, 1.0f, 0.75f); break;
            case 2: box(0.0f, 0.25f, 0.25f, 0.1875f, 0.75f, 0.75f); break;
            case 3: box(0.8125f, 0.25f, 0.25f, 1.0f, 0.75f, 0.75f); break;
            case 4: box(0.25f, 0.25f, 0.0f, 0.75f, 0.75f, 0.1875f); break;
            case 5: box(0.25f, 0.25f, 0.8125f, 0.75f, 0.75f, 1.0f); break;
        } break;
    case 1247:
        switch (meta) {
            case 0: default: box(0.3125f, 0.0f, 0.3125f, 0.6875f, 0.6875f, 0.6875f); break;
            case 1: case 9: box(0.3125f, 0.0f, 0.3125f, 0.6875f, 1.0f, 0.6875f); break;
            case 2: case 10: box(0.25f, 0.0f, 0.25f, 0.75f, 1.0f, 0.75f); break;
            case 3: case 11: box(0.1875f, 0.0f, 0.1875f, 0.8125f, 1.0f, 0.8125f); break;
            case 4: case 12: box(0.125f, 0.0f, 0.125f, 0.875f, 1.0f, 0.875f); break;
            case 8: box(0.3125f, 0.3125f, 0.3125f, 0.6875f, 1.0f, 0.6875f); break;
        } break;
    case 1248: case 1249:
        switch (meta) {
            case 0: default: box(0.1875f, 0.0f, 0.1875f, 0.5625f, 0.6875f, 0.5625f); break;
            case 1: case 9: box(0.1875f, 0.0f, 0.1875f, 0.5625f, 1.0f, 0.5625f); break;
            case 2: case 10: box(0.125f, 0.0f, 0.125f, 0.625f, 1.0f, 0.625f); break;
            case 3: case 11: box(0.0625f, 0.0f, 0.0625f, 0.6875f, 1.0f, 0.6875f); break;
            case 4: case 12: box(0.0f, 0.0f, 0.0f, 0.75f, 1.0f, 0.75f); break;
            case 8: box(0.1875f, 0.3125f, 0.1875f, 0.5625f, 1.0f, 0.5625f); break;
        } break;
    case 1253: case 1254:
        box(0.375f, 0.0f, 0.375f, 0.625f, 1.0f, 0.625f); box(0.0f, 0.5f, 0.0f, 0.375f, 1.0f, 1.0f); box(0.375f, 0.5f, 0.0f, 1.0f, 1.0f, 0.375f); box(0.375f, 0.5f, 0.625f, 1.0f, 1.0f, 1.0f); box(0.625f, 0.5f, 0.375f, 1.0f, 1.0f, 0.625f); break;
    }
    return n;
}
} // namespace mccuda
