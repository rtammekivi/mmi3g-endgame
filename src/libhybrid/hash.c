#include <string.h>
#include "hwg.h"

int hwgHashInit(HWGHash *h, unsigned (*hash)(int), int (*equals)(int, int), HWGHashAlloc *a)
{
    h->alloc = *a;
    h->hash = hash;
    h->equals = equals;
    h->capacity = 0;
    h->count = 0;
    h->used = 0;
    h->block = 0;
    h->keys = 0;
    h->values = 0;
    h->hashes = 0;
    h->error = ((h == 0) | (hash == 0)) || ((equals == 0) | (a == 0));
    return h->error;
}

void hwgHashDone(HWGHash *h)
{
    if (h->block != 0) {
        h->alloc.free(h->alloc.ctx, h->block);
        h->block = 0;
    }
}

int hwgHashFind(HWGHash *h, int key, unsigned hash, int insert)
{
    unsigned mask;
    unsigned start;
    unsigned step;
    unsigned pos;
    unsigned lo;
    int i;

    if (h->capacity == 0)
        return -1;
    mask = h->capacity - 1;
    mask &= ~7;
    lo = hash >> 1;
    start = mask & lo;
    step = hash >> 18;
    step = (step & ~31) | 24;
    pos = start;
    do {
        if (insert) {
            for (i = 0; i < 8; i++) {
                int idx = pos | ((lo + i) & 7);

                if (!(h->hashes[idx] & 1))
                    return idx;
            }
        } else {
            for (i = 0; i < 8; i++) {
                int idx = pos | ((lo + i) & 7);
                unsigned v = h->hashes[idx];

                if (v == hash && h->equals(h->keys[idx], key))
                    return idx;
                if (v == 0)
                    return -1;
            }
        }
        pos += step;
        pos &= mask;
        step += 32;
    } while (pos != start);
    return -1;
}

void hwgHashResize(HWGHash *h, int capacity)
{
    int n;
    void *block;
    int *keys;
    void **values;
    unsigned *hashes;
    void *b = h->alloc.alloc(h->alloc.ctx, capacity * 12 + 31, "HWGHash: hash table");
    int i;

    if (b == 0) {
        h->error = 2;
        return;
    }
    n = h->capacity;
    block = h->block;
    keys = h->keys;
    values = h->values;
    hashes = h->hashes;
    h->capacity = capacity;
    h->used = h->count;
    h->block = b;
    h->keys = (int *)(((int)b + 31) & ~31);
    h->values = (void **)(h->keys + capacity);
    h->hashes = (unsigned *)(h->values + capacity);
    memset(h->hashes, 0, capacity * 4);
    for (i = 0; i < n; i++) {
        if (hashes[i] & 1) {
            int idx = hwgHashFind(h, keys[i], hashes[i], 1);

            h->keys[idx] = keys[i];
            h->values[idx] = values[i];
            h->hashes[idx] = hashes[i];
        }
    }
    h->alloc.free(h->alloc.ctx, block);
}

void *hwgHashGet(HWGHash *h, int key)
{
    int idx = hwgHashFind(h, key, h->hash(key) | 1, 0);

    if (idx == -1)
        return 0;
    return h->values[idx];
}

static __inline__ int hwgMax(int a, int b)
{
    if (b > a)
        a = b;
    return a;
}

int hwgHashPut(HWGHash *h, int key, void *value)
{
    unsigned v;
    int idx;

    if (h->used << 8 >= h->capacity * 0xc0) {
        if (h->count << 8 >= h->capacity * 0x90)
            hwgHashResize(h, hwgMax(h->capacity * 2, 8));
        else
            hwgHashResize(h, h->capacity);
        if (h->error)
            return h->error;
    }
    v = h->hash(key) | 1;
    idx = hwgHashFind(h, key, v, 1);
    h->count++;
    if (h->hashes[idx] == 0)
        h->used++;
    h->keys[idx] = key;
    h->values[idx] = value;
    h->hashes[idx] = v;
    return 0;
}

int hwgHashRemove(HWGHash *h, int key, int *k, void **v)
{
    int idx;

    if (h->count << 8 <= h->capacity * 48) {
        if (h->capacity > 8) {
            hwgHashResize(h, h->capacity >> 1);
            if (h->error)
                return h->error;
        }
    }
    idx = hwgHashFind(h, key, h->hash(key) | 1, 0);
    if (idx == -1)
        return 4;
    if (k != 0)
        *k = h->keys[idx];
    if (v != 0)
        *v = h->values[idx];
    h->count--;
    h->hashes[idx] = 2;
    return 0;
}

int hwgHashNext(HWGHash *h, int i)
{
    for (i++; i < h->capacity; i++)
        if (h->hashes[i] & 1)
            return i;
    return -1;
}

unsigned hwgHashInt(int key)
{
    unsigned a = 0x9e3779b9;
    unsigned b = 0x9e3779b9;
    unsigned c = key;

    a -= b; a -= c; a ^= c >> 13;
    b -= c; b -= a; b ^= a << 8;
    c -= a; c -= b; c ^= b >> 13;
    a -= b; a -= c; a ^= c >> 12;
    b -= c; b -= a; b ^= a << 16;
    c -= a; c -= b; c ^= b >> 5;
    a -= b; a -= c; a ^= c >> 3;
    b -= c; b -= a; b ^= a << 10;
    c -= a; c -= b; c ^= b >> 15;
    return c;
}

int hwgHashIntEquals(int a, int b)
{
    return a == b;
}
