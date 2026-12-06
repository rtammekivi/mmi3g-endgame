/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CBSSBasenwEj=0x0807e738 _ZN8CBSSObjAC1EPv=0x0847f0d0 _ZN8CBSSObjBC1EPv=0x0847f61c _ZN8CBSSObjCC1Eiii=0x0848227c _ZN8CBSSObjDC1Eiii=0x08481edc _ZN8CBSSObjEC1Ev=0x08483ef0 */

struct CBSSBase {
    static void *operator new(unsigned) throw();
};

struct CBSSObjA : CBSSBase {
    CBSSObjA(void *self);
    char m_0[108];
};

struct CBSSObjB : CBSSBase {
    CBSSObjB(void *self);
    char m_0[104];
};

struct CBSSObjC : CBSSBase {
    CBSSObjC(int a, int b, int c);
    char m_0[16];
};

struct CBSSObjD : CBSSBase {
    CBSSObjD(int a, int b, int c);
    char m_0[16];
};

struct CBSSObjE : CBSSBase {
    CBSSObjE();
    char m_0[16];
};

struct CBSSParams {
    int m_0;
    int a;
    int b;
    int c;
};

CBSSObjA *createObjA(void *self) __asm__("FUN_0847f108");
CBSSObjA *createObjA(void *self)
{
    return new CBSSObjA(self);
}

CBSSObjB *createObjB(void *self) __asm__("FUN_0847f760");
CBSSObjB *createObjB(void *self)
{
    return new CBSSObjB(self);
}

CBSSObjC *createObjC(const CBSSParams *p) __asm__("FUN_084838e0");
CBSSObjC *createObjC(const CBSSParams *p)
{
    return new CBSSObjC(p->a, p->b, p->c);
}

CBSSObjD *createObjD(const CBSSParams *p) __asm__("FUN_08483954");
CBSSObjD *createObjD(const CBSSParams *p)
{
    return new CBSSObjD(p->a, p->b, p->c);
}

extern CBSSObjE *instanceE __asm__("d_09a37910");

CBSSObjE *getObjE() __asm__("FUN_08483f60");
CBSSObjE *getObjE()
{
    if (instanceE == 0)
        instanceE = new CBSSObjE;
    return instanceE;
}

extern const char nameFirst[] __asm__("s_095205d4");
extern const char nameSecond[] __asm__("s_095205c4");
extern const char nameThird[] __asm__("s_095205e8");
extern const char nameUnknown[] __asm__("s_095205f0");

const char *objEName(int v) __asm__("FUN_08483e58");
const char *objEName(int v)
{
    switch (v) {
    case 0:
        return nameFirst;
    case 1:
        return nameSecond;
    case 2:
        return nameThird;
    }
    return nameUnknown;
}

extern const char kindName0[] __asm__("s_095205fc");
extern const char kindName1[] __asm__("s_09520610");
extern const char kindName2[] __asm__("s_09520628");
extern const char kindName3[] __asm__("s_0952063c");
extern const char kindName4[] __asm__("s_09520650");

const char *kindName(unsigned v) __asm__("FUN_08483e98");
const char *kindName(unsigned v)
{
    switch (v) {
    case 0:
        return kindName0;
    case 1:
        return kindName1;
    case 2:
        return kindName2;
    case 3:
        return kindName3;
    case 4:
        return kindName4;
    }
    return nameUnknown;
}
