/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct Ref;
struct Mgr {
    int *m_vtable;
};

struct Owner {
    char m_0[16];
    Mgr *m_16;
    int m_20;
};

typedef void (*SendFn)(Mgr *, const int *, const char *);

Ref *refOf0850a0dc(int v) __asm__("FUN_0850a0dc");
int flagOf0809d03c(Ref *r) __asm__("FUN_0809d03c");
extern const char flagDefault[] __asm__("d_099366fc");
void send08409540(Owner *self, const int *p) __asm__("FUN_08409540");

void send08409540(Owner *self, const int *p)
{
    if (*p == 0) {
        char v = flagOf0809d03c((Ref *)((char *)refOf0850a0dc(self->m_20) + 456));
        Mgr *m = self->m_16;
        ((SendFn)m->m_vtable[0x124 / 4])(m, p, &v);
    } else {
        Mgr *m = self->m_16;
        ((SendFn)m->m_vtable[0x124 / 4])(m, p, flagDefault);
    }
}

