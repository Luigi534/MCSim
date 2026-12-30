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
    case 265: case 308: case 702: case 703: case 704: case 705: case 706: case 707: case 708: case 709: case 710: case 711: case 989: case 990: case 1166: case 1167: case 1168: case 1169: case 1170: case 1171: case 1172: case 1173:
        switch (meta) {
            case 0: case 7: case 8: case 13: default: box(0.8125f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f); break;
            case 1: case 4: case 11: case 12: box(0.0f, 0.0f, 0.8125f, 1.0f, 1.0f, 1.0f); break;
            case 2: case 5: case 10: case 15: box(0.0f, 0.0f, 0.0f, 0.1875f, 1.0f, 1.0f); break;
            case 3: case 6: case 9: case 14: box(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.1875f); break;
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
    case 347:
        switch (meta) {
            case 0: default: box(0.0625f, 0.0f, 0.0625f, 0.9375f, 0.5f, 0.9375f); break;
            case 1: box(0.1875f, 0.0f, 0.0625f, 0.9375f, 0.5f, 0.9375f); break;
            case 2: box(0.3125f, 0.0f, 0.0625f, 0.9375f, 0.5f, 0.9375f); break;
            case 3: box(0.4375f, 0.0f, 0.0625f, 0.9375f, 0.5f, 0.9375f); break;
            case 4: box(0.5625f, 0.0f, 0.0625f, 0.9375f, 0.5f, 0.9375f); break;
            case 5: box(0.6875f, 0.0f, 0.0625f, 0.9375f, 0.5f, 0.9375f); break;
            case 6: box(0.8125f, 0.0f, 0.0625f, 0.9375f, 0.5f, 0.9375f); break;
        } break;
    case 365: case 366: case 367: case 368: case 369: case 370: case 371: case 372: case 373: case 374: case 375: case 580: case 981: case 982: case 1174: case 1175: case 1176: case 1177: case 1178: case 1179: case 1180: case 1181:
        switch (meta) {
            case 0: case 4: case 8: case 12: default: box(0.0f, 0.0f, 0.0f, 1.0f, 0.1875f, 1.0f); break;
            case 1: case 3: box(0.0f, 0.0f, 0.0f, 0.1875f, 1.0f, 1.0f); break;
            case 2: case 6: case 10: case 14: box(0.0f, 0.8125f, 0.0f, 1.0f, 1.0f, 1.0f); break;
            case 5: case 7: box(0.8125f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f); break;
            case 9: case 11: box(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.1875f); break;
            case 13: case 15: box(0.0f, 0.0f, 0.8125f, 1.0f, 1.0f, 1.0f); break;
        } break;
    case 400: case 401: case 402: case 403: case 404: case 405: case 406: case 407: case 408:
        switch (meta) {
            case 0: default: box(0.40625f, 0.0f, 0.40625f, 0.59375f, 1.0f, 0.59375f); break;
            case 1: box(0.0f, 0.40625f, 0.40625f, 1.0f, 0.59375f, 0.59375f); break;
            case 2: box(0.40625f, 0.40625f, 0.0f, 0.59375f, 0.59375f, 1.0f); break;
        } break;
    case 436:
        box(0.0625f, 0.0f, 0.0625f, 0.9375f, 0.125f, 0.9375f); box(0.4375f, 0.125f, 0.4375f, 0.5625f, 0.875f, 0.5625f); break;
    case 437: case 438: case 439: case 440:
        box(0.0f, 0.0f, 0.0f, 0.125f, 1.0f, 0.25f); box(0.0f, 0.0f, 0.75f, 0.125f, 1.0f, 1.0f); box(0.125f, 0.0f, 0.0f, 0.25f, 1.0f, 0.125f); box(0.125f, 0.0f, 0.875f, 0.25f, 1.0f, 1.0f); box(0.75f, 0.0f, 0.0f, 1.0f, 1.0f, 0.125f); box(0.75f, 0.0f, 0.875f, 1.0f, 1.0f, 1.0f); box(0.875f, 0.0f, 0.125f, 1.0f, 1.0f, 0.25f); box(0.875f, 0.0f, 0.75f, 1.0f, 1.0f, 0.875f); box(0.0f, 0.1875f, 0.25f, 1.0f, 0.25f, 0.75f); box(0.125f, 0.1875f, 0.125f, 0.875f, 0.25f, 0.25f); box(0.125f, 0.1875f, 0.75f, 0.875f, 0.25f, 0.875f); box(0.25f, 0.1875f, 0.0f, 0.75f, 1.0f, 0.125f); box(0.25f, 0.1875f, 0.875f, 0.75f, 1.0f, 1.0f); box(0.0f, 0.25f, 0.25f, 0.125f, 1.0f, 0.75f); box(0.875f, 0.25f, 0.25f, 1.0f, 1.0f, 0.75f); break;
    case 447:
        box(0.3125f, 0.5f, 0.75f, 0.6875f, 0.6875f, 1.0f); box(0.1875f, 0.5625f, 0.5625f, 0.3125f, 0.6875f, 1.0f); box(0.3125f, 0.5625f, 0.5625f, 0.8125f, 0.6875f, 0.75f); box(0.6875f, 0.5625f, 0.75f, 0.8125f, 0.6875f, 1.0f); break;
    case 507: case 509: case 511: case 513: case 515: case 517:
        switch (meta) {
            case 0: default: box(0.0f, 0.25f, 0.25f, 0.5f, 0.75f, 0.75f); break;
            case 1: box(0.5f, 0.25f, 0.25f, 1.0f, 0.75f, 0.75f); break;
            case 2: box(0.25f, 0.25f, 0.0f, 0.75f, 0.75f, 0.5f); break;
            case 3: box(0.25f, 0.25f, 0.5f, 0.75f, 0.75f, 1.0f); break;
        } break;
    case 519:
        switch (meta) {
            case 0: default: box(0.0f, 0.25f, 0.1875f, 0.5f, 0.75f, 0.8125f); break;
            case 1: box(0.5f, 0.25f, 0.1875f, 1.0f, 0.75f, 0.8125f); break;
            case 2: box(0.1875f, 0.25f, 0.0f, 0.8125f, 0.75f, 0.5f); break;
            case 3: box(0.1875f, 0.25f, 0.5f, 0.8125f, 0.75f, 1.0f); break;
        } break;
    case 520: case 521: case 522:
        switch (meta) {
            case 0: case 1: default: box(0.125f, 0.0f, 0.125f, 0.875f, 0.25f, 0.875f); box(0.1875f, 0.25f, 0.25f, 0.8125f, 0.3125f, 0.75f); box(0.25f, 0.3125f, 0.375f, 0.75f, 1.0f, 0.625f); box(0.0f, 0.625f, 0.1875f, 0.25f, 1.0f, 0.8125f); box(0.25f, 0.625f, 0.1875f, 1.0f, 1.0f, 0.375f); box(0.25f, 0.625f, 0.625f, 1.0f, 1.0f, 0.8125f); box(0.75f, 0.625f, 0.375f, 1.0f, 1.0f, 0.625f); break;
            case 2: case 3: box(0.125f, 0.0f, 0.125f, 0.875f, 0.25f, 0.875f); box(0.25f, 0.25f, 0.1875f, 0.75f, 0.3125f, 0.8125f); box(0.375f, 0.3125f, 0.25f, 0.625f, 1.0f, 0.75f); box(0.1875f, 0.625f, 0.0f, 0.375f, 1.0f, 1.0f); box(0.375f, 0.625f, 0.0f, 0.8125f, 1.0f, 0.25f); box(0.375f, 0.625f, 0.75f, 0.8125f, 1.0f, 1.0f); box(0.625f, 0.625f, 0.25f, 0.8125f, 1.0f, 0.75f); break;
        } break;
    case 530:
        switch (meta) {
            case 0: default: box(0.25f, 0.25f, 0.25f, 0.75f, 0.6875f, 0.75f); box(0.75f, 0.25f, 0.375f, 1.0f, 0.5f, 0.625f); box(0.0f, 0.625f, 0.0f, 0.25f, 0.6875f, 1.0f); box(0.25f, 0.625f, 0.0f, 1.0f, 0.6875f, 0.25f); box(0.25f, 0.625f, 0.75f, 1.0f, 0.6875f, 1.0f); box(0.75f, 0.625f, 0.25f, 1.0f, 0.6875f, 0.75f); box(0.0f, 0.6875f, 0.0f, 0.125f, 1.0f, 1.0f); box(0.125f, 0.6875f, 0.0f, 1.0f, 1.0f, 0.125f); box(0.125f, 0.6875f, 0.875f, 1.0f, 1.0f, 1.0f); box(0.875f, 0.6875f, 0.125f, 1.0f, 1.0f, 0.875f); break;
            case 1: box(0.0f, 0.25f, 0.375f, 0.75f, 0.5f, 0.625f); box(0.25f, 0.25f, 0.25f, 0.75f, 0.6875f, 0.375f); box(0.25f, 0.25f, 0.625f, 0.75f, 0.6875f, 0.75f); box(0.25f, 0.5f, 0.375f, 0.75f, 0.6875f, 0.625f); box(0.0f, 0.625f, 0.0f, 0.25f, 0.6875f, 1.0f); box(0.25f, 0.625f, 0.0f, 1.0f, 0.6875f, 0.25f); box(0.25f, 0.625f, 0.75f, 1.0f, 0.6875f, 1.0f); box(0.75f, 0.625f, 0.25f, 1.0f, 0.6875f, 0.75f); box(0.0f, 0.6875f, 0.0f, 0.125f, 1.0f, 1.0f); box(0.125f, 0.6875f, 0.0f, 1.0f, 1.0f, 0.125f); box(0.125f, 0.6875f, 0.875f, 1.0f, 1.0f, 1.0f); box(0.875f, 0.6875f, 0.125f, 1.0f, 1.0f, 0.875f); break;
            case 2: box(0.25f, 0.25f, 0.25f, 0.75f, 0.6875f, 0.75f); box(0.375f, 0.25f, 0.75f, 0.625f, 0.5f, 1.0f); box(0.0f, 0.625f, 0.0f, 0.25f, 0.6875f, 1.0f); box(0.25f, 0.625f, 0.0f, 1.0f, 0.6875f, 0.25f); box(0.25f, 0.625f, 0.75f, 1.0f, 0.6875f, 1.0f); box(0.75f, 0.625f, 0.25f, 1.0f, 0.6875f, 0.75f); box(0.0f, 0.6875f, 0.0f, 0.125f, 1.0f, 1.0f); box(0.125f, 0.6875f, 0.0f, 1.0f, 1.0f, 0.125f); box(0.125f, 0.6875f, 0.875f, 1.0f, 1.0f, 1.0f); box(0.875f, 0.6875f, 0.125f, 1.0f, 1.0f, 0.875f); break;
            case 3: box(0.25f, 0.25f, 0.25f, 0.75f, 0.6875f, 0.75f); box(0.375f, 0.25f, 0.0f, 0.625f, 0.5f, 0.25f); box(0.0f, 0.625f, 0.0f, 0.25f, 0.6875f, 1.0f); box(0.25f, 0.625f, 0.0f, 1.0f, 0.6875f, 0.25f); box(0.25f, 0.625f, 0.75f, 1.0f, 0.6875f, 1.0f); box(0.75f, 0.625f, 0.25f, 1.0f, 0.6875f, 0.75f); box(0.0f, 0.6875f, 0.0f, 0.125f, 1.0f, 1.0f); box(0.125f, 0.6875f, 0.0f, 1.0f, 1.0f, 0.125f); box(0.125f, 0.6875f, 0.875f, 1.0f, 1.0f, 1.0f); box(0.875f, 0.6875f, 0.125f, 1.0f, 1.0f, 0.875f); break;
            case 4: box(0.375f, 0.0f, 0.375f, 0.625f, 0.6875f, 0.625f); box(0.25f, 0.25f, 0.25f, 0.375f, 0.6875f, 0.75f); box(0.375f, 0.25f, 0.25f, 0.75f, 0.6875f, 0.375f); box(0.375f, 0.25f, 0.625f, 0.75f, 0.6875f, 0.75f); box(0.625f, 0.25f, 0.375f, 0.75f, 0.6875f, 0.625f); box(0.0f, 0.625f, 0.0f, 0.25f, 0.6875f, 1.0f); box(0.25f, 0.625f, 0.0f, 1.0f, 0.6875f, 0.25f); box(0.25f, 0.625f, 0.75f, 1.0f, 0.6875f, 1.0f); box(0.75f, 0.625f, 0.25f, 1.0f, 0.6875f, 0.75f); box(0.0f, 0.6875f, 0.0f, 0.125f, 1.0f, 1.0f); box(0.125f, 0.6875f, 0.0f, 1.0f, 1.0f, 0.125f); box(0.125f, 0.6875f, 0.875f, 1.0f, 1.0f, 1.0f); box(0.875f, 0.6875f, 0.125f, 1.0f, 1.0f, 0.875f); break;
        } break;
    case 878:
        switch (meta) {
            case 0: default: box(0.375f, 0.0f, 0.375f, 0.625f, 0.375f, 0.625f); break;
            case 1: box(0.1875f, 0.0f, 0.1875f, 0.8125f, 0.375f, 0.8125f); break;
            case 2: box(0.125f, 0.0f, 0.125f, 0.875f, 0.375f, 0.875f); break;
            case 3: box(0.125f, 0.0f, 0.125f, 0.875f, 0.4375f, 0.875f); break;
        } break;
    case 927:
        box(0.0f, 0.0f, 0.0f, 0.125f, 1.0f, 0.125f); box(0.0f, 0.0f, 0.875f, 0.125f, 1.0f, 1.0f); box(0.875f, 0.0f, 0.0f, 1.0f, 1.0f, 0.125f); box(0.875f, 0.0f, 0.875f, 1.0f, 1.0f, 1.0f); box(0.0f, 0.875f, 0.125f, 1.0f, 1.0f, 0.875f); box(0.125f, 0.875f, 0.0f, 0.875f, 1.0f, 0.125f); box(0.125f, 0.875f, 0.875f, 0.875f, 1.0f, 1.0f); break;
    case 934:
        switch (meta) {
            case 0: default: box(0.25f, 0.125f, 0.25f, 1.0f, 0.875f, 0.75f); box(0.4375f, 0.3125f, 0.125f, 0.8125f, 0.6875f, 0.25f); box(0.4375f, 0.3125f, 0.75f, 0.8125f, 0.6875f, 0.875f); box(0.0f, 0.375f, 0.125f, 0.4375f, 0.625f, 0.25f); box(0.0f, 0.375f, 0.75f, 0.4375f, 0.625f, 0.875f); break;
            case 1: box(0.0f, 0.125f, 0.25f, 0.75f, 0.875f, 0.75f); box(0.1875f, 0.3125f, 0.125f, 0.5625f, 0.6875f, 0.25f); box(0.1875f, 0.3125f, 0.75f, 0.5625f, 0.6875f, 0.875f); box(0.5625f, 0.375f, 0.125f, 1.0f, 0.625f, 0.25f); box(0.5625f, 0.375f, 0.75f, 1.0f, 0.625f, 0.875f); break;
            case 2: box(0.25f, 0.125f, 0.25f, 0.75f, 0.875f, 1.0f); box(0.125f, 0.3125f, 0.4375f, 0.25f, 0.6875f, 0.8125f); box(0.75f, 0.3125f, 0.4375f, 0.875f, 0.6875f, 0.8125f); box(0.125f, 0.375f, 0.0f, 0.25f, 0.625f, 0.4375f); box(0.75f, 0.375f, 0.0f, 0.875f, 0.625f, 0.4375f); break;
            case 3: box(0.25f, 0.125f, 0.0f, 0.75f, 0.875f, 0.75f); box(0.125f, 0.3125f, 0.1875f, 0.25f, 0.6875f, 0.5625f); box(0.75f, 0.3125f, 0.1875f, 0.875f, 0.6875f, 0.5625f); box(0.125f, 0.375f, 0.5625f, 0.25f, 0.625f, 1.0f); box(0.75f, 0.375f, 0.5625f, 0.875f, 0.625f, 1.0f); break;
        } break;
    case 935:
        box(0.0f, 0.0f, 0.0f, 1.0f, 0.125f, 1.0f); box(0.25f, 0.125f, 0.25f, 0.75f, 0.875f, 0.75f); break;
    case 938:
        switch (meta) {
            case 0: case 1: default: box(0.25f, 0.0f, 0.0f, 0.75f, 1.0f, 1.0f); break;
            case 2: case 3: box(0.0f, 0.0f, 0.25f, 1.0f, 1.0f, 0.75f); break;
        } break;
    case 939: case 940: case 941: case 942: case 943: case 944: case 945: case 946: case 947: case 948:
        switch (meta) {
            case 0: default: box(0.3125f, 0.0f, 0.3125f, 0.6875f, 0.4375f, 0.6875f); box(0.375f, 0.4375f, 0.375f, 0.625f, 0.5625f, 0.625f); break;
            case 1: box(0.3125f, 0.0625f, 0.3125f, 0.6875f, 0.5f, 0.6875f); box(0.375f, 0.5f, 0.375f, 0.625f, 0.625f, 0.625f); break;
        } break;
    case 999:
        box(0.0f, 0.0f, 0.0f, 1.0f, 0.125f, 1.0f); box(0.0f, 0.125f, 0.0f, 0.125f, 1.0f, 1.0f); box(0.125f, 0.125f, 0.0f, 1.0f, 1.0f, 0.125f); box(0.125f, 0.125f, 0.875f, 1.0f, 1.0f, 1.0f); box(0.875f, 0.125f, 0.125f, 1.0f, 1.0f, 0.875f); break;
    case 1034: case 1035: case 1036: case 1037: case 1038: case 1039: case 1040: case 1041: case 1042: case 1043: case 1044: case 1045: case 1046: case 1047: case 1048: case 1049: case 1050:
        switch (meta) {
            case 0: default: box(0.4375f, 0.0f, 0.4375f, 0.5625f, 0.375f, 0.5625f); break;
            case 1: box(0.3125f, 0.0f, 0.375f, 0.6875f, 0.375f, 0.5625f); break;
            case 2: box(0.3125f, 0.0f, 0.375f, 0.625f, 0.375f, 0.6875f); break;
            case 3: box(0.3125f, 0.0f, 0.3125f, 0.6875f, 0.375f, 0.625f); break;
        } break;
    case 1051: case 1052: case 1053: case 1054: case 1055: case 1056: case 1057: case 1058: case 1059: case 1060: case 1061: case 1062: case 1063: case 1064: case 1065: case 1066: case 1067:
        box(0.0625f, 0.0f, 0.0625f, 0.9375f, 0.5f, 0.9375f); box(0.4375f, 0.5f, 0.4375f, 0.5625f, 0.875f, 0.5625f); break;
    case 1228: case 1229:
        box(0.375f, 0.0f, 0.375f, 0.625f, 1.0f, 0.625f); box(0.0f, 0.5f, 0.0f, 0.375f, 1.0f, 1.0f); box(0.375f, 0.5f, 0.0f, 1.0f, 1.0f, 0.375f); box(0.375f, 0.5f, 0.625f, 1.0f, 1.0f, 1.0f); box(0.625f, 0.5f, 0.375f, 1.0f, 1.0f, 0.625f); break;
    }
    return n;
}
} // namespace mccuda
