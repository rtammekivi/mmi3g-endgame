#ifndef BT_BUF_H
#define BT_BUF_H

struct bt_buf {
    char *begin;
    char *end;
    char *rd;
    char *wr;
    short n;
};

void bt_bufReset(struct bt_buf *b) __asm__("FUN_08212a80");

#endif
