/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CPPhonebookProxyC1Eii=0x08721448 _ZTV16CPPhonebookProxy=0x095d8a7c _ZN11CHBPairListC1Ev=0x080642b0 _ZN11CStringListC1Ev=0x08099b5c _ZN8CIntListC1Ev=0x08085636 _ZN15PhonebookFieldAC1Ev=0x08073e7c _ZN9CHBClientC2EiiiPKvPiS2_=0x080936c8 */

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

class CStringList {
public:
    CStringList();

private:
    int m_0[4];
};

class CIntList {
public:
    CIntList();

private:
    int m_0[4];
};

class PhonebookFieldA {
public:
    PhonebookFieldA();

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

class CPPhonebookProxy : public CHBClient {
public:
    CPPhonebookProxy(int address, int context);
    virtual void v0();

private:
    static const void *names() __asm__("FUN_087211b8");

    CHBString m_100;
    int m_104;
    int m_108;
    char m_112[88];
    CHBPairList m_200;
    CStringList m_216;
    CHBPairList m_232;
    CIntList m_248;
    CHBPairList m_264;
    char m_280[4];
    CStringList m_284;
    CIntList m_300;
    char m_316[8];
    PhonebookFieldA m_324;
    CHBPairList m_340;
    char m_356[24];
    CHBString m_380;
    CHBString m_384;
    CHBString m_388;
    CHBString m_392;
};

CPPhonebookProxy::CPPhonebookProxy(int address, int context)
    : CHBClient(address, context, 29, names(), &m_104, &m_108)
{
}
