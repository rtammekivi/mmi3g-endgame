/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9M08393ad0C1EPcii=0x08397474 _ZN9M0839369cC1EPcii=0x08397474 */

struct M08393ad0 {
    char m[308];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08393ad0(char *b, int kind, int a);
};
M08393ad0 *f08393ad0(int unused, char *ctx) __asm__("FUN_08393ad0");
M08393ad0 *f08393ad0(int unused, char *ctx)
{
    return new M08393ad0(ctx + 8, 514, *(int *)ctx);
}

struct M0839369c {
    char m[308];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0839369c(char *b, int kind, int a);
};
void post0839369c(void *self, void *msg) __asm__("FUN_0806ebec");
void f0839369c(void *self, char *ctx) __asm__("FUN_0839369c");
void f0839369c(void *self, char *ctx)
{
    M0839369c *m = new M0839369c(ctx + 8, 517, *(int *)ctx);
    *(int *)(m->m + 40) = *(int *)(ctx + 4);
    post0839369c(self, m);
}

void f083a54fc(int *self, const int *a, int b) __asm__("FUN_083a54fc");
void f083a54fc(int *self, const int *a, int b)
{
    self[0] = *a;
    self[1] = b;
}

class CHBMutex {
public:
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");
    int m_[4];
};

struct Guard {
    CHBMutex *m_m;
    Guard(CHBMutex *m) : m_m(m) { m_m->lock(); }
    ~Guard() { m_m->unlock(); }
};

void f083a7b00(char *self, int *a, int *b) __asm__("FUN_083a7b00");
void f083a7b00(char *self, int *a, int *b)
{
    Guard g((CHBMutex *)(self + 72));
    *a = *(int *)(self + 80);
    *b = *(int *)(self + 84);
    *(int *)(self + 80) = -1;
    *(int *)(self + 84) = 0;
}
