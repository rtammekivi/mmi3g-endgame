/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN13CResourceBaseC2Ev=0x080ab738 _ZN14CVoiceResourceC1Ev=0x087591fc _ZN19CNavigationResourceC1Ev=0x087593b0 _ZN16CBrowserResourceC1Ev=0x0875a344 _ZTV14CVoiceResource=0x095e2bf0 _ZTV19CNavigationResource=0x095e2c88 _ZTV16CBrowserResource=0x095e30a8 */

class CFlagSet {
public:
    void reset(int value) __asm__("FUN_0809e120");

private:
    int m_0[5];
};

class CFlagRange {
public:
    void assign(int first, int last) __asm__("FUN_0809b69c");

private:
    int m_0[12];
};

class CResource {
public:
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual void r5();
    virtual void r6();
    virtual void r7();
    virtual void r8();
    virtual void r9();
    virtual void r10();
    virtual void r11();
    virtual void r12();
    virtual void r13();
    virtual void r14();
    virtual void r15();
    virtual void r16();
    virtual void r17();
    virtual void r18();
    virtual void r19();
    virtual void r20();
    virtual void r21();
    virtual void r22();
    virtual void r23();
    virtual void r24();
    virtual void r25();
    virtual void r26();
    virtual void r27();
    virtual void r28();
    virtual void r29();
    virtual void r30();

protected:
    int m_4;
    int m_8;
    int m_12;
    short m_16;
    int m_20;
    char m_24[116];
};

class CResourceEvents {
public:
    virtual void e0();

private:
    int m_144[3];
};

class CResourceBase : public CResource, public CResourceEvents {
public:
    CResourceBase();

protected:
    struct State {
        int m_0[10];
        int m_40;
        int m_44[4];
        int m_60;
    };
    CFlagSet m_156;
    CFlagSet m_176;
    CFlagSet m_196;
    int m_216[5];
    CFlagSet m_236;
    char m_256[12];
    CFlagRange m_268;
    int m_316;

    State &state() { return *(State *)((char *)this + 252); }
};

class CVoiceResource : public CResourceBase {
public:
    CVoiceResource();
    virtual void r0();
};

CVoiceResource::CVoiceResource()
{
    m_4 = 1;
    m_12 = 1;
    m_8 = 0;
    m_16 = 513;
    state().m_40 = 0;
    state().m_60 = 0;
    m_316 = 0;
    m_20 = 0x8001;
    m_196.reset(0);
    m_156.reset(1);
    m_176.reset(0);
    m_236.reset(0);
    m_268.assign(0, 0);
}

class CNavigationResource : public CResourceBase {
public:
    CNavigationResource();
    virtual void r0();
};

CNavigationResource::CNavigationResource()
{
    m_4 = 1;
    m_12 = 1;
    m_8 = 0;
    m_16 = 514;
    state().m_40 = 0;
    state().m_60 = 0;
    m_316 = 0;
    m_20 = 0x8001;
    m_196.reset(0);
    m_156.reset(1);
    m_176.reset(0);
    m_236.reset(0);
    m_268.assign(0, 0);
}

class CBrowserResource : public CResourceBase {
public:
    CBrowserResource();
    virtual void r0();
};

CBrowserResource::CBrowserResource()
{
    m_4 = 1;
    m_12 = 1;
    m_8 = 0;
    m_16 = 1124;
    state().m_40 = 0;
    state().m_60 = 0;
    m_316 = 0;
    m_20 = 0x8001;
    m_196.reset(0);
    m_156.reset(1);
    m_176.reset(0);
    m_236.reset(0);
    m_268.assign(0, 0);
}
