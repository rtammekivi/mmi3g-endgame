#ifndef LIST_H
#define LIST_H

typedef struct list {
    unsigned count;
    unsigned size;
    unsigned max;
    char *data;
    void *mutex;
} list_t;

void listClear(list_t *list) __asm__("FUN_08042000");
list_t *listCreate(unsigned size, unsigned max) __asm__("FUN_08042020");
void listDestroy(list_t *list) __asm__("FUN_080420c0");
void listLock(list_t *list) __asm__("FUN_08042140");
void listUnlock(list_t *list) __asm__("FUN_08042180");
int listIsEmpty(list_t *list) __asm__("FUN_080421c0");
unsigned listCount(list_t *list) __asm__("FUN_080421e0");
void *listAdd(list_t *list) __asm__("FUN_08042200");
void listRemove(list_t *list, unsigned index) __asm__("FUN_08042240");
void *listGet(list_t *list, unsigned index) __asm__("FUN_080422a0");

#endif
