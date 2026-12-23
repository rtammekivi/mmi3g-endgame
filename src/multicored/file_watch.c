#include <stdlib.h>
#include <unistd.h>
#include "file_watch.h"
#include "mc_log.h"
#include "starter.h"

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

file_watch_t *file_watch_test(void)
{
    file_watch_t *w = watch_next;
    int skipped = 0;

    if (w == NULL)
        return NULL;
    do {
        mc_print(0, "    testing %s\n", w->path);
        if (w->item == NULL) {
            mc_print(0, "NULL pointer in fif_test\n");
            return NULL;
        }
        if ((w->flags & 1) != 1 && (((starter_t *)w->item)->flags & 0x2008) == 0x2008) {
            if (access(w->path, F_OK) == 0) {
                mc_print(0, "    file %s exist!\n", w->path);
                if (skipped == 0)
                    watch_next = w->next;
                w->flags |= 1;
                if (w->next == NULL || w->next->item != w->item) {
                    ((starter_t *)w->item)->flags ^= 0x2000;
                    break;
                }
                w = w->next;
                continue;
            } else {
                skipped++;
            }
        }
        w = w->next;
    } while (w != NULL);
    return w;
}
