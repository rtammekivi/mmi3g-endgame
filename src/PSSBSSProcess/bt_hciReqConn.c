/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "byteorder.h"

struct bt_hciCmdReq {
    char pad0[0x18];
    void *conn;
    char pad1c[4];
    unsigned short op;
    char pad22[2];
    unsigned char *param;
};

void *bt_connByHandle(unsigned short h) __asm__("FUN_081ee118");
void *bt_connByAddr(unsigned char *addr) __asm__("FUN_081edfe8");

void bt_hciReqConn(struct bt_hciCmdReq *r) __asm__("FUN_081ec810");

void bt_hciReqConn(struct bt_hciCmdReq *r)
{
    r->conn = 0;
    switch (r->op) {
    case 0x40f:
    case 0x41b ... 0x41d:
    case 0x41f ... 0x425:
    case 0x428:
    case 0x809:
    case 0x80c ... 0x80d:
    case 0x810:
    case 0xc27:
    case 0xc2d:
    case 0xc36:
    case 0x1401 ... 0x1403:
    case 0x1405 ... 0x1407:
        if (r->param != 0)
            r->conn = bt_connByHandle(le16_get(r->param) & 0xfff);
        break;
    case 0x408:
    case 0x41a:
    case 0x426 ... 0x427:
    case 0x429 ... 0x42a:
    case 0x80b:
        if (r->param != 0)
            r->conn = bt_connByAddr(r->param);
        break;
    }
}
