#ifndef FILE_WATCH_H
#define FILE_WATCH_H

struct startup_item;

typedef struct file_watch {
    const char *path;
    unsigned int flags;
    struct startup_item *item;
    struct file_watch *next;
} file_watch_t;

int file_watch_init(void) __asm__("FUN_080459e0");
file_watch_t *file_watch_add(const char *path, struct startup_item *item) __asm__("FUN_08045a00");
file_watch_t *file_watch_test(void) __asm__("FUN_08045a80");

#endif
