/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

extern const char s_database[] __asm__("s_09502c18");

struct CBrowseApi {
    int browseStart(const CHBString &database, unsigned long long msid) __asm__("FUN_08f99ecc");
    int browseEnd() __asm__("FUN_08f99dec");
    int browseGetCapabilities(unsigned long long *capabilities) __asm__("FUN_08f99cf8");
    int browseEnter(unsigned long long bid) __asm__("FUN_08f99bf8");
    int browseEnterPath(const CHBString &path, unsigned long long *bid) __asm__("FUN_08f99ae8");
    int browseBack(unsigned long long *bid) __asm__("FUN_08f999f4");
    int browseGetBid(unsigned long long *bid) __asm__("FUN_08f99900");
    int connected() const { return m_connection; }

    char m_pad0[16];
    int m_connection;
};

struct CBrowseResponder {
    void setAllInvalid() __asm__("FUN_0845e3f4");
    void updateMediaStoreId(const unsigned long long &msid) __asm__("FUN_083f5f5c");
    void updateCurrentBrowseId(const unsigned long long &bid) __asm__("FUN_083f5fc4");
    void updateCapabilities(const int &capabilities) __asm__("FUN_083f602c");
    void mediaStoreIdInvalid() __asm__("FUN_083f6088");
    void currentBrowseIdInvalid() __asm__("FUN_083f60e4");
    void notifyError(const int &type, const int &reason, const unsigned long long &data) __asm__("FUN_083f6140");

    char m_data[148];
};

class CGMmeBrowseRequests {
public:
    void onConnection(int connected) __asm__("FUN_083f5678");
    void start(const unsigned long long &msid) __asm__("FUN_083f5708");
    void end() __asm__("FUN_083f58d8");
    void enter(const unsigned long long &bid) __asm__("FUN_083f59a8");
    void enterPath(const CHBString &path) __asm__("FUN_083f5a9c");
    void back() __asm__("FUN_083f5b94");
    void checkError(int err) __asm__("FUN_083ff8e8");

private:
    char m_pad0[8];
    CBrowseApi *m_api;
    CBrowseResponder m_responder;
    unsigned long long m_msid;
};

void CGMmeBrowseRequests::onConnection(int connected)
{
    if (!connected) {
        m_responder.setAllInvalid();
        m_msid = 0;
    }
}

void CGMmeBrowseRequests::start(const unsigned long long &msid)
{
    if (m_api->connected()) {
        if (msid != 0) {
            if (msid != m_msid) {
                if (m_msid != 0)
                    checkError(m_api->browseEnd());
                int err = m_api->browseStart(CHBString(s_database), msid);
                if (err == 0) {
                    m_msid = msid;
                    m_responder.updateMediaStoreId(m_msid);
                    unsigned long long capabilities = 0;
                    err = m_api->browseGetCapabilities(&capabilities);
                    if (err == 0)
                        m_responder.updateCapabilities((int)capabilities);
                    else
                        checkError(err);
                    unsigned long long bid = 0;
                    err = m_api->browseGetBid(&bid);
                    if (err == 0)
                        m_responder.updateCurrentBrowseId(bid);
                    else
                        checkError(err);
                } else {
                    checkError(err);
                    m_responder.notifyError(2, 0, 0ULL);
                    m_msid = 0;
                    m_responder.mediaStoreIdInvalid();
                    m_responder.currentBrowseIdInvalid();
                    m_responder.updateCapabilities(0);
                }
            }
        } else {
            m_responder.notifyError(2, 6, 0ULL);
        }
    } else {
        m_responder.notifyError(2, 1, 0ULL);
    }
}

void CGMmeBrowseRequests::end()
{
    if (m_api->connected()) {
        if (m_msid != 0) {
            int err = m_api->browseEnd();
            if (err != 0) {
                checkError(err);
                m_responder.notifyError(2, 0, 0ULL);
            }
            m_msid = 0;
            m_responder.mediaStoreIdInvalid();
            m_responder.currentBrowseIdInvalid();
            m_responder.updateCapabilities(0);
        }
    } else {
        m_responder.notifyError(2, 1, 0ULL);
    }
}

void CGMmeBrowseRequests::enter(const unsigned long long &bid)
{
    if (m_api->connected()) {
        if (m_msid != 0) {
            int err = m_api->browseEnter(bid);
            if (err == 0) {
                unsigned long long current = 0;
                err = m_api->browseGetBid(&current);
                if (err == 0)
                    m_responder.updateCurrentBrowseId(current);
                else
                    checkError(err);
            } else {
                checkError(err);
                m_responder.notifyError(2, 0, 0ULL);
            }
        } else {
            m_responder.notifyError(2, 4, 0ULL);
        }
    } else {
        m_responder.notifyError(2, 1, 0ULL);
    }
}

void CGMmeBrowseRequests::enterPath(const CHBString &path)
{
    if (m_api->connected()) {
        if (m_msid != 0) {
            unsigned long long bid;
            int err = m_api->browseEnterPath(path, &bid);
            if (err == 0) {
                unsigned long long current = 0;
                err = m_api->browseGetBid(&current);
                if (err == 0)
                    m_responder.updateCurrentBrowseId(current);
                else
                    checkError(err);
            } else {
                checkError(err);
                m_responder.notifyError(2, 0, 0ULL);
            }
        } else {
            m_responder.notifyError(2, 4, 0ULL);
        }
    } else {
        m_responder.notifyError(2, 1, 0ULL);
    }
}

void CGMmeBrowseRequests::back()
{
    if (m_api->connected()) {
        if (m_msid != 0) {
            unsigned long long bid = 0;
            int err = m_api->browseBack(&bid);
            if (err == 0) {
                if (bid != 0)
                    m_responder.updateCurrentBrowseId(bid);
                else
                    m_responder.notifyError(2, 6, 0ULL);
            } else {
                checkError(err);
                m_responder.notifyError(2, 0, 0ULL);
            }
        } else {
            m_responder.notifyError(2, 4, 0ULL);
        }
    } else {
        m_responder.notifyError(2, 1, 0ULL);
    }
}
