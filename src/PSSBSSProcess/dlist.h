#ifndef DLIST_H
#define DLIST_H

struct dl {
    struct dl *next;
    struct dl *prev;
};

void dl_insertTail(struct dl *h, struct dl *n) __asm__("FUN_081ea116");
void dl_insertHead(struct dl *h, struct dl *n) __asm__("FUN_081ea130");
struct dl *dl_removeHead(struct dl *h) __asm__("FUN_081ea14a");
void dl_unlink(struct dl *n) __asm__("FUN_081ea160");
int dl_contains(struct dl *h, struct dl *n) __asm__("FUN_081ea17e");
void dl_replace(struct dl *n, struct dl *old) __asm__("FUN_081ea19e");

#endif
