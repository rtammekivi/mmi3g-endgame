/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file083a88f0[] __asm__("s_094eb644");

void lock0807c6b4(void *m) __asm__("FUN_0807c6b4");
void unlock0807c6cc(void *m) __asm__("FUN_0807c6cc");

class Browser7Lk {
public:
    Browser7Lk(void *p) : m_p(p) { lock0807c6b4(p); }
    ~Browser7Lk() { unlock0807c6cc(m_p); }

private:
    void *m_p;
};

struct Browser7Item {
    int m_0;
    int m_4;
    int m_8;
};

struct Browser7Ref {
    Browser7Item *m_0;
};

void *get083a8814(char *self) __asm__("FUN_083a8814");
void put083a88f0(void *a, Browser7Ref *r) __asm__("FUN_08f77370");
void f083a88f0(char *self, Browser7Ref *r) __asm__("FUN_083a88f0");

void f083a88f0(char *self, Browser7Ref *r)
{
    if (r == 0)
        hbAssertFailed(31, file083a88f0);
    else {
        Browser7Lk lock(self + 4);
        put083a88f0(get083a8814(self), r);
        if (r->m_0 && r->m_0->m_8 == 15)
            --*(int *)(self + 12);
    }
}
