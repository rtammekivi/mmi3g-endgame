/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZdaPv=0x0807e79c */
void operator delete[](void *p) throw();

void smsDecrease(int *p) __asm__("FUN_08833f1c");
void smsDecrease(int *p)
{
    int v = *p;
    *p = v > 0 ? v - 1 : 0;
}

struct CSmsE4 {
    int v;
};

struct CSmsList4 {
    int m_c;
    int m_cap;
    CSmsE4 *m_d;
    CSmsE4 m_dflt;
    CSmsE4 *at(int i) __asm__("FUN_0806baf8");
};

CSmsE4 *smsLast(CSmsList4 *l) __asm__("FUN_08834b18");
CSmsE4 *smsLast(CSmsList4 *l)
{
    return l->at(l->m_c - 1);
}

int smsTarget(char *self, int a, int b, int c) __asm__("FUN_08834de8");
int smsFwd(int *self, int c) __asm__("FUN_08834ee8");
int smsFwd(int *self, int c)
{
    return smsTarget((char *)self, *self, 1, c);
}

int smsTarget2(char *self, int a, int b, int c) __asm__("FUN_0883ef3c");
int smsFwd2(int *self, int c) __asm__("FUN_0883f0a4");
int smsFwd2(int *self, int c)
{
    return smsTarget2((char *)self, *self, 1, c);
}

struct CSmsBuf {
    int m_0;
    int m_4;
    char *m_8;
};

void smsFree(CSmsBuf *p) __asm__("FUN_088341fc");
void smsFree(CSmsBuf *p)
{
    delete[] p->m_8;
    p->m_8 = 0;
}

struct CSmsSlot {
    int m_0;
    char *m_4;
    int m_8;
    int m_c;
    char *m_10;
    int m_14;
    char *m_18;
};

void smsInit(CSmsSlot *p) __asm__("FUN_08837b9c");
void smsInit(CSmsSlot *p)
{
    char *e = (char *)0x09a31390;
    p->m_4 = e;
    p->m_10 = e;
    p->m_18 = e;
}

typedef void (*CSmsVFn)(char *p);
void smsCallC8(char *p) __asm__("FUN_08838448");
void smsCallC8(char *p)
{
    (*(CSmsVFn *)(*(char **)p + 0xc8))(p);
}
