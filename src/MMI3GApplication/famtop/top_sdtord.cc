/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 */
#include "CHBString.h"
void release(void *p) __asm__("FUN_0807e3c4");
void baseDtor(char *self) __asm__("FUN_089ec67c");
struct StrRec {
    int m_0[4];
    CHBString *a;
    CHBString *b;
    CHBString *c;
    char **list;
    CHBString *d;
};
extern char vt0922ee4c[] __asm__("d_099e96e8");
void f0922ee4c(char *self) __asm__("FUN_0922ee4c");
void f0922ee4c(char *self)
{
    StrRec *r = (StrRec *)(self + 124);
    CHBString *a = r->a;
    *(char **)self = vt0922ee4c;
    if (a)
        delete a;
    if (r->b)
        delete r->b;
    if (r->c)
        delete r->c;
    if (r->d)
        delete r->d;
    if (r->list) {
        for (int i = 0; r->list[i]; i++)
            release(r->list[i]);
        release(r->list);
    }
    baseDtor(self);
    operator delete(self);
}

extern char vt09234c4c[] __asm__("d_099eca14");
void f09234c4c(char *self) __asm__("FUN_09234c4c");
void f09234c4c(char *self)
{
    StrRec *r = (StrRec *)(self + 124);
    CHBString *a = r->a;
    *(char **)self = vt09234c4c;
    if (a)
        delete a;
    if (r->b)
        delete r->b;
    if (r->c)
        delete r->c;
    if (r->d)
        delete r->d;
    if (r->list) {
        for (int i = 0; r->list[i]; i++)
            release(r->list[i]);
        release(r->list);
    }
    baseDtor(self);
    operator delete(self);
}
