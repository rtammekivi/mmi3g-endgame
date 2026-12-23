/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/browser */
/* asmtree-syms: memcpy=0x08049910 _ZN18CBrowserHttpStatusD1Ev=0x08f66c20 _ZN18CBrowserUpdateDataC1ERKiS1_=0x083a3dd4 _ZN18CBrowserUpdateDataD1Ev=0x083a3dea _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1EPKcj=0x08078018 _ZN9CHBStringD1Ev=0x08077774 _ZN15CBrowserUrlDataC1ERKiRK9CHBString=0x083a39cc _ZN15CBrowserUrlDataD1Ev=0x083a39f4 _ZN16CHBBrFileLoggingC1ERK9CHBString=0x08f6f230 _ZN17CBrowserAlertDataC1ERKiRK9CHBString=0x083a4f80 _ZN17CBrowserAlertDataD1Ev=0x083a4fa8 _ZN17CBrowserTitleDataC1ERKiRK9CHBString=0x083a3aa8 _ZN17CBrowserTitleDataD1Ev=0x083a3ad0 _ZN18CBrowserHttpStatusC1Ev=0x08f66bda _ZN20CBrowserSecurityDataC1ERKiS1_=0x083a462c _ZN20CBrowserSecurityDataD1Ev=0x083a4642 _ZN21CBrowserFocusableDataC1ERKiS1_=0x083a456c _ZN21CBrowserFocusableDataD1Ev=0x083a4582 _ZN22CBrowserHttpStatusDataC1ERK18CBrowserHttpStatus=0x083a5128 _ZN22CBrowserHttpStatusDataD1Ev=0x083a513c _ZN23CBrowserLoginDialogDataC1ERKiRK9CHBStringS4_S4_=0x083a51f0 _ZN23CBrowserLoginDialogDataD1Ev=0x083a5230 _ZN23CBrowserSetLocationDataC1ERKiRK9CHBString=0x083a4490 _ZN23CBrowserSetLocationDataD1Ev=0x083a44b8 _ZN24CBrowserPromptDialogDataC1ERKiRK9CHBStringS4_b=0x083a4d70 _ZN24CBrowserPromptDialogDataD1Ev=0x083a4db0 _ZN24CBrowserWindowClosedDataC1ERKi=0x083a5aa0 _ZN24CBrowserWindowClosedDataD1Ev=0x083a5ab2 _ZN25CBrowserConfirmDialogDataC1ERKiRK9CHBStringS4_S4_=0x083a4e74 _ZN25CBrowserConfirmDialogDataD1Ev=0x083a4eb4 _ZN29CBrowserCertificateDialogDataC1ERKiRKjRK9CHBStringS6_S6_=0x083a4c68 _ZN29CBrowserCertificateDialogDataD1Ev=0x083a4ca4 */
#define CHBSTRING_SIZED_CTOR
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094eeb78");
extern const char s_cookieDialog[] __asm__("s_094ef92c");
extern const char s_streamState[] __asm__("s_094ef948");
extern const char s_contentError[] __asm__("s_094ef978");
extern const char s_contentState[] __asm__("s_094ef9c8");
extern const char s_secure[] __asm__("s_094ef9f8");
extern const char s_notSecure[] __asm__("s_094efa14");
extern const char s_noSecureConnection[] __asm__("s_094efa34");
extern const char s_paneState[] __asm__("s_094efa58");
extern const char s_changedUrl[] __asm__("s_094efa88");
extern const char s_noUrlMemory[] __asm__("s_094efaac");
extern const char s_title[] __asm__("s_094efad8");
extern const char s_noTitleMemory[] __asm__("s_094efb04");
extern const char s_windowState[] __asm__("s_094efb34");
extern const char s_httpStatus[] __asm__("s_094efb64");
extern const char s_noHttpStatus[] __asm__("s_094efb90");
extern const char s_sourceLog[] __asm__("s_094efbd8");
extern const char s_logCreated[] __asm__("s_094efbe4");
extern const char s_readStart[] __asm__("s_094ee780");
extern const char s_readEnd[] __asm__("s_094ee774");
extern const char s_framesetState[] __asm__("s_094efc24");
extern const char s_contentRequest[] __asm__("s_094efc48");
extern const char s_addHeaderFailed[] __asm__("s_094efc7c");
extern const char s_setLocation[] __asm__("s_094efcac");
extern const char s_skippedInclusion[] __asm__("s_094efcd4");
extern const char s_authentication[] __asm__("s_094efcf8");
extern const char s_empty[] __asm__("s_094efd24");
extern const char s_login[] __asm__("s_094efd28");
extern const char s_certificateDialog[] __asm__("s_094efd64");
extern const char s_cannotDecode[] __asm__("s_094efda0");
extern const char s_cannotVerify[] __asm__("s_094efdc8");
extern const char s_unknownAlgorithm[] __asm__("s_094efdec");
extern const char s_invalidChain[] __asm__("s_094efe14");
extern const char s_untrusted[] __asm__("s_094efe3c");
extern const char s_basicConstraints[] __asm__("s_094efe60");
extern const char s_incorrectUsage[] __asm__("s_094efe88");
extern const char s_unsupportedExtension[] __asm__("s_094efebc");
extern const char s_noRevocationList[] __asm__("s_094efef0");
extern const char s_revoked[] __asm__("s_094eff24");
extern const char s_noIssuer[] __asm__("s_094eff4c");
extern const char s_wrongHost[] __asm__("s_094eff7c");
extern const char s_expired[] __asm__("s_094effbc");
extern const char s_rootExpired[] __asm__("s_094effe4");
extern const char s_certificateErrors[] __asm__("s_094f0014");
extern const char s_noMemory[] __asm__("s_094f003c");
extern const char s_decodingFailed[] __asm__("s_094f0050");
extern const char s_databaseError[] __asm__("s_094f0078");
extern const char s_unknownError[] __asm__("s_094f009c");
extern const char s_beginDecodeError[] __asm__("s_094f00ac");
extern const char s_issuerFailed[] __asm__("s_094f00d8");
extern const char s_subjectFailed[] __asm__("s_094f0118");
extern const char s_certificate[] __asm__("s_094f0170");
extern const char s_validity[] __asm__("s_094f01b0");
extern const char s_noCertificate[] __asm__("s_094f01ec");
extern const char s_errorCode[] __asm__("s_094f0214");
extern const char s_defaultAlert[] __asm__("s_094f0230");
extern const char s_alert[] __asm__("s_094f0238");
extern const char s_confirm[] __asm__("s_094f0250");
extern const char s_prompt[] __asm__("s_094f0284");
extern const char s_closeWindow[] __asm__("s_094f02a8");
extern const char s_wmlPrompt[] __asm__("s_094f02d8");

extern const CHBTraceInfo traceWarning __asm__("d_09cd9a08");
extern const CHBTraceInfo traceState __asm__("d_09cd99cc");
extern const CHBTraceInfo traceSource __asm__("d_09cd99a8");

struct CPageText {
    int m_0[4];
    char m_text[1];
};

struct CBrowserFrame {
    int m_0[32];
    int m_document;
    int m_132[15];
    int m_secure;
};

struct CBrowserContentRequest {
    int m_0[33];
};

struct CBrowserHttpStatus {
    CBrowserHttpStatus();
    ~CBrowserHttpStatus();

    int m_panel;
    int m_code;
};

struct CBrowserCertificateName {
    int m_0[7];
};

struct CBrowserCertificateTime {
    int m_low;
    int m_high;
};

struct CBrowserCertificateLabel {
    int m_0[3];
    const char *m_text;
};

struct CBrowserCertificate {
    int m_0;
    CBrowserCertificateLabel *m_label;
    int m_8[5];
    CBrowserCertificateName m_issuer;
    CBrowserCertificateTime m_start;
    CBrowserCertificateTime m_end;
    CBrowserCertificateName m_subject;
};

struct CBrowserCertificateDate {
    int m_year;
    int m_month;
    int m_day;
    int m_12[6];
};

struct CBrowserHexDigits {
    char m_digits[17];
};

extern const short newlineText __asm__("s_094efc20");
extern const CBrowserHexDigits hexDigits __asm__("s_094f015c");

class CBrowserSetLocationData {
public:
    CBrowserSetLocationData(const int &panel, const CHBString &url);
    ~CBrowserSetLocationData();

private:
    int m_0[2];
};

class CBrowserLoginDialogData {
public:
    CBrowserLoginDialogData(const int &panel, const CHBString &title, const CHBString &user,
                            const CHBString &password);
    ~CBrowserLoginDialogData();

private:
    int m_0[4];
};

class CBrowserCertificateDialogData {
public:
    CBrowserCertificateDialogData(const int &panel, const unsigned &errors, const CHBString &subject,
                                  const CHBString &issuer, const CHBString &serial);
    ~CBrowserCertificateDialogData();

private:
    int m_0[5];
};

class CBrowserAlertData {
public:
    CBrowserAlertData(const int &panel, const CHBString &text);
    ~CBrowserAlertData();

private:
    int m_0[2];
};

class CBrowserConfirmDialogData {
public:
    CBrowserConfirmDialogData(const int &panel, const CHBString &text, const CHBString &label,
                              const CHBString &secondLabel);
    ~CBrowserConfirmDialogData();

private:
    int m_0[4];
};

class CBrowserPromptDialogData {
public:
    CBrowserPromptDialogData(const int &panel, const CHBString &text, const CHBString &value, bool isWml);
    ~CBrowserPromptDialogData();

private:
    int m_0[4];
};

class CBrowserHttpStatusData {
public:
    CBrowserHttpStatusData(const CBrowserHttpStatus &status);
    ~CBrowserHttpStatusData();

private:
    int m_0[2];
};

class CBrowserWindowClosedData {
public:
    CBrowserWindowClosedData(const int &panel);
    ~CBrowserWindowClosedData();

private:
    int m_0[1];
};

class CBrowserFocusableData {
public:
    CBrowserFocusableData(const int &panel, const int &focusable);
    ~CBrowserFocusableData();

private:
    int m_0[2];
};

class CBrowserSecurityData {
public:
    CBrowserSecurityData(const int &panel, const int &secure);
    ~CBrowserSecurityData();

private:
    int m_0[2];
};

class CBrowserUrlData {
public:
    CBrowserUrlData(const int &panel, const CHBString &url);
    ~CBrowserUrlData();

private:
    int m_0[2];
};

class CBrowserTitleData {
public:
    CBrowserTitleData(const int &panel, const CHBString &title);
    ~CBrowserTitleData();

private:
    int m_0[2];
};

class CBrowserUpdateData {
public:
    CBrowserUpdateData(const int &panel, const int &state);
    ~CBrowserUpdateData();

private:
    int m_0[2];
};

void postEvent(const CBrowserSetLocationData &data) __asm__("FUN_083b5bf8");
void postEvent(const CBrowserLoginDialogData &data) __asm__("FUN_083b5d54");
void postEvent(const CBrowserCertificateDialogData &data) __asm__("FUN_083b5eb8");
void postEvent(const CBrowserAlertData &data) __asm__("FUN_083b5ffc");
void postEvent(const CBrowserConfirmDialogData &data) __asm__("FUN_083b6158");
void postEvent(const CBrowserPromptDialogData &data) __asm__("FUN_083b62ac");
void postEvent(const CBrowserHttpStatusData &data) __asm__("FUN_083b5a4c");
void postEvent(const CBrowserWindowClosedData &data) __asm__("FUN_083b55fc");
void postEvent(const CBrowserFocusableData &data) __asm__("FUN_083b5260");
void postEvent(const CBrowserSecurityData &data) __asm__("FUN_083b5348");
void postEvent(const CBrowserUrlData &data) __asm__("FUN_083b5770");
void postEvent(const CBrowserTitleData &data) __asm__("FUN_083b591c");
void postEvent(const CBrowserUpdateData &data) __asm__("FUN_083b5430");
void *copyMemory(void *target, const void *source, unsigned size) __asm__("memcpy");
char *allocateMemory(unsigned size) __asm__("FUN_0805e5e0");
void freeMemory(void *memory) __asm__("FUN_0805e7a0");
CPageText *lockPageText(void *text) __asm__("FUN_08b03e80");
void unlockPageText(void *text) __asm__("FUN_08b03ea8");
const char *lockText(void *text) __asm__("FUN_08b03f08");
void unlockText(void *text) __asm__("FUN_08b03f30");
int windowIndex(void *window, CBrowserPane *pane) __asm__("FUN_08a02088");
void getLocation(int panel, char *text, int *size) __asm__("FUN_08a02808");
void getTitle(int panel, char *text, int *size) __asm__("FUN_08a0272c");
int hasFocusTarget(int panel) __asm__("FUN_08a0e2f0");
int httpStatus(int panel) __asm__("FUN_08a11b80");
int getSource(void *browser, CBrowserPane *pane, int window, char *text) __asm__("FUN_08a430f8");
int addHttpHeader(CBrowserContentRequest *request, const char *name, int nameSize, const char *value, int valueSize)
    __asm__("FUN_08a6dbd8");
int certificateCount(void *certificates) __asm__("FUN_08a5ec18");
int certificateSize(void *certificates, int index) __asm__("FUN_08a0dfb0");
int beginDecode(void *certificates, int index, CBrowserCertificate **certificate) __asm__("FUN_08a5f320");
void endDecode(void *certificates, CBrowserCertificate *certificate) __asm__("FUN_08a5f46c");
int beginPeekName(CBrowserCertificateName *name, int type) __asm__("FUN_08a5e46c");
int peekName(CBrowserCertificateName *name, const char **text) __asm__("FUN_08a5e57c");
void endPeekName(CBrowserCertificateName *name) __asm__("FUN_08a5e5c0");
int serialNumber(CBrowserCertificate *certificate, const char **text) __asm__("FUN_08a5e8b8");
void toDate(const CBrowserCertificateTime *time, CBrowserCertificateDate *date) __asm__("FUN_08a69b88");

#define HB_CHECK(pointer) ((pointer) ? true : (hbAssertFailed(184, s_file), false))

int CHBEZUIObserver::preCallback(CBrowserRequest *request, CBrowserReply *reply)
{
    if (!HB_CHECK(request) || !HB_CHECK(reply) || !HB_CHECK(m_front))
        return 1;
    int result = 1;
    switch (request->m_type) {
    case 3: {
        CHBTrace trace(&traceWarning);
        trace.info(s_cookieDialog);
        break;
    }
    case 26: {
        CHBTrace trace(&traceWarning);
        trace.info(s_streamState);
        break;
    }
    case 32: {
        {
            CHBTrace trace(&traceWarning);
            trace.info(s_contentError, request->m_error, request->m_status);
        }
        sendError(m_front->m_panel, request->m_error);
        m_httpStatus = request->m_status;
        break;
    }
    case 27: {
        int panel = windowIndex(m_front->window(), request->m_pane);
        CHBTrace trace(&traceWarning);
        trace.info(s_contentState, contentStateName(request->m_location.m_contentState),
                   request->m_location.m_contentState, panel);
        int state;
        switch (request->m_location.m_contentState) {
        case 1:
            state = 1;
            goto changed;
        case 4:
            state = 3;
            goto changed;
        case 2:
            m_locationRequested = 0;
            m_isSecure = 1;
            trace.info(s_secure);
            break;
        case 6:
            state = 2;
            goto changed;
        case 7:
            if (m_locationRequested) {
                m_locationRequested = 0;
                m_isSecure = 0;
                trace.info(s_notSecure);
            }
            break;
        case 3:
            if (m_locationRequested) {
                m_locationRequested = 0;
                m_isSecure = 0;
                trace.info(s_noSecureConnection);
            }
            break;
        changed:
            postEvent(CBrowserUpdateData(panel, state));
            break;
        }
        break;
    }
    case 28: {
        int panel = windowIndex(m_front->window(), request->m_pane);
        {
            CHBTrace trace(&traceState);
            int state = request->m_state;
            trace.info(s_paneState, paneStateName(state), state, panel);
        }
        if (request->m_state == 1 && request->m_status == request->m_pane->m_window) {
            if (!m_locationSent) {
                int size = 0;
                getLocation(m_front->m_panel, 0, &size);
                if (size) {
                    char *url = allocateMemory(size + 1);
                    CHBTrace trace(&traceWarning);
                    if (url) {
                        int current = m_front->m_panel;
                        getLocation(m_front->m_panel, url, &size);
                        CHBString text(url);
                        CBrowserUrlData data(current, text);
                        postEvent(data);
                        freeMemory(url);
                        trace.info(s_changedUrl, text.c_str());
                    } else
                        trace.error(s_noUrlMemory);
                }
            }
            int changed = windowIndex(m_front->window(), request->m_pane);
            if (!(*m_handlers)[changed])
                hbAssertFailed(329, s_file);
            else
                (*m_handlers)[changed]->changeDocument();
            m_titlePending = 1;
            m_focusPending = 1;
        }
        break;
    }
    case 31:
        if (m_focusPending && ((CBrowserFrame *)request->m_pane->m_window)->m_document
            && hasFocusTarget(windowIndex(m_front->window(), request->m_pane))) {
            int focusable = 1;
            int panel = m_front->m_panel;
            m_focusPending = 0;
            CBrowserFocusableData data(panel, focusable);
            postEvent(data);
        }
        if (m_titlePending) {
            CHBTrace trace(&traceWarning);
            int size = 0;
            int panel = m_front->m_panel;
            getTitle(m_front->m_panel, 0, &size);
            if (size) {
                char *title = allocateMemory(size + 1);
                if (title) {
                    getTitle(m_front->m_panel, title, &size);
                    CHBString text(title);
                    CBrowserTitleData data(panel, text);
                    postEvent(data);
                    trace.info(s_title, text.c_str());
                    freeMemory(title);
                    m_titlePending = 0;
                } else
                    trace.error(s_noTitleMemory);
            }
        }
        break;
    case 29: {
        int panel = windowIndex(m_front->window(), request->m_pane);
        int window = panel;
        {
            CHBTrace trace(&traceWarning);
            int state = request->m_status;
            trace.info(s_windowState, windowStateName(state), state, window);
        }
        if (request->m_status == 2) {
            if (m_locationRequested)
                m_locationRequested = 0;
            {
                CBrowserHttpStatus status;
                status.m_panel = window;
                status.m_code = 0;
                if (m_httpStatus) {
                    status.m_code = m_httpStatus;
                    m_httpStatus = 0;
                } else
                    status.m_code = httpStatus(panel);
                if (status.m_code) {
                    CBrowserHttpStatusData data(status);
                    postEvent(data);
                    if (status.m_code != 200) {
                        CHBTrace trace(&traceWarning);
                        trace.info(s_httpStatus, status.m_code, status.m_panel);
                    }
                } else {
                    CHBTrace trace(&traceWarning);
                    trace.info(s_noHttpStatus, status.m_code, status.m_panel);
                }
            }
            if (!(*m_handlers)[window])
                hbAssertFailed(474, s_file);
            else
                (*m_handlers)[window]->finish();
            {
                int state = 0;
                CBrowserUpdateData data(window, state);
                postEvent(data);
            }
            if (m_focusPending) {
                int focusable = 0;
                if (((CBrowserFrame *)request->m_pane->m_window)->m_document && hasFocusTarget(panel))
                    focusable = 1;
                m_focusPending = 0;
                CBrowserFocusableData data(window, focusable);
                postEvent(data);
            }
            {
                CBrowserPane *current = m_front->pane(m_front->m_panel);
                int secure = 0;
                if (current->m_window && ((CBrowserFrame *)current->m_window)->m_secure)
                    secure = 1;
                CBrowserSecurityData data(window, secure);
                postEvent(data);
            }
            if (((CBrowserFrame *)request->m_pane->m_window)->m_document)
                checkFocus(panel, 1);
            {
                CHBTrace trace(&traceSource);
                if (trace.isEnabled(8)) {
                    if (!m_sourceLog) {
                        m_sourceLog = new CHBBrFileLogging(CHBString(s_sourceLog));
                        trace.info(s_logCreated);
                    }
                    char *url = 0;
                    int size;
                    getLocation(m_front->m_panel, 0, &size);
                    if (size) {
                        url = allocateMemory(size + 1);
                        if (url)
                            getLocation(m_front->m_panel, url, &size);
                    }
                    CBrowserPane *pane = m_front->pane(m_front->m_panel);
                    int frame = m_front->pane(m_front->m_panel)->m_window;
                    int count = getSource(m_front->browser(), pane, frame, 0);
                    char *source = allocateMemory(count + 1);
                    if (source) {
                        count = getSource(m_front->browser(), pane, frame, source);
                        if (count > 0 && m_sourceLog) {
                            m_sourceLog->write(s_readStart, 54, true);
                            if ((size > 0) & (url != 0)) {
                                char newline[2];
                                __builtin_memcpy(newline, &newlineText, sizeof(newline));
                                m_sourceLog->write(url, size, false);
                                m_sourceLog->write(newline, sizeof(newline), false);
                            }
                            m_sourceLog->write(source, count + 1, false);
                            m_sourceLog->write(s_readEnd, 11, false);
                        }
                        freeMemory(source);
                    }
                    if (url)
                        freeMemory(url);
                }
            }
            m_loaded = 1;
        } else if (request->m_status == 0) {
            {
                int state = 4;
                CBrowserUpdateData data(window, state);
                postEvent(data);
            }
            if (!(*m_handlers)[window])
                hbAssertFailed(595, s_file);
            else
                (*m_handlers)[window]->close();
            m_focusSent = 0;
        }
        break;
    }
    case 30: {
        CHBTrace trace(&traceWarning);
        int state = request->m_state;
        trace.info(s_framesetState, frameStateName(state), state);
        break;
    }
    case 0: {
        CHBTrace trace(&traceWarning);
        if (m_headers.count() > 0) {
            CBrowserContentRequest content;
            void *target = &request->m_text;
            copyMemory(&content, target, sizeof(content));
            for (int i = 0; i < m_headers.count(); i++) {
                trace.info(s_contentRequest, i, m_headers.name(i).c_str(), m_headers.value(i).c_str());
                if (!addHttpHeader(&content, m_headers.name(i).c_str(), m_headers.name(i).length(),
                                   m_headers.value(i).c_str(), m_headers.value(i).length()))
                    trace.warning(s_addHeaderFailed);
            }
            copyMemory(target, &content, sizeof(content));
        }
        {
            void *text = request->m_location.m_url;
            CHBString url;
            if (text) {
                url = CHBString(lockPageText(text)->m_text);
                unlockPageText(text);
            }
            int panel = m_front->m_panel;
            trace.info(s_setLocation, url.c_str(), panel);
            CBrowserSetLocationData data(panel, url);
            postEvent(data);
        }
        m_locationSent = 0;
        break;
    }
    case 1: {
        CHBTrace trace(&traceWarning);
        int kind = request->m_kind;
        bool inclusion = kind == 1 || kind == 16;
        if (inclusion) {
            if (request->m_location.m_secondLabel) {
                trace.info(s_skippedInclusion, lockPageText(request->m_location.m_secondLabel)->m_text);
                unlockPageText(request->m_location.m_secondLabel);
            }
            reply->m_confirm = 0;
        }
        break;
    }
    case 7: {
        CHBTrace trace(&traceWarning);
        trace.info(s_authentication);
        CHBString title(s_empty);
        CHBString user(s_empty);
        CHBString password(s_empty);
        CHBString proxy;
        CHBString challenge;
        CHBString scheme;
        CHBString url;
        copyMemory(&m_reply, reply, sizeof(CBrowserReply));
        copyMemory(&m_request, request, sizeof(CBrowserRequest));
        if (request->m_location.m_url) {
            user = CHBString(lockText(request->m_location.m_url));
            unlockText(request->m_location.m_url);
        }
        if (request->m_password) {
            password = CHBString(lockText(request->m_password));
            unlockText(request->m_password);
        }
        if (request->m_location.m_label) {
            challenge = CHBString(lockText(request->m_location.m_label));
            unlockText(request->m_location.m_label);
        }
        if (request->m_location.m_secondLabel) {
            scheme = CHBString(lockText(request->m_location.m_secondLabel));
            unlockText(request->m_location.m_secondLabel);
        }
        if (request->m_page) {
            url = CHBString(lockPageText(request->m_page)->m_text);
            unlockPageText(request->m_page);
        }
        if (request->m_proxy) {
            proxy = CHBString(lockPageText(request->m_proxy)->m_text);
            unlockPageText(request->m_proxy);
        }
        m_replyKind = 7;
        trace.info(s_login, proxy.c_str(), url.c_str(), challenge.c_str(), m_request.m_proxyPort);
        int panel = m_front->m_panel;
        clearMemory(request, 0, sizeof(CBrowserRequest));
        CBrowserLoginDialogData data(panel, title, user, password);
        postEvent(data);
        result = 2;
        break;
    }
    case 8: {
        CHBTrace trace(&traceWarning);
        trace.info(s_certificateDialog);
        unsigned errors = 0;
        if (request->m_certificateErrors & 0xff000000) {
            if ((request->m_certificateErrors >> 25) & 1) {
                trace.info(s_cannotDecode);
                errors |= 1;
            }
            if ((request->m_certificateErrors >> 27) & 1) {
                trace.info(s_cannotVerify);
                errors |= 2;
            }
            if ((request->m_certificateErrors >> 29) & 1) {
                trace.info(s_unknownAlgorithm);
                errors |= 4;
            }
            if ((request->m_certificateErrors >> 30) & 1) {
                trace.info(s_invalidChain);
                errors |= 8;
            }
            if ((request->m_certificateErrors >> 28) & 1) {
                trace.info(s_untrusted);
                errors |= 16;
            }
        } else {
            if ((request->m_certificateErrors >> 16) & 1) {
                trace.info(s_basicConstraints);
                errors |= 32;
            }
            if ((request->m_certificateErrors >> 17) & 1) {
                trace.info(s_incorrectUsage);
                errors |= 64;
            }
            if ((request->m_certificateErrors >> 19) & 1) {
                trace.info(s_unsupportedExtension);
                errors |= 128;
            }
            if ((request->m_certificateErrors >> 8) & 1) {
                trace.info(s_noRevocationList);
                errors |= 256;
            }
            if ((request->m_certificateErrors >> 9) & 1) {
                trace.info(s_revoked);
                errors |= 512;
            }
            if (request->m_certificateErrors & 1) {
                trace.info(s_noIssuer);
                errors |= 1024;
            }
            if ((request->m_certificateErrors >> 1) & 1) {
                trace.info(s_wrongHost);
                errors |= 2048;
            }
            if ((request->m_certificateErrors >> 2) & 1) {
                trace.info(s_expired);
                errors |= 4096;
            }
            if ((request->m_certificateErrors >> 3) & 1) {
                trace.info(s_rootExpired);
                errors |= 8192;
            }
        }
        if (errors) {
            int count = certificateCount(request->m_certificates);
            trace.info(s_certificateErrors, errors, count);
            CHBString name;
            CHBString subject;
            CHBString issuer;
            CHBString serial;
            for (int i = 0; i < count; i++) {
                int size = certificateSize(request->m_certificates, i);
                if (size > 0) {
                    CBrowserCertificate *certificate;
                    int error = beginDecode(request->m_certificates, i, &certificate);
                    if (error) {
                        CHBString text;
                        switch (error) {
                        case 0x1000000:
                            text = s_noMemory;
                            break;
                        case 0x2000000:
                            text = s_decodingFailed;
                            break;
                        case 0x4000000:
                            text = s_databaseError;
                            break;
                        default:
                            text = s_unknownError;
                            break;
                        }
                        trace.warning(s_beginDecodeError, text.c_str());
                    } else {
                        const char *data = certificate->m_label ? certificate->m_label->m_text : 0;
                        name = CHBString(data);
                        if (!beginPeekName(&certificate->m_issuer, 6))
                            trace.info(s_issuerFailed);
                        int length = peekName(&certificate->m_issuer, &data);
                        endPeekName(&certificate->m_issuer);
                        issuer = CHBString(data, length);
                        if (!beginPeekName(&certificate->m_subject, 6))
                            trace.info(s_subjectFailed);
                        int subjectLength = peekName(&certificate->m_subject, &data);
                        endPeekName(&certificate->m_subject);
                        subject = CHBString(data, subjectLength);
                        length = serialNumber(certificate, &data);
                        CBrowserHexDigits digits = hexDigits;
                        char text[1024];
                        int j;
                        int position;
                        for (j = 0, position = 0; j < length; j++) {
                            text[position++] = digits.m_digits[(unsigned char)data[j] >> 4];
                            text[position++] = digits.m_digits[data[j] & 15];
                            text[position++] = ':';
                        }
                        if (position)
                            text[position - 1] = 0;
                        else
                            text[0] = 0;
                        serial = CHBString(text);
                        trace.info(s_certificate, i, size, name.c_str(), issuer.c_str(), subject.c_str(),
                                   serial.c_str());
                        CBrowserCertificateTime start = certificate->m_start;
                        CBrowserCertificateDate startDate;
                        toDate(&start, &startDate);
                        CBrowserCertificateTime end = certificate->m_end;
                        CBrowserCertificateDate endDate;
                        toDate(&end, &endDate);
                        trace.info(s_validity, startDate.m_year, startDate.m_month + 1, startDate.m_day,
                                   start.m_low, endDate.m_year, endDate.m_month + 1, endDate.m_day, end.m_low);
                        endDecode(request->m_certificates, certificate);
                    }
                } else
                    trace.info(s_noCertificate, i, size);
            }
            int panel = m_front->m_panel;
            copyMemory(&m_reply, reply, sizeof(CBrowserReply));
            copyMemory(&m_request, request, sizeof(CBrowserRequest));
            m_replyKind = 8;
            clearMemory(request, 0, sizeof(CBrowserRequest));
            CBrowserCertificateDialogData data(panel, errors, subject, issuer, serial);
            postEvent(data);
            result = 2;
        } else {
            trace.info(s_errorCode, 0);
            reply->m_confirm = 1;
        }
        break;
    }
    case 11: {
        CHBTrace trace(&traceWarning);
        CHBString text;
        if (request->m_text) {
            text = CHBString(lockText(request->m_text));
            unlockText(request->m_text);
        } else
            text = CHBString(s_defaultAlert);
        trace.info(s_alert, text.c_str());
        int panel = m_front->m_panel;
        CBrowserAlertData data(panel, text);
        postEvent(data);
        m_front->suspend();
        break;
    }
    case 12: {
        CHBTrace trace(&traceWarning);
        CHBString text(s_empty);
        CHBString label(s_empty);
        CHBString secondLabel(s_empty);
        copyMemory(&m_reply, reply, sizeof(CBrowserReply));
        copyMemory(&m_request, request, sizeof(CBrowserRequest));
        if (request->m_text) {
            text = CHBString(lockText(request->m_text));
            unlockText(request->m_text);
        }
        if (request->m_location.m_label) {
            label = CHBString(lockText(request->m_location.m_label));
            unlockText(request->m_location.m_label);
        }
        if (request->m_location.m_secondLabel) {
            secondLabel = CHBString(lockText(request->m_location.m_secondLabel));
            unlockText(request->m_location.m_secondLabel);
        }
        m_replyKind = 12;
        trace.info(s_confirm, text.c_str(), label.c_str(), secondLabel.c_str());
        int panel = m_front->m_panel;
        clearMemory(request, 0, sizeof(CBrowserRequest));
        CBrowserConfirmDialogData data(panel, text, label, secondLabel);
        postEvent(data);
        result = 2;
        break;
    }
    case 13: {
        const char *locked = 0;
        CHBTrace trace(&traceWarning);
        CHBString text(s_empty);
        CHBString value(s_empty);
        copyMemory(&m_request, request, sizeof(CBrowserRequest));
        m_request.m_text = 0;
        m_request.m_location.m_label = 0;
        if (request->m_text) {
            locked = lockText(request->m_text);
            text = CHBString(locked);
            unlockText(request->m_text);
        }
        if (request->m_location.m_label) {
            locked = lockText(request->m_location.m_label);
            value = CHBString(locked);
            unlockText(request->m_location.m_label);
        }
        copyMemory(&m_reply, reply, sizeof(CBrowserReply));
        m_replyKind = 13;
        trace.info(s_prompt, text.c_str(), value.c_str());
        int panel = m_front->m_panel;
        clearMemory(request, 0, sizeof(CBrowserRequest));
        CBrowserPromptDialogData data(panel, text, value, false);
        postEvent(data);
        result = 2;
        break;
    }
    case 19: {
        CHBTrace trace(&traceWarning);
        trace.info(s_closeWindow);
        int panel = m_front->m_panel;
        m_front->closePanel(m_front->m_panel);
        CBrowserWindowClosedData data(panel);
        postEvent(data);
        break;
    }
    case 16:
        reply->m_confirm = 1;
        break;
    case 17: {
        const char *locked = 0;
        CHBTrace trace(&traceWarning);
        CHBString text(s_empty);
        CHBString value(s_empty);
        copyMemory(&m_request, request, sizeof(CBrowserRequest));
        m_request.m_prompt = 0;
        m_request.m_url = 0;
        if (request->m_prompt) {
            locked = lockText(request->m_prompt);
            text = CHBString(locked);
            unlockText(request->m_prompt);
        }
        if (request->m_url) {
            locked = lockText(request->m_url);
            value = CHBString(locked);
            unlockText(request->m_url);
        }
        copyMemory(&m_reply, reply, sizeof(CBrowserReply));
        m_replyKind = 17;
        trace.info(s_wmlPrompt, text.c_str(), value.c_str());
        int panel = m_front->m_panel;
        clearMemory(request, 0, sizeof(CBrowserRequest));
        CBrowserPromptDialogData data(panel, text, value, true);
        postEvent(data);
        result = 2;
        break;
    }
    }
    return result;
}
