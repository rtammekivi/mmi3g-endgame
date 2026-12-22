/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -finline-limit=2000 -Isrc/MMI3GApplication/hb */
#pragma interface

struct CHBMessage {
    enum { Response = 0x200, RequestError, Attribute, AttributeError, RequestRejected, RequestCancelled };

    char m_0[24];
    int m_type;
    unsigned m_id;
    int m_sequence;
};

extern const char sourceFile[] __asm__("s_0951bccc");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

enum { Valid = 2 };

struct CGDTCPProxy {
    char m_0[100];
    int m_status;
    char m_104[4];
    int m_statusState;
    int m_resultState;
    int m_modeState;
    int m_authenticationState;
    int m_sourceState;
    int m_sinkState;
    int m_stateState;
    int m_sourceLogState;
    int m_sinkLogState;
    int m_errorState;
    int m_keyStateState;
    int m_result;
    unsigned char m_source;
    unsigned char m_sink;
    unsigned char m_sourceLog;
    unsigned char m_sinkLog;
    unsigned char m_mode;
    char m_161[3];
    int m_authentication;
    char m_168[20];
    unsigned char m_state;
    unsigned char m_keyState;
    char m_190[2];
    int m_error;
};

class CGDTCPClientBase {
public:
    virtual ~CGDTCPClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0844fc24");
    virtual void onStatus(const int &status, const int &state);
    virtual void onAuthenticationRejected(int reason);
    virtual void onAuthentication(int result);
    virtual void onKeyRejected(int reason);
    virtual void onLogRejected(int reason);
    virtual void onSourceLogged(const unsigned char &source, const unsigned char &sink, const unsigned char &sourceLog, const unsigned char &sinkLog);
    virtual void onSinkLogged(const unsigned char &source, const unsigned char &sink, const unsigned char &sourceLog, const unsigned char &sinkLog);
    virtual void onModeChanged(const unsigned char &source, const unsigned char &sink, const unsigned char &sourceLog, const unsigned char &sinkLog, unsigned char mode, const int &authentication);
    virtual void onConnectionLogged(const unsigned char &source, const unsigned char &sink, const unsigned char &sourceLog, const unsigned char &sinkLog);
    virtual void onSourceKey(const unsigned char &source, const unsigned char &sink, unsigned char state, const unsigned char &sourceLog, const unsigned char &sinkLog, unsigned char keyState);
    virtual void onSinkKey(const unsigned char &source, const unsigned char &sink, unsigned char state, const unsigned char &sourceLog, const unsigned char &sinkLog, unsigned char keyState);
    virtual void onKeyExchange(const unsigned char &source, const unsigned char &sink, unsigned char state, const unsigned char &sourceLog, const unsigned char &sinkLog, unsigned char keyState, unsigned char mode, const int &authentication);
    virtual void onConnectionKey(const unsigned char &source, const unsigned char &sink, unsigned char state, const unsigned char &sourceLog, const unsigned char &sinkLog, unsigned char keyState);
    virtual void onError(const unsigned char &source, const unsigned char &sink, unsigned char state, const unsigned char &sourceLog, const unsigned char &sinkLog, const int &error);
    virtual void onRequestFailed(unsigned id);

private:
    void onRequestRejected(int type, unsigned id);
    void onResponse(int type, unsigned id);

    char m_4[16];
    CGDTCPProxy *m_proxy;
    int m_sequence;
};

inline void CGDTCPClientBase::onRequestRejected(int type, unsigned id)
{
    switch (id) {
    case 1:
        onKeyRejected(type);
        break;
    case 0:
        onAuthenticationRejected(type);
        break;
    case 2:
        onLogRejected(type);
        break;
    }
}

inline void CGDTCPClientBase::onResponse(int type, unsigned id)
{
    switch (id) {
    case 0x80000009:
        if (type == CHBMessage::Response) {
            int sourceState = m_proxy->m_sourceState;
            const unsigned char &source = m_proxy->m_source;
            bool sourceValid = false;
            if (sourceState == Valid)
                sourceValid = true;
            int sinkState = m_proxy->m_sinkState;
            const unsigned char &sink = m_proxy->m_sink;
            bool sinkValid = false;
            if (sourceValid && sinkState == Valid)
                sinkValid = true;
            int stateState = m_proxy->m_stateState;
            const unsigned char &state = m_proxy->m_state;
            bool stateValid = false;
            if (sinkValid && stateState == Valid)
                stateValid = true;
            int sourceLogState = m_proxy->m_sourceLogState;
            const unsigned char &sourceLog = m_proxy->m_sourceLog;
            bool sourceLogValid = false;
            if (stateValid && sourceLogState == Valid)
                sourceLogValid = true;
            int sinkLogState = m_proxy->m_sinkLogState;
            const unsigned char &sinkLog = m_proxy->m_sinkLog;
            bool sinkLogValid = false;
            if (sourceLogValid && sinkLogState == Valid)
                sinkLogValid = true;
            int errorState = m_proxy->m_errorState;
            const int &error = m_proxy->m_error;
            if (sinkLogValid && errorState == Valid) {
                onError(source, sink, state, sourceLog, sinkLog, error);
                return;
            }
        }
        break;
    case 0x80000008:
        if (type == CHBMessage::Response) {
            int sourceState = m_proxy->m_sourceState;
            const unsigned char &source = m_proxy->m_source;
            bool sourceValid = false;
            if (sourceState == Valid)
                sourceValid = true;
            int sinkState = m_proxy->m_sinkState;
            const unsigned char &sink = m_proxy->m_sink;
            bool sinkValid = false;
            if (sourceValid && sinkState == Valid)
                sinkValid = true;
            int stateState = m_proxy->m_stateState;
            const unsigned char &state = m_proxy->m_state;
            bool stateValid = false;
            if (sinkValid && stateState == Valid)
                stateValid = true;
            int sourceLogState = m_proxy->m_sourceLogState;
            const unsigned char &sourceLog = m_proxy->m_sourceLog;
            bool sourceLogValid = false;
            if (stateValid && sourceLogState == Valid)
                sourceLogValid = true;
            int sinkLogState = m_proxy->m_sinkLogState;
            const unsigned char &sinkLog = m_proxy->m_sinkLog;
            bool sinkLogValid = false;
            if (sourceLogValid && sinkLogState == Valid)
                sinkLogValid = true;
            int keyStateState = m_proxy->m_keyStateState;
            const unsigned char &keyState = m_proxy->m_keyState;
            bool keyStateValid = false;
            if (sinkLogValid && keyStateState == Valid)
                keyStateValid = true;
            int modeState = m_proxy->m_modeState;
            const unsigned char &mode = m_proxy->m_mode;
            bool modeValid = false;
            if (keyStateValid && modeState == Valid)
                modeValid = true;
            int authenticationState = m_proxy->m_authenticationState;
            const int &authentication = m_proxy->m_authentication;
            if (modeValid && authenticationState == Valid) {
                onKeyExchange(source, sink, state, sourceLog, sinkLog, keyState, mode, authentication);
                return;
            }
        }
        break;
    case 0x80000006:
        if (type == CHBMessage::Response) {
            int sourceState = m_proxy->m_sourceState;
            const unsigned char &source = m_proxy->m_source;
            bool sourceValid = false;
            if (sourceState == Valid)
                sourceValid = true;
            int sinkState = m_proxy->m_sinkState;
            const unsigned char &sink = m_proxy->m_sink;
            bool sinkValid = false;
            if (sourceValid && sinkState == Valid)
                sinkValid = true;
            int stateState = m_proxy->m_stateState;
            const unsigned char &state = m_proxy->m_state;
            bool stateValid = false;
            if (sinkValid && stateState == Valid)
                stateValid = true;
            int sourceLogState = m_proxy->m_sourceLogState;
            const unsigned char &sourceLog = m_proxy->m_sourceLog;
            bool sourceLogValid = false;
            if (stateValid && sourceLogState == Valid)
                sourceLogValid = true;
            int sinkLogState = m_proxy->m_sinkLogState;
            const unsigned char &sinkLog = m_proxy->m_sinkLog;
            bool sinkLogValid = false;
            if (sourceLogValid && sinkLogState == Valid)
                sinkLogValid = true;
            int keyStateState = m_proxy->m_keyStateState;
            const unsigned char &keyState = m_proxy->m_keyState;
            if (sinkLogValid && keyStateState == Valid) {
                onSinkKey(source, sink, state, sourceLog, sinkLog, keyState);
                return;
            }
        }
        break;
    case 0x80000005:
        if (type == CHBMessage::Response) {
            int sourceState = m_proxy->m_sourceState;
            const unsigned char &source = m_proxy->m_source;
            bool sourceValid = false;
            if (sourceState == Valid)
                sourceValid = true;
            int sinkState = m_proxy->m_sinkState;
            const unsigned char &sink = m_proxy->m_sink;
            bool sinkValid = false;
            if (sourceValid && sinkState == Valid)
                sinkValid = true;
            int stateState = m_proxy->m_stateState;
            const unsigned char &state = m_proxy->m_state;
            bool stateValid = false;
            if (sinkValid && stateState == Valid)
                stateValid = true;
            int sourceLogState = m_proxy->m_sourceLogState;
            const unsigned char &sourceLog = m_proxy->m_sourceLog;
            bool sourceLogValid = false;
            if (stateValid && sourceLogState == Valid)
                sourceLogValid = true;
            int sinkLogState = m_proxy->m_sinkLogState;
            const unsigned char &sinkLog = m_proxy->m_sinkLog;
            bool sinkLogValid = false;
            if (sourceLogValid && sinkLogState == Valid)
                sinkLogValid = true;
            int keyStateState = m_proxy->m_keyStateState;
            const unsigned char &keyState = m_proxy->m_keyState;
            if (sinkLogValid && keyStateState == Valid) {
                onSourceKey(source, sink, state, sourceLog, sinkLog, keyState);
                return;
            }
        }
        break;
    case 0x80000007:
        if (type == CHBMessage::Response) {
            int sourceState = m_proxy->m_sourceState;
            const unsigned char &source = m_proxy->m_source;
            bool sourceValid = false;
            if (sourceState == Valid)
                sourceValid = true;
            int sinkState = m_proxy->m_sinkState;
            const unsigned char &sink = m_proxy->m_sink;
            bool sinkValid = false;
            if (sourceValid && sinkState == Valid)
                sinkValid = true;
            int stateState = m_proxy->m_stateState;
            const unsigned char &state = m_proxy->m_state;
            bool stateValid = false;
            if (sinkValid && stateState == Valid)
                stateValid = true;
            int sourceLogState = m_proxy->m_sourceLogState;
            const unsigned char &sourceLog = m_proxy->m_sourceLog;
            bool sourceLogValid = false;
            if (stateValid && sourceLogState == Valid)
                sourceLogValid = true;
            int sinkLogState = m_proxy->m_sinkLogState;
            const unsigned char &sinkLog = m_proxy->m_sinkLog;
            bool sinkLogValid = false;
            if (sourceLogValid && sinkLogState == Valid)
                sinkLogValid = true;
            int keyStateState = m_proxy->m_keyStateState;
            const unsigned char &keyState = m_proxy->m_keyState;
            if (sinkLogValid && keyStateState == Valid) {
                onConnectionKey(source, sink, state, sourceLog, sinkLog, keyState);
                return;
            }
        }
        break;
    case 0x80000003:
        if (type == CHBMessage::Response) {
            int sourceState = m_proxy->m_sourceState;
            const unsigned char &source = m_proxy->m_source;
            bool sourceValid = false;
            if (sourceState == Valid)
                sourceValid = true;
            int sinkState = m_proxy->m_sinkState;
            const unsigned char &sink = m_proxy->m_sink;
            bool sinkValid = false;
            if (sourceValid && sinkState == Valid)
                sinkValid = true;
            int sourceLogState = m_proxy->m_sourceLogState;
            const unsigned char &sourceLog = m_proxy->m_sourceLog;
            bool sourceLogValid = false;
            if (sinkValid && sourceLogState == Valid)
                sourceLogValid = true;
            int sinkLogState = m_proxy->m_sinkLogState;
            const unsigned char &sinkLog = m_proxy->m_sinkLog;
            bool sinkLogValid = false;
            if (sourceLogValid && sinkLogState == Valid)
                sinkLogValid = true;
            int modeState = m_proxy->m_modeState;
            const unsigned char &mode = m_proxy->m_mode;
            bool modeValid = false;
            if (sinkLogValid && modeState == Valid)
                modeValid = true;
            int authenticationState = m_proxy->m_authenticationState;
            const int &authentication = m_proxy->m_authentication;
            if (modeValid && authenticationState == Valid) {
                onModeChanged(source, sink, sourceLog, sinkLog, mode, authentication);
                return;
            }
        }
        break;
    case 0x80000002:
        if (type == CHBMessage::Response) {
            int sourceState = m_proxy->m_sourceState;
            const unsigned char &source = m_proxy->m_source;
            bool sourceValid = false;
            if (sourceState == Valid)
                sourceValid = true;
            int sinkState = m_proxy->m_sinkState;
            const unsigned char &sink = m_proxy->m_sink;
            bool sinkValid = false;
            if (sourceValid && sinkState == Valid)
                sinkValid = true;
            int sourceLogState = m_proxy->m_sourceLogState;
            const unsigned char &sourceLog = m_proxy->m_sourceLog;
            bool sourceLogValid = false;
            if (sinkValid && sourceLogState == Valid)
                sourceLogValid = true;
            int sinkLogState = m_proxy->m_sinkLogState;
            const unsigned char &sinkLog = m_proxy->m_sinkLog;
            if (sourceLogValid && sinkLogState == Valid) {
                onSinkLogged(source, sink, sourceLog, sinkLog);
                return;
            }
        }
        break;
    case 0x80000001:
        if (type == CHBMessage::Response) {
            int sourceState = m_proxy->m_sourceState;
            const unsigned char &source = m_proxy->m_source;
            bool sourceValid = false;
            if (sourceState == Valid)
                sourceValid = true;
            int sinkState = m_proxy->m_sinkState;
            const unsigned char &sink = m_proxy->m_sink;
            bool sinkValid = false;
            if (sourceValid && sinkState == Valid)
                sinkValid = true;
            int sourceLogState = m_proxy->m_sourceLogState;
            const unsigned char &sourceLog = m_proxy->m_sourceLog;
            bool sourceLogValid = false;
            if (sinkValid && sourceLogState == Valid)
                sourceLogValid = true;
            int sinkLogState = m_proxy->m_sinkLogState;
            const unsigned char &sinkLog = m_proxy->m_sinkLog;
            if (sourceLogValid && sinkLogState == Valid) {
                onSourceLogged(source, sink, sourceLog, sinkLog);
                return;
            }
        }
        break;
    case 0x80000004:
        if (type == CHBMessage::Response) {
            int sourceState = m_proxy->m_sourceState;
            const unsigned char &source = m_proxy->m_source;
            bool sourceValid = false;
            if (sourceState == Valid)
                sourceValid = true;
            int sinkState = m_proxy->m_sinkState;
            const unsigned char &sink = m_proxy->m_sink;
            bool sinkValid = false;
            if (sourceValid && sinkState == Valid)
                sinkValid = true;
            int sourceLogState = m_proxy->m_sourceLogState;
            const unsigned char &sourceLog = m_proxy->m_sourceLog;
            bool sourceLogValid = false;
            if (sinkValid && sourceLogState == Valid)
                sourceLogValid = true;
            int sinkLogState = m_proxy->m_sinkLogState;
            const unsigned char &sinkLog = m_proxy->m_sinkLog;
            if (sourceLogValid && sinkLogState == Valid) {
                onConnectionLogged(source, sink, sourceLog, sinkLog);
                return;
            }
        }
        break;
    case 0x80000000:
        if (type == CHBMessage::Response) {
            int resultState = m_proxy->m_resultState;
            const int &result = m_proxy->m_result;
            if (resultState == Valid) {
                onAuthentication(result);
                return;
            }
        }
        break;
    }
    onRequestFailed(id);
}

void CGDTCPClientBase::onMessage(CHBMessage *msg)
{
    if (m_proxy == 0) {
        hbAssertFailed(196, sourceFile);
        return;
    }
    int type = msg->m_type;
    unsigned id = msg->m_id;
    m_sequence = msg->m_sequence;
    switch (type) {
    case CHBMessage::Attribute:
    case CHBMessage::AttributeError:
        switch (id) {
        case 0xc0000000: {
            int state = m_proxy->m_statusState;
            onStatus(m_proxy->m_status, state);
            break;
        }
        }
        break;
    case CHBMessage::RequestRejected:
    case CHBMessage::RequestCancelled:
        onRequestRejected(type, id);
        break;
    case CHBMessage::Response:
    case CHBMessage::RequestError:
        onResponse(type, id);
        break;
    }
}
