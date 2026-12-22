/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo loadUrlTrace __asm__("d_09cfc698");
extern const char sourceFile[] __asm__("s_096524d0");
extern const char emptyUrl[] __asm__("s_096527bc");
extern const char msgLoadNextUrl[] __asm__("s_09652880");
extern const char msgWorkaround[] __asm__("s_0965289c");
extern const char msgNoFile[] __asm__("s_096528e8");
extern const char msgRequestLoadUrl[] __asm__("s_0965291c");
void assertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CBrowserActivation {
public:
    const char *name() const __asm__("FUN_0881f348");

private:
    int m_0[3];
};

class CBrowserDevCtrl {
public:
    void requestLoadUrl(int session, const CHBString &url) __asm__("FUN_08811818");
};

class CBrowserPresCtrl {
public:
    virtual ~CBrowserPresCtrl();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void updateLoadResult(const int &result);

private:
    void loadNextUrl() __asm__("FUN_088127bc");
    CHBString resolveUrl(CHBString url) __asm__("FUN_08812430");
    bool fileExists(CHBString url) __asm__("FUN_0881208c");

    int m_4[50];
    CBrowserDevCtrl m_devCtrl;
    char m_205[463];
    int m_session;
    int m_672[63];
    int m_checkFiles;
    int m_928[38];
    CBrowserActivation m_activation;
    CHBString m_nextUrl;
};

void CBrowserPresCtrl::loadNextUrl()
{
    CHBTrace trace(&loadUrlTrace);
    if (trace.isEnabled(64)) {
        const char *name = m_activation.name();
        trace.debug(msgLoadNextUrl, name, m_nextUrl.c_str());
    }
    int empty = (m_nextUrl != CHBString(emptyUrl)) ^ 1;
    if (empty)
        assertFailed(432, sourceFile);
    CHBString url = resolveUrl(m_nextUrl);
    if (m_checkFiles) {
        trace.info(msgWorkaround);
        int missing = fileExists(url) ^ 1;
        if (missing) {
            trace.warning(msgNoFile);
            updateLoadResult(0);
            return;
        }
    }
    if (trace.isEnabled(64))
        trace.debug(msgRequestLoadUrl, url.c_str());
    m_devCtrl.requestLoadUrl(m_session, url);
    m_nextUrl = emptyUrl;
}
