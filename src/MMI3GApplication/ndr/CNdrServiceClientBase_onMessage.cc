/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */

#include "CNdrMessage.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CNdrClientEvent {
public:
    enum { Response = 0x200, RequestError, Attribute, AttributeError, RequestRejected, RequestCancelled };

    int m_0[6];
    int m_type;
    unsigned m_id;
    int m_sequence;
};

class CNdrServiceProxy {
public:
    int messageState() const { return m_messageState; }
    const CNdrMessage &message() const { return m_message; }

private:
    int m_0[25];
    int m_messageState;
    CNdrMessage m_message;
};

enum { NDR_VALID = 2 };
enum { NDR_MESSAGE_ID = 0x80000000 };

class CNdrServiceClientBase {
public:
    virtual ~CNdrServiceClientBase();
    virtual void onMessage(const CNdrClientEvent *event) __asm__("FUN_0853fb70");
    virtual void onStatusRejected(int reason);
    virtual void onSetNotificationRejected(int reason);
    virtual void onRemoveNotificationRejected(int reason);
    virtual void onNdrMessage(const CNdrMessage &message);
    virtual void onRequestFailed(unsigned id);

private:
    void onRequestRejected(int type, unsigned id);
    void onResponse(int type, unsigned id);

    int m_4[4];
    CNdrServiceProxy *m_proxy;
    int m_sequence;
};

extern const char sourceFile[] __asm__("s_09554414");

inline void CNdrServiceClientBase::onRequestRejected(int type, unsigned id)
{
    switch (id) {
    case 2:
        onRemoveNotificationRejected(type);
        break;
    case 0:
        onStatusRejected(type);
        break;
    case 1:
        onSetNotificationRejected(type);
        break;
    }
}

inline void CNdrServiceClientBase::onResponse(int type, unsigned id)
{
    switch (id) {
    case NDR_MESSAGE_ID:
        if (type == CNdrClientEvent::Response) {
            int state = m_proxy->messageState();
            const CNdrMessage &message = m_proxy->message();
            if (state == NDR_VALID) {
                onNdrMessage(message);
                return;
            }
        }
        break;
    }
    onRequestFailed(id);
}

void CNdrServiceClientBase::onMessage(const CNdrClientEvent *event)
{
    if (m_proxy == 0) {
        hbAssertFailed(135, sourceFile);
        return;
    }
    int type = event->m_type;
    unsigned id = event->m_id;
    m_sequence = event->m_sequence;
    switch (type) {
    case CNdrClientEvent::RequestRejected:
    case CNdrClientEvent::RequestCancelled:
        onRequestRejected(type, id);
        break;
    case CNdrClientEvent::Response:
    case CNdrClientEvent::RequestError:
        onResponse(type, id);
        break;
    }
}
