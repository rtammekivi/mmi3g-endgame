/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CPBrowseProxyC1Eii=0x0872c61c _ZTV13CPBrowseProxy=0x095d9574 _ZN12BrowseFieldAC1Ev=0x0860a714 _ZN11CStringListC1Ev=0x08099b5c _ZN12BrowseFieldBC1Ev=0x08728158 _ZN11CHBPairListC1Ev=0x080642b0 _ZN8CIntListC1Ev=0x08085636 _ZN9CHBClientC2EiiiPKvPiS2_=0x080936c8 */

class BrowseFieldA {
public:
    BrowseFieldA();

private:
    int m_0[5];
};

class CStringList {
public:
    CStringList();

private:
    int m_0[4];
};

class BrowseFieldB {
public:
    BrowseFieldB();

private:
    int m_0[9];
};

extern char *const emptyString __asm__("d_09a31390");

class CHBString {
public:
    CHBString() : m_0((char *)&emptyString) {}

private:
    char *m_0;
};

class CHBPairList {
public:
    CHBPairList();

private:
    int m_0[4];
};

class CIntList {
public:
    CIntList();

private:
    int m_0[4];
};

class CHBClient {
public:
    CHBClient(int address, int context, int count, const void *names, int *first, int *second);
    virtual void v0();

private:
    int m_4[24];
};

class CPBrowseProxy : public CHBClient {
public:
    CPBrowseProxy(int address, int context);
    virtual void v0();

private:
    static const void *names() __asm__("FUN_0872c36c");

    BrowseFieldA m_100;
    CStringList m_120;
    CStringList m_136;
    char m_152[24];
    BrowseFieldB m_176;
    CHBString m_212;
    BrowseFieldB m_216;
    char m_252[4];
    int m_256;
    char m_260[48];
    int m_308;
    char m_312[108];
    CStringList m_420;
    CHBString m_436;
    char m_440[4];
    CHBString m_444;
    CHBPairList m_448;
    char m_464[12];
    CHBPairList m_476;
    CHBPairList m_492;
    char m_508[8];
    CHBString m_516;
    char m_520[8];
    CHBString m_528;
    CIntList m_532;
    char m_548[20];
    CHBString m_568;
};

CPBrowseProxy::CPBrowseProxy(int address, int context)
    : CHBClient(address, context, 64, names(), &m_256, &m_308)
{
}
