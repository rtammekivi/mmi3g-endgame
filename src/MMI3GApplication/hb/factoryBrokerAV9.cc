/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9T084232b4C1Eii=0x08423fec _ZN9T084232b4nwEj=0x0807e738 _ZN9T08423314C1Eii=0x08423c0c _ZN9T08423314nwEj=0x0807e738 _ZN9T08423374C1Eii=0x08423ae4 _ZN9T08423374nwEj=0x0807e738 _ZN9T084233d4C1Eii=0x08423648 _ZN9T084233d4nwEj=0x0807e738 */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_0950e948");

struct Broker {
    char m_0[20];
    int m_20;
};

struct Holder {
    char m_0[8];
    Broker *m_8;
};

struct T084232b4 {
    T084232b4(int, int);
    void *operator new(unsigned size) throw();
    char m_[20];
};

T084232b4 *create084232b4(Holder *self, int a) __asm__("FUN_084232b4");

T084232b4 *create084232b4(Holder *self, int a)
{
    T084232b4 *obj = 0;
    Broker *b = self->m_8;
    if (b == 0)
        hbAssertFailed(169, sourceFile);
    else
        {
            int v = b->m_20;
            obj = new T084232b4(v, a);
        }
    return obj;
}

struct T08423314 {
    T08423314(int, int);
    void *operator new(unsigned size) throw();
    char m_[112];
};

T08423314 *create08423314(Holder *self, int a) __asm__("FUN_08423314");

T08423314 *create08423314(Holder *self, int a)
{
    T08423314 *obj = 0;
    Broker *b = self->m_8;
    if (b == 0)
        hbAssertFailed(180, sourceFile);
    else
        {
            int v = b->m_20;
            obj = new T08423314(v, a);
        }
    return obj;
}

struct T08423374 {
    T08423374(int, int);
    void *operator new(unsigned size) throw();
    char m_[420];
};

T08423374 *create08423374(Holder *self, int a) __asm__("FUN_08423374");

T08423374 *create08423374(Holder *self, int a)
{
    T08423374 *obj = 0;
    Broker *b = self->m_8;
    if (b == 0)
        hbAssertFailed(191, sourceFile);
    else
        {
            int v = b->m_20;
            obj = new T08423374(v, a);
        }
    return obj;
}

struct T084233d4 {
    T084233d4(int, int);
    void *operator new(unsigned size) throw();
    char m_[16];
};

T084233d4 *create084233d4(Holder *self, int a) __asm__("FUN_084233d4");

T084233d4 *create084233d4(Holder *self, int a)
{
    T084233d4 *obj = 0;
    Broker *b = self->m_8;
    if (b == 0)
        hbAssertFailed(202, sourceFile);
    else
        {
            int v = b->m_20;
            obj = new T084233d4(v, a);
        }
    return obj;
}
