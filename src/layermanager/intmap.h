#ifndef INTMAP_H
#define INTMAP_H

typedef struct {
    int capacity;
    int last;
    int *keys;
    int *values;
} IntMap;

IntMap *intMapCreate(int capacity) __asm__("FUN_0804e4f8");
void intMapDestroy(IntMap *map) __asm__("FUN_0804e588");
int intMapSet(IntMap *map, int key, int value) __asm__("FUN_0804e5c4");
void intMapRemove(IntMap *map, int key) __asm__("FUN_0804e636");
int intMapContains(IntMap *map, int key) __asm__("FUN_0804e676");
int intMapGet(IntMap *map, int key) __asm__("FUN_0804e6b2");

#endif
