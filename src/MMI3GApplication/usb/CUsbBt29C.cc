/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct Req089c2074 {
    int m_0;
    int m_4;
    char m_8[1];
};

void *newObj089c2074(int size) __asm__("FUN_0807e738");
void init089c2074(void *o, const void *p, int code, int a) __asm__("FUN_089becfc");
void post089c2074(void *self, void *o) __asm__("FUN_0806ebec");
void f089c2074(void *self, const Req089c2074 *p) __asm__("FUN_089c2074");

void f089c2074(void *self, const Req089c2074 *p)
{
    char *o = (char *)newObj089c2074(200);
    if (o)
        init089c2074(o, p->m_8, 0x205, p->m_0);
    *(int *)(o + 40) = p->m_4;
    post089c2074(self, o);
}
