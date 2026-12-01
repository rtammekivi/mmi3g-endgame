/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#define obex_srvClose obex_srvClose_char
#include "obsrv.h"
#undef obex_srvClose
#include "obapp.h"

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
int obex_disconnect(void *a, struct obapp_ent2 *e, int f) __asm__("FUN_081e5c78");
int obex_srvClose(struct obsrv *p) __asm__("FUN_08223c38");

int obex_srvClose(struct obsrv *p)
{
    int ret = 18;
    unsigned int n = 0;
    struct obapp_ent2 *e;
    unsigned int i;

    obex_lock();
    if (p != 0) {
        e = &obapp_pool2.e[p->f0d];
        if (p->type > 6 || p->f0d != 0 || e->h[p->type] != p)
            ret = 18;
        else {
            ret = 4;
            if (p->hs.f24 == 2) {
                for (i = 0; i < 7; i++)
                    if (e->h[i] != 0)
                        n += e->h[i]->hs.f24 == 2;
                {
                    register char *base __asm__("r4") = e->f0;
                    if (n > 1) {
                        __asm__ volatile ("" : : "r"(p)); __asm__ volatile ("" : : "r"(p));
                        p->hs.f24 = 0;
                        ret = 0;
                    } else {
                        int (*fn)(void *, struct obapp_ent2 *, int) = obex_disconnect;
                        register int off __asm__("r1");
                        __asm__ volatile ("" : "+r"(fn));
                        off = 0x158;
                        __asm__ ("" : "+r"(e) : "r"(off));
                        {
                            register struct obapp_ent2 *e5 __asm__("r5") = e;
                            __asm__ volatile ("" : "+r"(e5));
                            {
                                register int flag __asm__("r6") = 1;
                                __asm__ ("" : "+r"(off) : "r"(flag));
                                ret = fn(base + off, e5, flag);
                            }
                        }
                        if (ret == 0) {
                            e->st.mode = 0;
                            p->hs.f24 = 0;
                            e->f520 &= 0xf6;
                            
                        } else if (ret == 2) {
                            e->st.owner = p;
                            
                        }
                    }
                }
            }
        }
    }
    obex_unlock();
    return ret;
}
