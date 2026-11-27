/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"

extern const char obsrv_target0[] __asm__("d_083903ec");
extern const char obsrv_target1[] __asm__("d_083903d4");
extern const char obsrv_target2[] __asm__("d_083903c0");
extern const char obsrv_target3[] __asm__("d_083903ac");

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int obex_srvConnect(struct obsrv *p, struct obsrv_conn *c) __asm__("FUN_08223a84");
int obsrv_connect(struct obsrv *p, const void *addr) __asm__("FUN_0820ecec");

int obsrv_connect(struct obsrv *p, const void *addr)
{
    int ret = 0;

    if (p == 0)
        return 3;
    if (addr == 0)
        return 3;
    if (p->state != 1)
        ret = 5;
    else {
        p->conn.op = 4;
        memcpy(p->conn.addr, addr, 6);
        p->conn.type = 1;
        p->conn.f1 = 0;
        p->conn.f10 = 1;
        p->conn.f2 = 0;
        p->conn.f1a = 6;
        switch (p->kind) {
        case 0:
            p->conn.target = obsrv_target0;
            p->conn.tlen = 18;
            break;
        case 1:
            p->conn.target = obsrv_target1;
            p->conn.tlen = 24;
            break;
        case 2:
            p->conn.target = obsrv_target2;
            p->conn.tlen = 18;
            break;
        case 3:
            p->conn.target = obsrv_target3;
            p->conn.tlen = 18;
            break;
        }
        if (obex_srvConnect(p, &p->conn) != 2)
            ret = 5;
        else {
            p->state = 2;
            p->st = 2;
        }
    }
    return ret;
}
