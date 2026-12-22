#include <stdlib.h>
#include <string.h>

typedef struct list {
    unsigned count;
    unsigned size;
    unsigned max;
    char *data;
    void *mutex;
} list_t;

extern void *mutexCreate(void) __asm__("FUN_08047880");
extern void mutexLock(void *m) __asm__("FUN_08047b00");

void listClear(list_t *list) __asm__("FUN_08042000");
void listClear(list_t *list)
{
    if (list != NULL)
        list->count = 0;
}

list_t *listCreate(unsigned max, unsigned size) __asm__("FUN_08042020");
list_t *listCreate(unsigned max, unsigned size)
{
    list_t *list = calloc(1, sizeof(*list));

    if (list != NULL) {
        list->data = calloc(size, max);
        if (list->data == NULL) {
            free(list);
            return NULL;
        }
        list->max = size;
        list->size = max;
        list->mutex = mutexCreate();
        listClear(list);
    }
    return list;
}

void listDestroy(list_t *list) __asm__("FUN_080420c0");
void listDestroy(list_t *list)
{
    if (list != NULL) {
        if (list->data != NULL)
            free(list->data);
        list->data = NULL;
        free(list);
    }
}

unsigned listCount(list_t *list) __asm__("FUN_080421e0");
unsigned listCount(list_t *list)
{
    if (list == NULL)
        return 0;
    return list->count;
}
