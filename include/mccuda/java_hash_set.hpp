#pragma once
// java.util.HashSet<BlockPos>, for the one thing that matters here: the order it is walked in. World generation draws random numbers
// while walking such sets, so the buckets, their growth and even the red-black trees of crowded buckets are java.util.HashMap's.
#include "mccuda/math_utils.hpp"

namespace mccuda {

struct Pos {
    int x, y, z;
    MCCUDA_HD bool operator==(const Pos& o) const { return x == o.x && y == o.y && z == o.z; }
};

template <int MOST>
struct JavaPosSet {
    struct Node { Pos p; uint32_t hash; int16_t next, prev, parent, left, right; bool red, tree; };
    static constexpr int BUCKETS = MOST * 2;        // MOST a power of two: at most 3/4 full, so never more
    Node node[MOST];
    int16_t bucket[BUCKETS];
    int count, buckets;

    MCCUDA_HD void clear() { count = 0; buckets = 0; }
    MCCUDA_HD static uint32_t hash_of(Pos p) {
        uint32_t h = (static_cast<uint32_t>(p.y) + static_cast<uint32_t>(p.z) * 31u) * 31u + static_cast<uint32_t>(p.x);
        return h ^ (h >> 16);
    }
    MCCUDA_HD bool has(Pos p) const {
        if (!buckets) return false;
        for (int i = bucket[hash_of(p) & (buckets - 1)]; i >= 0; i = node[i].next) if (node[i].p == p) return true;
        return false;
    }
    template <typename F> MCCUDA_HD void each(F&& f) const { for (int b = 0; b < buckets; b++) for (int i = bucket[b]; i >= 0; i = node[i].next) f(node[i].p); }

    MCCUDA_HD_FN bool add(Pos p) {
        if (!buckets) { buckets = 16; for (int i = 0; i < 16; i++) bucket[i] = -1; }
        uint32_t h = hash_of(p);
        int at = h & (buckets - 1), first = bucket[at];
        for (int i = first; i >= 0; i = node[i].next) if (node[i].p == p) return false;
        if (count >= MOST) return false;
        int me = count;
        node[me] = {p, h, -1, -1, -1, -1, -1, false, false};
        if (first < 0) bucket[at] = static_cast<int16_t>(me);
        else if (node[first].tree) tree_put(at, me);
        else {
            int last = first, before = 1;
            while (node[last].next >= 0) { last = node[last].next; before++; }
            node[last].next = static_cast<int16_t>(me);
            if (before >= 8) { if (buckets < 64) grow(); else { make_tree_nodes(at); treeify(at); } }
        }
        count++;
        if (count > buckets / 4 * 3) grow();
        return true;
    }

private:
    MCCUDA_HD void make_tree_nodes(int at) {
        int before = -1;
        for (int i = bucket[at]; i >= 0; i = node[i].next) { node[i].tree = true; node[i].prev = static_cast<int16_t>(before); before = i; }
    }
    MCCUDA_HD int root_of(int i) const { while (node[i].parent >= 0) i = node[i].parent; return i; }
    MCCUDA_HD void treeify(int at) {
        int root = -1;
        for (int x = bucket[at], next; x >= 0; x = next) {
            next = node[x].next;
            node[x].left = node[x].right = -1;
            if (root < 0) { node[x].parent = -1; node[x].red = false; root = x; }
            else root = attach(root, x);
        }
        root_to_front(at, root);
    }
    // Hangs x under the leaf it belongs to; the new root
    MCCUDA_HD int attach(int root, int x) {
        for (int p = root;;) {
            bool left = node[p].hash > node[x].hash;
            int under = left ? node[p].left : node[p].right;
            if (under >= 0) { p = under; continue; }
            node[x].parent = static_cast<int16_t>(p);
            (left ? node[p].left : node[p].right) = static_cast<int16_t>(x);
            return balance(root, x);
        }
    }
    MCCUDA_HD void tree_put(int at, int x) {
        int root = root_of(bucket[at]), p = root;
        for (;;) {
            int under = node[p].hash > node[x].hash ? node[p].left : node[p].right;
            if (under < 0) break;
            p = under;
        }
        int after = node[p].next;
        node[x].tree = true;
        node[x].next = static_cast<int16_t>(after); node[p].next = static_cast<int16_t>(x); node[x].prev = static_cast<int16_t>(p);
        if (after >= 0) node[after].prev = static_cast<int16_t>(x);
        root_to_front(at, attach(root, x));
    }
    MCCUDA_HD void root_to_front(int at, int root) {
        int first = bucket[at];
        if (root == first) return;
        bucket[at] = static_cast<int16_t>(root);
        int before = node[root].prev, after = node[root].next;
        if (after >= 0) node[after].prev = static_cast<int16_t>(before);
        if (before >= 0) node[before].next = static_cast<int16_t>(after);
        if (first >= 0) node[first].prev = static_cast<int16_t>(root);
        node[root].next = static_cast<int16_t>(first);
        node[root].prev = -1;
    }
    MCCUDA_HD int rotate(int root, int p, bool left) {
        if (p < 0) return root;
        int r = left ? node[p].right : node[p].left;
        if (r < 0) return root;
        int inner = left ? node[r].left : node[r].right;
        (left ? node[p].right : node[p].left) = static_cast<int16_t>(inner);
        if (inner >= 0) node[inner].parent = static_cast<int16_t>(p);
        int pp = node[p].parent;
        node[r].parent = static_cast<int16_t>(pp);
        if (pp < 0) { root = r; node[r].red = false; }
        else if (node[pp].left == p) node[pp].left = static_cast<int16_t>(r);
        else node[pp].right = static_cast<int16_t>(r);
        (left ? node[r].left : node[r].right) = static_cast<int16_t>(p);
        node[p].parent = static_cast<int16_t>(r);
        return root;
    }
    MCCUDA_HD int balance(int root, int x) {
        node[x].red = true;
        for (;;) {
            int xp = node[x].parent;
            if (xp < 0) { node[x].red = false; return x; }
            int xpp = node[xp].parent;
            if (!node[xp].red || xpp < 0) return root;
            bool left = node[xpp].left == xp;
            int uncle = left ? node[xpp].right : node[xpp].left;
            if (uncle >= 0 && node[uncle].red) { node[uncle].red = false; node[xp].red = false; node[xpp].red = true; x = xpp; continue; }
            if (x == (left ? node[xp].right : node[xp].left)) {
                x = xp;
                root = rotate(root, x, left);
                xp = node[x].parent;
                xpp = xp < 0 ? -1 : node[xp].parent;
            }
            if (xp >= 0) {
                node[xp].red = false;
                if (xpp >= 0) { node[xpp].red = true; root = rotate(root, xpp, !left); }
            }
        }
    }
    MCCUDA_HD void grow() {
        int old = buckets;
        if (old * 2 > BUCKETS) return;
        buckets = old * 2;
        for (int j = 0; j < old; j++) {
            int e = bucket[j];
            bucket[j] = bucket[j + old] = -1;
            if (e < 0) continue;
            bool tree = node[e].tree;
            int last[2] = {-1, -1}, n[2] = {0, 0};
            for (int next; e >= 0; e = next) {
                next = node[e].next;
                int k = (node[e].hash & old) != 0;
                node[e].next = -1;
                node[e].prev = static_cast<int16_t>(last[k]);
                if (last[k] < 0) bucket[j + k * old] = static_cast<int16_t>(e); else node[last[k]].next = static_cast<int16_t>(e);
                last[k] = e;
                n[k]++;
            }
            if (!tree) continue;
            for (int k = 0; k < 2; k++) {
                if (!n[k]) continue;
                if (n[k] <= 6) { for (int i = bucket[j + k * old]; i >= 0; i = node[i].next) node[i].tree = false; }
                else if (n[1 - k]) treeify(j + k * old);
            }
        }
    }
};

} // namespace mccuda
