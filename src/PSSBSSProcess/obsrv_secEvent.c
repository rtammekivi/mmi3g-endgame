/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"
#include "obapp.h"

struct obsrv_secEv {
    unsigned char code;
    unsigned char f1[7];
    struct obsrv_sec *sec;
};

int obex_srvRequest(void *o, unsigned char op, int body, int more) __asm__("FUN_081e32a8");
int obex_serverRespond(void *o, unsigned char op) __asm__("FUN_081e4d70");
void obapp_notify(struct obapp_ent2 *e, unsigned char st) __asm__("FUN_08224208");
void obapp_setState(void *o, unsigned char st) __asm__("FUN_082240b0");
void obsrv_secEvent(struct obsrv_secEv *ev) __asm__("FUN_0822563c");

void obsrv_secEvent(struct obsrv_secEv *ev)
{
    struct obsrv_sec *s = ev->sec;

    if (s->f14 == 0) {
        struct obapp_ent2 *e = &obapp_pool2.e[((struct obsrv *)s->ctx)->f0d];

        if (ev->code == 0x28) {
            obex_srvRequest(e, 0, 0, 0);
            return;
        }
        e->f2bc[0] = 0x41;
        obapp_notify(e, 10);
    } else {
        struct obapp_ent1 *e = &obapp_pool1.e[((struct obapp_h *)s->ctx)->slot];

        if (ev->code != 0x28)
            obex_serverRespond(e, 0x41);
        obapp_setState(e, 2);
    }
}
