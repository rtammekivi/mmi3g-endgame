/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9BrowserIdC1Eii=0x08084d62 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_094e852c");

struct BrowserId {
    BrowserId(int a, int b);
    int m_0[4];
};

class CSGBrowserImplEvent {
public:
    char m_0[20];
    unsigned m_value;
};

class CSGBrowserImplGuard {
public:
    void check0839e164() __asm__("FUN_0839e164");
    void check0839e190() __asm__("FUN_0839e190");
    void check0839e290() __asm__("FUN_0839e290");
    void check0839e390() __asm__("FUN_0839e390");
    void check0839eda0() __asm__("FUN_0839eda0");

private:
    void *m_p;
};

class CSGBrowserImpl {
public:
    BrowserId f083986fc() __asm__("FUN_083986fc");
    void call083991e4(CSGBrowserImplEvent *ev) __asm__("FUN_083991e4");
    void call08399218(CSGBrowserImplEvent *ev) __asm__("FUN_08399218");
    void call0839924c(CSGBrowserImplEvent *ev) __asm__("FUN_0839924c");
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2(const int &v) = 0;
    virtual void vf3(const int &v) = 0;
    virtual void vf4(const int &v) = 0;
    virtual void vf5(const int &v) = 0;
    virtual void vf6(const int &v) = 0;
    virtual void vf7(const int &v) = 0;
    virtual void vf8(const int &v) = 0;
    virtual void vf9(const int &v) = 0;
    virtual void vf10(const int &v) = 0;
    virtual void vf11(const int &v) = 0;
    virtual void vf12(const int &v) = 0;
    virtual void vf13(const int &v) = 0;
    virtual void vf14(const int &v) = 0;
    virtual void vf15(const int &v) = 0;
    virtual void vf16(const int &v) = 0;
    virtual void vf17(const int &v) = 0;
    virtual void vf18(const int &v) = 0;
    virtual void vf19(const int &v) = 0;
    virtual void vf20(const int &v) = 0;
    virtual void vf21(const int &v) = 0;
    virtual void vf22(const int &v) = 0;
    virtual void vf23(const int &v) = 0;
    virtual void vf24(const int &v) = 0;
    virtual void vf25(const int &v) = 0;
    virtual void vf26(const int &v) = 0;
    virtual void vf27(const int &v) = 0;
    virtual void vf28(const int &v) = 0;
    virtual void vf29(const int &v) = 0;
    virtual void vf30(const int &v) = 0;
    virtual void vf31(const int &v) = 0;
    virtual void vf32(const int &v) = 0;
    virtual void vf33(const int &v) = 0;
    virtual void vf34(const int &v) = 0;
    virtual void vf35(const int &v) = 0;
    virtual void vf36(const int &v) = 0;
    virtual void vf37(const int &v) = 0;
    virtual void vf38(const int &v) = 0;
    virtual void vf39(const int &v) = 0;
    virtual void vf40(const int &v) = 0;
    virtual void vf41(const int &v) = 0;
    virtual void vf42(const int &v) = 0;
    virtual void vf43(const int &v) = 0;
    virtual void vf44(const int &v) = 0;
    virtual void vf45(const int &v) = 0;
    virtual void vf46(const int &v) = 0;
    virtual void vf47(const int &v) = 0;
    virtual void vf48(const int &v) = 0;
    virtual void vf49(const int &v) = 0;
    virtual void vf50(const int &v) = 0;
    virtual void vf51(const int &v) = 0;
    virtual void vf52(const int &v) = 0;
    virtual void vf53(const int &v) = 0;
    virtual void vf54(const int &v) = 0;
    virtual void vf55(const int &v) = 0;
    virtual void vf56(const int &v) = 0;
    virtual void vf57(const int &v) = 0;
};

void CSGBrowserImplGuard::check0839e164()
{
    if (m_p)
        hbAssertFailed(177, sourceFile);
}

void CSGBrowserImplGuard::check0839e190()
{
    if (m_p)
        hbAssertFailed(177, sourceFile);
}

void CSGBrowserImplGuard::check0839e290()
{
    if (m_p)
        hbAssertFailed(177, sourceFile);
}

void CSGBrowserImplGuard::check0839e390()
{
    if (m_p)
        hbAssertFailed(177, sourceFile);
}

void CSGBrowserImplGuard::check0839eda0()
{
    if (m_p)
        hbAssertFailed(177, sourceFile);
}

void CSGBrowserImpl::call083991e4(CSGBrowserImplEvent *ev)
{
    vf48(ev->m_value);
}

void CSGBrowserImpl::call08399218(CSGBrowserImplEvent *ev)
{
    vf53(ev->m_value);
}

void CSGBrowserImpl::call0839924c(CSGBrowserImplEvent *ev)
{
    vf57(ev->m_value);
}

BrowserId CSGBrowserImpl::f083986fc()
{
    return BrowserId(4, 2);
}
