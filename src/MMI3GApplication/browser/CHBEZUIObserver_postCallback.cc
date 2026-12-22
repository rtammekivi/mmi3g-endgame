/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN22CBrowserOpenWindowDataC1ERKiRK9CHBStringS1_S1_=0x083a5d00 _ZN22CBrowserOpenWindowDataD1Ev=0x083a5d34 _ZN23CBrowserLeaveSecureDataC1ERKi9CHBString=0x083a5de8 _ZN23CBrowserLeaveSecureDataD1Ev=0x083a5e04 _ZN24CBrowserCookieDialogDataC1ERKi9CHBStringS2_=0x083a6030 _ZN24CBrowserCookieDialogDataD1Ev=0x083a6068 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 */
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094eeb78");
extern const char s_openWindow[] __asm__("s_094ef2d0");
extern const char s_openUrl[] __asm__("s_094ef300");
extern const char s_openFeature[] __asm__("s_094ef320");
extern const char s_contentError[] __asm__("s_094ef344");
extern const char s_cookieDialog[] __asm__("s_094ef3a0");
extern const char s_cookieUrl[] __asm__("s_094ef3dc");
extern const char s_cookieText[] __asm__("s_094ef3f8");
extern const char s_leaveSecure[] __asm__("s_094ef418");
extern const char s_isSecure[] __asm__("s_094ef458");
extern const char s_newLocation[] __asm__("s_094ef47c");
extern const char s_https[] __asm__("s_094ef498");
extern const char s_notSecure[] __asm__("s_094ef4a4");
extern const char s_stillSecure[] __asm__("s_094ef4e0");
extern const char s_wasNotSecure[] __asm__("s_094ef524");

extern const CHBTraceInfo traceWarning __asm__("d_09cd9a08");
extern const CHBTraceInfo traceLocation __asm__("d_09cd99d8");


struct CPageText {
    int m_0[4];
    char m_text[1];
};

class CBrowserOpenWindowData {
public:
    CBrowserOpenWindowData(const int &panel, const CHBString &url, const int &width, const int &height);
    ~CBrowserOpenWindowData();

private:
    int m_0[4];
};

class CBrowserCookieDialogData {
public:
    CBrowserCookieDialogData(const int &panel, CHBString url, CHBString text);
    ~CBrowserCookieDialogData();

private:
    int m_0[3];
};

class CBrowserLeaveSecureData {
public:
    CBrowserLeaveSecureData(const int &panel, CHBString url);
    ~CBrowserLeaveSecureData();

private:
    int m_0[2];
};

void postEvent(const CBrowserOpenWindowData &data) __asm__("FUN_083b6460");
void postEvent(const CBrowserCookieDialogData &data) __asm__("FUN_083b65b4");
void postEvent(const CBrowserLeaveSecureData &data) __asm__("FUN_083b66ec");
void *copyMemory(void *target, const void *source, unsigned size) __asm__("memcpy");
CPageText *lockPageText(void *text) __asm__("FUN_08b03e80");
void unlockPageText(void *text) __asm__("FUN_08b03ea8");
const char *lockText(void *text) __asm__("FUN_08b03f08");
void unlockText(void *text) __asm__("FUN_08b03f30");
void *createPageText(const char *text) __asm__("FUN_08aeea14");
void *createText(const char *text) __asm__("FUN_08b8f6ec");
CHBStringIterator findText(const CHBString &text, const CHBString &pattern) __asm__("FUN_0806a134");

int CHBEZUIObserver::postCallback(CBrowserRequest *request, CBrowserReply *reply)
{
    int result = 1;
    if (!request)
        hbAssertFailed(1175, s_file);
    else if (!reply)
        hbAssertFailed(1175, s_file);
    else if (!m_front)
        hbAssertFailed(1175, s_file);
    else
    switch (request->m_type) {
    case 18: {
        CHBTrace trace(&traceWarning);
        trace.info(s_openWindow);
        m_replyKind = 18;
        copyMemory(&m_request, request, sizeof(CBrowserRequest));
        copyMemory(&m_reply, reply, sizeof(CBrowserReply));
        CHBString url;
        CHBString feature;
        m_replyKind = 18;
        if (request->m_url) {
            url = CHBString(lockPageText(request->m_url)->m_text);
            trace.info(s_openUrl, url.c_str());
            unlockPageText(request->m_url);
        }
        if (request->m_text) {
            feature = CHBString(lockPageText(request->m_text)->m_text);
            trace.info(s_openFeature, feature.c_str());
            unlockPageText(request->m_text);
        }
        clearMemory(request, 0, sizeof(CBrowserRequest));
        CBrowserOpenWindowData data(m_front->currentPanel(), url, 700, 380);
        postEvent(data);
        result = 2;
        break;
    }
    case 32: {
        CHBTrace trace(&traceWarning);
        trace.info(s_contentError, request->m_error, request->m_status);
        break;
    }
    case 3: {
        CHBTrace trace(&traceWarning);
        trace.info(s_cookieDialog);
        copyMemory(&m_request, request, sizeof(CBrowserRequest));
        copyMemory(&m_reply, reply, sizeof(CBrowserReply));
        m_replyKind = 3;
        m_request.m_url = 0;
        m_request.m_text = 0;
        CHBString url;
        if (request->m_url) {
            const char *text = lockPageText(request->m_url)->m_text;
            url = text;
            trace.info(s_cookieUrl, url.c_str());
            m_request.m_url = createPageText(text);
            unlockPageText(request->m_url);
        }
        CHBString cookie;
        if (request->m_text) {
            const char *text = lockText(request->m_text);
            cookie = text;
            trace.info(s_cookieText, cookie.c_str());
            m_request.m_text = createText(text);
            unlockText(request->m_text);
        }
        int panel = m_front->m_panel;
        clearMemory(request, 0, sizeof(CBrowserRequest));
        CBrowserCookieDialogData data(panel, url, cookie);
        postEvent(data);
        result = 2;
        break;
    }
    case 0:
        m_locationRequested = 1;
        if (m_askLeaveSecure) {
            CHBTrace trace(&traceLocation);
            trace.info(s_leaveSecure);
            if (m_isSecure) {
                trace.info(s_isSecure);
                const CBrowserLocation *location = &request->m_location;
                if (((location->m_flags & 0xfff000) >> 13) & 1) {
                    void *text = location->m_url;
                    CHBString url(lockPageText(text)->m_text);
                    unlockPageText(text);
                    trace.info(s_newLocation, url.c_str());
                    CHBStringIterator position = findText(url, CHBString(s_https));
                    if (!*position) {
                        trace.info(s_notSecure);
                        copyMemory(&m_request, request, sizeof(CBrowserRequest));
                        copyMemory(&m_reply, reply, sizeof(CBrowserReply));
                        m_replyKind = 0;
                        clearMemory(request, 0, sizeof(CBrowserRequest));
                        int panel = m_front->m_panel;
                        CBrowserLeaveSecureData data(panel, url);
                        postEvent(data);
                        result = 2;
                    } else
                        trace.info(s_stillSecure);
                }
            } else
                trace.info(s_wasNotSecure);
        }
        break;
    }
    return result;
}
