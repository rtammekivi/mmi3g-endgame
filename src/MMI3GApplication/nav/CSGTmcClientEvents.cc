/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"
#include "CHBStub.h"

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sWindowClientFile[] __asm__("s_093e64c4");
extern const char sDataClientFile[] __asm__("s_093e6868");
extern const char sCmdCtrlClientFile[] __asm__("s_093e6b2c");
extern const char sMapWindowClientFile[] __asm__("s_093e21a0");

enum { REQUEST_REJECTED = CHBStubMessage::RequestRejected, REQUEST_CANCELLED, VALID = 2 };

struct CHBClientEvent {
    int m_0[6];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
};

struct CTmcMessageDirectory {
    int m_0[4];
};

struct CTmcMessageRequests {
    int m_0[8];
};

struct CTmcCountryName {
    short m_code;
    CHBString m_name;
};

struct CTmcLocationTables {
    int m_0[5];
};

struct CSGTmcWindowProxy {
    int m_0[25];
    int m_firstState;
    int m_countState;
    int m_directoryState;
    int m_first;
    int m_count;
    CTmcMessageDirectory m_directory;
};

class CSGTmcWindowClientClientBase {
public:
    virtual ~CSGTmcWindowClientClientBase();
    virtual void handleEvent(const CHBClientEvent &event) __asm__("FUN_080eb84c");
    virtual void errorSetWindow(unsigned type);
    virtual void responseSetCount();
    virtual void responseSetWindowPane(int first, int count, const CTmcMessageDirectory &directory);
    virtual void errorSetWindowPane(unsigned type);
    virtual void responseSetDetails();
    virtual void errorSetCount(unsigned type);
    virtual void errorSetDetails(unsigned type);
    virtual void errorSendChanged(unsigned type);
    virtual void unexpectedMessage(unsigned id);

private:
    int m_4[4];
    CSGTmcWindowProxy *m_proxy;
    int m_sequence;
};

void CSGTmcWindowClientClientBase::handleEvent(const CHBClientEvent &event)
{
    if (!m_proxy) {
        hbAssertFailed(159, sWindowClientFile);
        return;
    }
    unsigned type = event.m_type;
    unsigned id = event.m_id;
    m_sequence = event.m_sequence;
    switch (type) {
    case REQUEST_REJECTED:
    case REQUEST_CANCELLED:
        switch (id) {
        case 0:
            errorSetWindow(type);
            break;
        case 4:
            errorSendChanged(type);
            break;
        case 3:
            errorSetDetails(type);
            break;
        case 2:
            errorSetCount(type);
            break;
        case 1:
            errorSetWindowPane(type);
            break;
        }
        break;
    case CHBStubMessage::Response:
    case CHBStubMessage::RequestError:
        switch (id) {
        case 0x80000001:
            if (type == CHBStubMessage::Response) {
                responseSetCount();
                return;
            }
            break;
        case 0x80000000:
            if (type == CHBStubMessage::Response) {
                int isComplete = 1;
                const int &first = m_proxy->m_first;
                int hasFirst = isComplete && m_proxy->m_firstState == VALID;
                int countState = m_proxy->m_countState;
                const int &count = m_proxy->m_count;
                int hasCount = 0;
                if (hasFirst) {
                    if (countState == VALID)
                        hasCount = 1;
                }
                int directoryState = m_proxy->m_directoryState;
                const CTmcMessageDirectory &directory = m_proxy->m_directory;
                if (hasCount) {
                    if (directoryState == VALID) {
                        responseSetWindowPane(first, count, directory);
                        return;
                    }
                }
            }
            break;
        case 0x80000002:
            if (type == CHBStubMessage::Response) {
                responseSetDetails();
                return;
            }
            break;
        }
        unexpectedMessage(id);
        break;
    }
}

struct CSGTmcDataProxy {
    int m_0[25];
    int m_version;
    int m_versionState;
    int m_requestsState;
    int m_errorState;
    int m_clientState;
    CTmcMessageRequests m_requests;
    int m_clientId;
    int m_error;
};

class CSGTmcDataClientClientBase {
public:
    virtual ~CSGTmcDataClientClientBase();
    virtual void handleEvent(const CHBClientEvent &event) __asm__("FUN_080ef5fc");
    virtual void onVersion(const int &version, const int &state);
    virtual void errorMemInit(unsigned type);
    virtual void errorRegister(unsigned type);
    virtual void responseGetDetails(const CTmcMessageRequests &requests, int clientId);
    virtual void errorUpdate(unsigned type);
    virtual void errorGetDetails(unsigned type);
    virtual void responseError(int error);
    virtual void errorSendError(unsigned type);
    virtual void unexpectedMessage(unsigned id);

private:
    int m_4[4];
    CSGTmcDataProxy *m_proxy;
    int m_sequence;
};

void CSGTmcDataClientClientBase::handleEvent(const CHBClientEvent &event)
{
    if (!m_proxy) {
        hbAssertFailed(160, sDataClientFile);
        return;
    }
    unsigned type = event.m_type;
    unsigned id = event.m_id;
    m_sequence = event.m_sequence;
    switch (type) {
    case CHBStubMessage::Attribute:
    case CHBStubMessage::AttributeError:
        if (id == 0xc0000000) {
            int state = m_proxy->m_versionState;
            onVersion(m_proxy->m_version, state);
        }
        break;
    case REQUEST_REJECTED:
    case REQUEST_CANCELLED:
        switch (id) {
        case 2:
            errorUpdate(type);
            break;
        case 1:
            errorRegister(type);
            break;
        case 0:
            errorMemInit(type);
            break;
        case 3:
            errorGetDetails(type);
            break;
        case 4:
            errorSendError(type);
            break;
        }
        break;
    case CHBStubMessage::Response:
    case CHBStubMessage::RequestError:
        switch (id) {
        case 0x80000000:
            if (type == CHBStubMessage::Response) {
                int isComplete = 1;
                const CTmcMessageRequests &requests = m_proxy->m_requests;
                int hasRequests = isComplete && m_proxy->m_requestsState == VALID;
                int clientState = m_proxy->m_clientState;
                const int &clientId = m_proxy->m_clientId;
                if (hasRequests) {
                    if (clientState == VALID) {
                        responseGetDetails(requests, clientId);
                        return;
                    }
                }
            }
            break;
        case 0x80000001:
            if (type == CHBStubMessage::Response) {
                int state = m_proxy->m_errorState;
                const int &error = m_proxy->m_error;
                if (state == VALID) {
                    responseError(error);
                    return;
                }
            }
            break;
        }
        unexpectedMessage(id);
        break;
    }
}

struct CSGTmcCmdCtrlProxy {
    int m_0[25];
    char m_isActive;
    CTmcCountryName m_country;
    int m_sourceCount;
    CTmcLocationTables m_locationTables;
    int m_136;
    int m_140;
    int m_144;
    int m_148;
    char m_152;
    int m_states[9];
    int m_errorState;
    int m_error;
};

class CSGTmcCmdCtrlClientBase {
public:
    virtual ~CSGTmcCmdCtrlClientBase();
    virtual void handleEvent(const CHBClientEvent &event) __asm__("FUN_080f1ae4");
    virtual void onActive(const char &isActive, const int &state);
    virtual void onCurrentCountry(const CTmcCountryName &country, const int &state);
    virtual void onSourceCount(const int &count, const int &state);
    virtual void onAvailableLocationTables(const CTmcLocationTables &tables, const int &state);
    virtual void on28(const int &value, const int &state);
    virtual void on32(const int &value, const int &state);
    virtual void on36(const int &value, const int &state);
    virtual void on40(const int &value, const int &state);
    virtual void on44(const char &value, const int &state);
    virtual void error48(unsigned type);
    virtual void error52(unsigned type);
    virtual void error56(unsigned type);
    virtual void response60(const int &error);
    virtual void error64(unsigned type);
    virtual void unexpectedMessage(unsigned id);

private:
    int m_4[4];
    CSGTmcCmdCtrlProxy *m_proxy;
    int m_sequence;
};

void CSGTmcCmdCtrlClientBase::handleEvent(const CHBClientEvent &event)
{
    if (!m_proxy) {
        hbAssertFailed(204, sCmdCtrlClientFile);
        return;
    }
    unsigned type = event.m_type;
    unsigned id = event.m_id;
    m_sequence = event.m_sequence;
    switch (type) {
    case CHBStubMessage::Attribute:
    case CHBStubMessage::AttributeError:
        int state;
        switch (id) {
        case 0xc0000000:
            state = m_proxy->m_states[0];
            onActive(m_proxy->m_isActive, state);
            break;
        case 0xc0000001:
            state = m_proxy->m_states[1];
            onCurrentCountry(m_proxy->m_country, state);
            break;
        case 0xc0000002:
            state = m_proxy->m_states[2];
            onSourceCount(m_proxy->m_sourceCount, state);
            break;
        case 0xc0000003:
            state = m_proxy->m_states[3];
            onAvailableLocationTables(m_proxy->m_locationTables, state);
            break;
        case 0xc0000004:
            state = m_proxy->m_states[4];
            on28(m_proxy->m_136, state);
            break;
        case 0xc0000005:
            state = m_proxy->m_states[5];
            on32(m_proxy->m_140, state);
            break;
        case 0xc0000006:
            state = m_proxy->m_states[6];
            on36(m_proxy->m_144, state);
            break;
        case 0xc0000007:
            state = m_proxy->m_states[7];
            on40(m_proxy->m_148, state);
            break;
        case 0xc0000008:
            state = m_proxy->m_states[8];
            on44(m_proxy->m_152, state);
            break;
        }
        break;
    case REQUEST_REJECTED:
    case REQUEST_CANCELLED:
        switch (id) {
        case 1:
            error52(type);
            break;
        case 3:
            error64(type);
            break;
        case 2:
            error56(type);
            break;
        case 0:
            error48(type);
            break;
        }
        break;
    case CHBStubMessage::Response:
    case CHBStubMessage::RequestError:
        switch (id) {
        case 0x80000000:
            if (type == CHBStubMessage::Response) {
                int state = m_proxy->m_errorState;
                const int &error = m_proxy->m_error;
                if (state == VALID) {
                    response60(error);
                    return;
                }
            }
            break;
        }
        unexpectedMessage(id);
        break;
    }
}

struct CSGMapWindowProxy {
    int m_0[25];
    int m_visibleState;
    int m_windowState;
    int m_window;
    int m_isVisible;
};

class CSGMapWindowManagerClientBase {
public:
    virtual ~CSGMapWindowManagerClientBase();
    virtual void handleEvent(const CHBClientEvent &event) __asm__("FUN_080d176c");
    virtual void errorRequestWindow(unsigned type);
    virtual void responseRequestWindow(const int &window);
    virtual void errorShowWindow(unsigned type);
    virtual void errorReleaseWindow(unsigned type);
    virtual void errorResizeWindow(unsigned type);
    virtual void responseShowWindow(const int &window, const int &isVisible);
    virtual void errorMoveWindow(unsigned type);
    virtual void error40(unsigned type);
    virtual void responseReleaseWindow(const int &window);
    virtual void error48(unsigned type);
    virtual void response52();
    virtual void error56(unsigned type);
    virtual void response60();
    virtual void unexpectedMessage(unsigned id);

private:
    int m_4[4];
    CSGMapWindowProxy *m_proxy;
    int m_sequence;
};

void CSGMapWindowManagerClientBase::handleEvent(const CHBClientEvent &event)
{
    if (!m_proxy) {
        hbAssertFailed(189, sMapWindowClientFile);
        return;
    }
    unsigned type = event.m_type;
    unsigned id = event.m_id;
    m_sequence = event.m_sequence;
    switch (type) {
    case REQUEST_REJECTED:
    case REQUEST_CANCELLED:
        switch (id) {
        case 6:
            error48(type);
            break;
        case 4:
            errorMoveWindow(type);
            break;
        case 1:
            errorShowWindow(type);
            break;
        case 0:
            errorRequestWindow(type);
            break;
        case 2:
            errorReleaseWindow(type);
            break;
        case 5:
            error40(type);
            break;
        case 7:
            error56(type);
            break;
        case 3:
            errorResizeWindow(type);
            break;
        }
        break;
    case CHBStubMessage::Response:
    case CHBStubMessage::RequestError:
        switch (id) {
        case 0x80000003:
            if (type == CHBStubMessage::Response) {
                response52();
                return;
            }
            break;
        case 0x80000000:
            if (type == CHBStubMessage::Response) {
                int state = m_proxy->m_windowState;
                const int &window = m_proxy->m_window;
                if (state == VALID) {
                    responseRequestWindow(window);
                    return;
                }
            }
            break;
        case 0x80000002:
            if (type == CHBStubMessage::Response) {
                int state = m_proxy->m_windowState;
                const int &window = m_proxy->m_window;
                if (state == VALID) {
                    responseReleaseWindow(window);
                    return;
                }
            }
            break;
        case 0x80000004:
            if (type == CHBStubMessage::Response) {
                response60();
                return;
            }
            break;
        case 0x80000001:
            if (type == CHBStubMessage::Response) {
                int isComplete = 1;
                const int &window = m_proxy->m_window;
                int hasWindow = isComplete && m_proxy->m_windowState == VALID;
                int visibleState = m_proxy->m_visibleState;
                const int &isVisible = m_proxy->m_isVisible;
                if (hasWindow) {
                    if (visibleState == VALID) {
                        responseShowWindow(window, isVisible);
                        return;
                    }
                }
            }
            break;
        }
        unexpectedMessage(id);
        break;
    }
}
