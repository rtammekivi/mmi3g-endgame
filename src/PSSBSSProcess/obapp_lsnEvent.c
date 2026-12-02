/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"

struct obapp_lsnc {
    struct obsrv_conn conn;
    struct obsrv *srv;
};

extern struct {
    char pad0[0x38];
    unsigned char *peer;
    char pad3c[4];
    struct obapp_lsnc c;
} obapp_lsn __asm__("d_083d65ec");
extern struct obapp_lsnc obapp_lsnConn __asm__("d_083d662c");

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int obex_srvConnect(struct obsrv *p, struct obsrv_conn *c) __asm__("FUN_08223a84");

void obapp_lsnEvent(unsigned char *ev) __asm__("FUN_0822417c");

void obapp_lsnEvent(unsigned char *ev)
{
    struct obapp_lsnc *c = &obapp_lsnConn;
    struct obsrv *srv = c->srv;
    int r;

    if (ev[0] != 0x1b)
        return;
    if (ev[1] == 0xf2) {
        srv->hs.f24 = 0;
        return;
    }
    if (ev[1] != 0) {
        srv->hs.f24 = 0;
        return;
    }
    bt_memcpy(&obapp_lsn.c.conn.type, obapp_lsn.peer + 0x10, 4);
    bt_memcpy(obapp_lsn.c.conn.addr, obapp_lsn.peer + 10, 6);
    r = obex_srvConnect(c->srv, &c->conn);
    if (r != 2 && r != 0)
        c->srv->hs.f24 = 0;
}
