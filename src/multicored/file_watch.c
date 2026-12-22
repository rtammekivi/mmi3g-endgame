#include <stdlib.h>
#include "file_watch.h"

extern file_watch_t *watch_last __asm__("d_08060060");
extern file_watch_t *watch_first __asm__("d_08060064");
extern file_watch_t *watch_next __asm__("d_08060068");

int file_watch_init(void)
{
    watch_first = NULL;
    watch_next = NULL;
    watch_last = NULL;
    return 0;
}

file_watch_t *file_watch_add(const char *path, struct startup_item *item)
{
    file_watch_t *w;

    if (path == NULL || item == NULL)
        return NULL;
    w = malloc(sizeof(*w));
    if (w == NULL)
        return NULL;
    w->path = path;
    w->flags = 0;
    w->item = item;
    w->next = NULL;
    if (watch_first == NULL) {
        watch_first = w;
        watch_next = w;
    } else {
        watch_last->next = w;
    }
    watch_last = w;
    return w;
}
