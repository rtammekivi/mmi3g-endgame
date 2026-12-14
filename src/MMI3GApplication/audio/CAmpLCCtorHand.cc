/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN10AmpFunctorD1Ev=0x08077774 */
struct Skin {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual int v18();
    virtual int v19();
    virtual int v20();
    virtual int v21();
    virtual int v22();
    virtual int v23();
    virtual int v24();
    virtual int v25();
    virtual int v26();
    virtual int v27();
    virtual int v28();
    virtual int v29();
    virtual int v30();
    virtual int v31();
    virtual int v32();
    virtual int v33();
    virtual int v34();
    virtual int v35();
    virtual int v36();
    virtual int v37();
    virtual int v38();
    virtual int v39();
    virtual int v40();
    virtual int v41();
    virtual int v42();
    virtual int v43();
    virtual int v44();
    virtual int v45();
    virtual int v46();
    virtual int v47();
    virtual int v48();
    virtual int v49();
    virtual int v50();
    virtual int v51();
    virtual int v52();
    virtual int v53();
    virtual int v54();
    virtual int v55();
    virtual int v56();
    virtual int v57();
    virtual int v58();
    virtual int v59();
    virtual int v60();
    virtual int v61();
    virtual int v62();
    virtual int v63();
};
extern char amp_d_09498754[] __asm__("d_09498754");
extern char amp_d_09a6ba18[] __asm__("d_09a6ba18");
extern char amp_d_09a31390[] __asm__("d_09a31390");
int ampCtx() __asm__("FUN_08c59114");
Skin *ampSkin() __asm__("FUN_0855666c");
int ampCreate(int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int) __asm__("FUN_08c59334");
void ampBase(char *, int) __asm__("FUN_08186ecc");
void ampText(char *, int, char *) __asm__("FUN_0809ca50");
void ampGroup(char *, int) __asm__("FUN_0809e120");
void ampGroupAdd(char *, char *) __asm__("FUN_0809e178");
void ampFlag(char *, int, int) __asm__("FUN_0809b69c");
struct AmpFunctor {
    char *vptr;
    AmpFunctor() : vptr(amp_d_09a31390) {}
    ~AmpFunctor();
};
void ampList(char *, const AmpFunctor &, int, int, int, int, int) __asm__("FUN_08c57028");
void f0837078c(char *self) __asm__("FUN_0837078c");
void f0837078c(char *self)
{
    ampBase(self, ampCreate(ampCtx(), ampSkin()->v2(), ampSkin()->v3(), 5000, ampSkin()->v5(), ampSkin()->v11(), ampSkin()->v12(), 1000, 0, ampSkin()->v15(), ampSkin()->v16(), 1000, 0, 1000, 0, 1000, 0, 0, 0, ampSkin()->v23(), ampSkin()->v24()));
    *(char **)(self + 0) = amp_d_09498754;
    ampList(self + 0x1a8, AmpFunctor(), 11, 0, 0, 0, 63);
    ampText(self + 0x1d8, 0, amp_d_09a6ba18);
    *(int *)(self + 20) = 0;
    *(int *)(self + 16) = 1;
    *(int *)(self + 0xe8) = 0;
    *(short *)(self + 24) = 0x114;
    *(int *)(self + 28) = 0x9002;
    ampGroup(self + 0x150, 2);
    ampGroupAdd(self + 0x150, self + 0x1d8);
    ampGroupAdd(self + 0x150, self + 0x1a8);
    ampGroup(self + 0xec, 0);
    ampGroup(self + 0x128, 0);
    ampGroup(self + 0x13c, 1);
    ampGroupAdd(self + 0x13c, self + 0x1d8);
    ampFlag(self + 0x184, 2, 0);
    ampFlag(self + 0x178, 1, 0);
    ampFlag(self + 0x190, 0, 0);
    ampFlag(self + 0x19c, 0, 0);
}

extern char amp_d_09498ad8[] __asm__("d_09498ad8");
extern char amp_d_09cd91e0[] __asm__("d_09cd91e0");
extern char amp_d_09cd91d0[] __asm__("d_09cd91d0");
void ampBase3(char *, int) __asm__("FUN_08186f54");
void ampLabel(char *, int) __asm__("FUN_0809e614");
void ampImage(char *, int, char *) __asm__("FUN_0809c8cc");
int ampGroupCount(char *) __asm__("FUN_0809e080");
void f08371b1c(char *self) __asm__("FUN_08371b1c");
void f08371b1c(char *self)
{
    ampBase3(self, ampCreate(ampCtx(), ampSkin()->v2(), ampSkin()->v3(), 1000, ampSkin()->v5(), ampSkin()->v11(), ampSkin()->v12(), 1000, 2, ampSkin()->v15(), ampSkin()->v16(), 1000, 2, 1000, 2, 1000, 2, 0, 0, ampSkin()->v23(), ampSkin()->v24()));
    *(char **)(self + 0) = amp_d_09498ad8;
    ampLabel(self + 0x1ac, 0);
    ampImage(self + 0x1c0, -13, amp_d_09cd91e0);
    ampText(self + 0x1d8, 0, amp_d_09cd91d0);
    *(int *)(self + 20) = 0;
    *(int *)(self + 16) = 1;
    *(int *)(self + 0xe8) = 0;
    *(short *)(self + 24) = 0xd12;
    *(unsigned char *)(self + 0x1a8) = 3;
    *(int *)(self + 28) = 0x9007;
    ampGroup(self + 0x150, 2);
    ampGroupAdd(self + 0x150, self + 0x1ac);
    ampGroupAdd(self + 0x150, self + 0x1c0);
    ampGroupAdd(self + 0x150, self + 0x1d8);
    ampGroup(self + 0xec, 2);
    ampGroupAdd(self + 0xec, self + 0x1ac);
    ampGroupAdd(self + 0xec, self + 0x1c0);
    ampGroupAdd(self + 0xec, self + 0x1d8);
    ampGroup(self + 0x128, 2);
    ampGroupAdd(self + 0x128, self + 0x1ac);
    ampGroupAdd(self + 0x128, self + 0x1c0);
    ampGroupAdd(self + 0x128, self + 0x1d8);
    ampFlag(self + 0x178, *(unsigned char *)(self + 0x1a8), 0);
    ampFlag(self + 0x184, *(unsigned char *)(self + 0x1a8), 0);
    ampFlag(self + 0x19c, ampGroupCount(self + 0x114), 0);
    ampFlag(self + 0x190, ampGroupCount(self + 0x100), 0);
}

extern char amp_d_09498914[] __asm__("d_09498914");
void ampBase8(char *, int) __asm__("FUN_08c60388");
void ampItem(char *) __asm__("FUN_08098974");
struct AmpWidget {
    char m_0[16];
    int m_16;
    int m_20;
    short m_24;
    int m_28;
};
void f08374940(char *self) __asm__("FUN_08374940");
void f08374940(char *self)
{
    ampBase8(self, ampCreate(ampCtx(), ampSkin()->v2(), ampSkin()->v3(), 1000, ampSkin()->v5(), ampSkin()->v11(), ampSkin()->v12(), 1000, 2, ampSkin()->v15(), ampSkin()->v16(), 1000, 2, 1000, 2, 1000, 2, 0, 0, ampSkin()->v23(), ampSkin()->v24()));
    *(char **)(self + 0) = amp_d_09498914;
    ampItem(self + 0x1b8);
    ampItem(self + 0x1c8);
    ampItem(self + 0x1d8);
    AmpWidget *w = (AmpWidget *)self;
    w->m_16 = 1;
    *(int *)(self + 0xe8) = 0;
    w->m_24 = 0x467;
    w->m_20 = 0;
    *(unsigned char *)(self + 0x1a8) = 7;
    *(unsigned char *)(self + 0x1a9) = 3;
    *(int *)(self + 0x1ac) = 1;
    w->m_28 = 0x9007;
    ampFlag(self + 0x178, *(unsigned char *)(self + 0x1a8), 0);
    ampFlag(self + 0x184, *(unsigned char *)(self + 0x1a8), 0);
    ampFlag(self + 0x190, 1, 0);
    ampFlag(self + 0x19c, 1, 0);
}

void ampSet(char *list, int i) __asm__("FUN_0809b566");
int ampIsSet(char *list, int i) __asm__("FUN_0809b520");

int ampSetFirst(char *self) __asm__("FUN_083734c0");
int ampSetFirst(char *self)
{
    ampSet(self + 0x184, 0);
    return 1;
}

int ampSetFirstB(char *self) __asm__("FUN_08373ca0");
int ampSetFirstB(char *self)
{
    ampSet(self + 0x184, 0);
    return 1;
}

int ampSetAll(char *self) __asm__("FUN_08372a68");
int ampSetAll(char *self)
{
    if (!ampIsSet(self + 0x184, 0))
        ampSet(self + 0x184, 0);
    if (!ampIsSet(self + 0x184, 1))
        ampSet(self + 0x184, 1);
    if (!ampIsSet(self + 0x184, 2))
        ampSet(self + 0x184, 2);
    if (!ampIsSet(self + 0x184, 3))
        ampSet(self + 0x184, 3);
    if (!ampIsSet(self + 0x184, 4))
        ampSet(self + 0x184, 4);
    if (!ampIsSet(self + 0x184, 5))
        ampSet(self + 0x184, 5);
    if (!ampIsSet(self + 0x184, 6))
        ampSet(self + 0x184, 6);
    if (!ampIsSet(self + 0x184, 7))
        ampSet(self + 0x184, 7);
    if (!ampIsSet(self + 0x184, 8))
        ampSet(self + 0x184, 8);
    if (!ampIsSet(self + 0x184, 9))
        ampSet(self + 0x184, 9);
    if (!ampIsSet(self + 0x184, 10))
        ampSet(self + 0x184, 10);
    if (!ampIsSet(self + 0x184, 11))
        ampSet(self + 0x184, 11);
    if (!ampIsSet(self + 0x184, 12))
        ampSet(self + 0x184, 12);
    if (!ampIsSet(self + 0x184, 13))
        ampSet(self + 0x184, 13);
    if (!ampIsSet(self + 0x184, 14))
        ampSet(self + 0x184, 14);
    if (!ampIsSet(self + 0x184, 15))
        ampSet(self + 0x184, 15);
    if (!ampIsSet(self + 0x184, 16))
        ampSet(self + 0x184, 16);
    if (!ampIsSet(self + 0x184, 17))
        ampSet(self + 0x184, 17);
    if (!ampIsSet(self + 0x184, 18))
        ampSet(self + 0x184, 18);
    if (!ampIsSet(self + 0x184, 19))
        ampSet(self + 0x184, 19);
    if (!ampIsSet(self + 0x184, 20))
        ampSet(self + 0x184, 20);
    if (!ampIsSet(self + 0x184, 21))
        ampSet(self + 0x184, 21);
    if (!ampIsSet(self + 0x184, 22))
        ampSet(self + 0x184, 22);
    if (!ampIsSet(self + 0x184, 23))
        ampSet(self + 0x184, 23);
    if (!ampIsSet(self + 0x184, 24))
        ampSet(self + 0x184, 24);
    if (!ampIsSet(self + 0x184, 25))
        ampSet(self + 0x184, 25);
    if (!ampIsSet(self + 0x184, 26))
        ampSet(self + 0x184, 26);
    return 1;
}
