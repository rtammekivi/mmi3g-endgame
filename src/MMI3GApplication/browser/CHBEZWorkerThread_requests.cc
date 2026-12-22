/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CBrowserErrorDataC1ERKii=0x083a54fc _ZN17CBrowserErrorDataD1Ev=0x083a5510 _ZN18CBrowserSearchDataC1Ei=0x083a4318 _ZN18CBrowserSearchDataD1Ev=0x083a4328 _ZN21CBrowserAddCookieDataC1Ei=0x083a5eb8 _ZN21CBrowserAddCookieDataD1Ev=0x083a5ec8 _ZN23CBrowserCertificateDataC1Ei=0x083a43d4 _ZN23CBrowserCertificateDataD1Ev=0x083a43e4 _ZN24CBrowserConfigureEfiDataC1ERKi=0x083a56ac _ZN24CBrowserConfigureEfiDataD1Ev=0x083a56be _ZN24CBrowserDeleteCookieDataC1ERKi=0x083a592c _ZN24CBrowserDeleteCookieDataD1Ev=0x083a593e _ZN24CBrowserModifyCookieDataC1ERKi=0x083a4ab4 _ZN24CBrowserModifyCookieDataD1Ev=0x083a4ac6 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094ece74");
extern const char s_found[] __asm__("s_094ed908");
extern const char s_notFound[] __asm__("s_094ed910");
extern const char s_search[] __asm__("s_094ed91c");
extern const char s_certOpenFailed[] __asm__("s_094ed970");
extern const char s_certDeleted[] __asm__("s_094ed9b0");
extern const char s_certFailed[] __asm__("s_094ed9e4");
extern const char s_certCount[] __asm__("s_094eda2c");
extern const char s_certClosed[] __asm__("s_094eda60");
extern const char s_oldCookie[] __asm__("s_094edd18");
extern const char s_newCookie[] __asm__("s_094edd54");
extern const char s_deleteCookie[] __asm__("s_094edd98");
extern const char s_cookiesDeleted[] __asm__("s_094eddcc");
extern const char s_addCookie[] __asm__("s_094edde4");
extern const char s_unknown[] __asm__("s_094ede14");
extern const char s_success[] __asm__("s_094ede1c");
extern const char s_fail[] __asm__("s_094ede30");
extern const char s_invalid[] __asm__("s_094ede40");
extern const char s_cookieResponse[] __asm__("s_094ede54");
extern const char s_configureEfi[] __asm__("s_094ede8c");

class CBrowserErrorData {
public:
    CBrowserErrorData(const int &code, int detail);
    ~CBrowserErrorData();

private:
    int m_0[2];
};

class CBrowserSearchData {
public:
    CBrowserSearchData(int found);
    ~CBrowserSearchData();

private:
    int m_0[1];
};

class CBrowserCertificateData {
public:
    CBrowserCertificateData(int result);
    ~CBrowserCertificateData();

private:
    int m_0[1];
};

class CBrowserModifyCookieData {
public:
    CBrowserModifyCookieData(const int &result);
    ~CBrowserModifyCookieData();

private:
    int m_0[1];
};

class CBrowserDeleteCookieData {
public:
    CBrowserDeleteCookieData(const int &result);
    ~CBrowserDeleteCookieData();

private:
    int m_0[1];
};

class CBrowserAddCookieData {
public:
    CBrowserAddCookieData(int result);
    ~CBrowserAddCookieData();

private:
    int m_0[1];
};

class CBrowserConfigureEfiData {
public:
    CBrowserConfigureEfiData(const int &result);
    ~CBrowserConfigureEfiData();

private:
    int m_0[1];
};

void postEvent(const CBrowserErrorData &data) __asm__("FUN_083af190");
void postEvent(const CBrowserSearchData &data) __asm__("FUN_083af26c");
void postEvent(const CBrowserCertificateData &data) __asm__("FUN_083af470");
void postEvent(const CBrowserModifyCookieData &data) __asm__("FUN_083afbdc");
void postEvent(const CBrowserDeleteCookieData &data) __asm__("FUN_083afea8");
void postEvent(const CBrowserAddCookieData &data) __asm__("FUN_083b00cc");
void postEvent(const CBrowserConfigureEfiData &data) __asm__("FUN_083b0334");

int openCertificates(void *browser, int *database) __asm__("FUN_08a444b8");
void closeCertificates(void *browser, int database) __asm__("FUN_08a444e4");
int certificateCount(int database) __asm__("FUN_08a5ec18");
int deleteCertificate(int database, int index) __asm__("FUN_08a5f7fc");
int modifyCookie(void *browser, const char *parameter, const char *domain, const char *path, const char *newParameter,
                 const char *newValue, const char *newDomain, const char *newPath, int flags) __asm__("FUN_08a0e078");
int addCookie(void *browser, int url, const char *cookie, int size) __asm__("FUN_08a0e05c");
int parseUrl(const char *url) __asm__("FUN_08aeea14");
void efiCallback() __asm__("FUN_083b274c");

void CHBEZWorkerThread::processSearch(const CBrowserSearchMsg *msg)
{
    CHBTrace trace(&traceMessage);
    if (!m_front) {
        hbAssertFailed(2188, s_file);
        postEvent(CBrowserErrorData(0x8000000e, 0));
    }
    selectPanel(msg->m_panel);
    CHBString text = msg->text();
    int found = m_front->search(text.c_str(), text.size(), msg->m_options);
    trace.info(s_search, text.c_str(), text.size(), msg->m_options, found ? s_found : s_notFound);
    postEvent(CBrowserSearchData(found != 0));
}

void CHBEZWorkerThread::processRemoveCertificates(const CBrowserMsg *msg)
{
    CHBTrace trace(&traceMessage);
    if (!m_front) {
        hbAssertFailed(1915, s_file);
        postEvent(CBrowserErrorData(0x8000000c, 0));
        return;
    }
    int database;
    int error = openCertificates(m_front->browser(), &database);
    if (error) {
        trace.warning(s_certOpenFailed, error);
        postEvent(CBrowserCertificateData(-1));
        return;
    }
    int deleted = 0;
    int count = certificateCount(database);
    for (int i = 0; i < count; i++) {
        if (deleteCertificate(database, i)) {
            trace.info(s_certDeleted, i);
            deleted++;
        } else
            trace.warning(s_certFailed, i);
    }
    if (count != deleted)
        deleted = -2;
    else {
        m_certificateCount = 0;
        trace.info(s_certCount, m_certificateCount);
    }
    closeCertificates(m_front->browser(), database);
    trace.info(s_certClosed);
    postEvent(CBrowserCertificateData(deleted));
}

void CHBEZWorkerThread::processModifyCookie(const CBrowserModifyCookieMsg *msg)
{
    CHBTrace trace(&traceMessage);
    if (m_front) {
        CHBString oldParameter = msg->oldParameter();
        CHBString oldPath = msg->oldPath();
        CHBString oldDomain = msg->oldDomain();
        CHBString newParameter = msg->newParameter();
        CHBString newPath = msg->newPath();
        CHBString newDomain = msg->newDomain();
        CHBString newValue = msg->newValue();
        trace.info(s_oldCookie, oldParameter.c_str(), oldPath.c_str(), oldDomain.c_str());
        trace.info(s_newCookie, newParameter.c_str(), newPath.c_str(), newDomain.c_str(), newValue.c_str());
        int result = modifyCookie(m_front->browser(), oldParameter.c_str(), oldDomain.c_str(), oldPath.c_str(),
                                  newParameter.c_str(), newValue.c_str(), newDomain.c_str(), newPath.c_str(), 0);
        postEvent(CBrowserModifyCookieData(result != 0));
    } else {
        hbAssertFailed(1650, s_file);
        postEvent(CBrowserErrorData(0x80000009, 0));
    }
}

void CHBEZWorkerThread::processDeleteCookie(const CBrowserDeleteCookieMsg *msg)
{
    CHBTrace trace(&traceMessage);
    if (m_front) {
        CHBString parameter = msg->parameter();
        CHBString path = msg->path();
        CHBString domain = msg->domain();
        trace.info(s_deleteCookie, parameter.c_str(), path.c_str(), domain.c_str());
        int count = m_front->deleteCookies(parameter.c_str(), 0, domain.c_str(), path.c_str());
        int deleted = count > 0;
        trace.info(s_cookiesDeleted, count);
        postEvent(CBrowserDeleteCookieData(deleted));
    } else {
        hbAssertFailed(1613, s_file);
        postEvent(CBrowserErrorData(0x8000000a, 0));
    }
}

void CHBEZWorkerThread::processAddCookie(const CBrowserAddCookieMsg *msg)
{
    CHBTrace trace(&traceMessage);
    if (!m_front) {
        hbAssertFailed(1568, s_file);
        return;
    }
    CHBString cookie = msg->cookie();
    CHBString url = msg->url();
    int parsed = parseUrl(msg->url().c_str());
    trace.info(s_addCookie, url.c_str(), cookie.c_str());
    int code = addCookie(m_front->browser(), parsed, cookie.c_str(), cookie.size());
    int response = 1;
    CHBString name(s_unknown);
    switch (code) {
    case 0:
        response = 2;
        name = s_success;
        break;
    case -6:
        name = s_fail;
        break;
    case -8:
        response = 0;
        name = s_invalid;
        break;
    }
    trace.info(s_cookieResponse, name.c_str(), code);
    postEvent(CBrowserAddCookieData(response));
}

void CHBEZWorkerThread::processConfigureEfi(const CBrowserConfigureEfiMsg *msg)
{
    CHBTrace trace(&traceSpeller);
    trace.info(s_configureEfi);
    if (!m_front) {
        hbAssertFailed(1538, s_file);
        return;
    }
    int result = 0;
    switch (msg->m_command) {
    case 0:
        result = m_front->addEfi(m_front, efiCallback, msg->name().c_str()) != 0;
        break;
    case 1:
        m_front->removeEfi(msg->name().c_str());
        result = 1;
        break;
    }
    postEvent(CBrowserConfigureEfiData(result));
}
