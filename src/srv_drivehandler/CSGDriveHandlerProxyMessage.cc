/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

class CHBProcess {
public:
    bool operator==(const CHBProcess &other) const __asm__("FUN_0804c300");

private:
    int m_0[2];
};

class CHBMessage {
public:
    void *castTo(const void *type) __asm__("FUN_080628e4");

    char m_0[20];
    CHBProcess m_sender;
};

class CHBProxyNotification;
class CSGDriveHandlerResponse;
extern const char driveHandlerResponseType[] __asm__("d_08080b74");
extern const char proxyNotificationType[] __asm__("d_08080d14");

class CSGDriveHandlerProxy {
public:
    virtual ~CSGDriveHandlerProxy();
    void onMessage(CHBMessage *message) __asm__("FUN_08068e38");
    void onNotification(CHBProxyNotification *notification) __asm__("FUN_08072a98");

private:
    char m_4[16];
    CHBProcess m_address;
};

static inline CSGDriveHandlerResponse *toResponse(CHBMessage *message)
{
    return message ? (CSGDriveHandlerResponse *)message->castTo(driveHandlerResponseType) : 0;
}

static inline CHBProxyNotification *toNotification(CHBMessage *message)
{
    return message ? (CHBProxyNotification *)message->castTo(proxyNotificationType) : 0;
}

void CSGDriveHandlerProxy::onMessage(CHBMessage *message)
{
    if (!(message->m_sender == m_address)) {
        hbAssertFailed(293, "CSGDriveHandlerProxy.cpp");
        return;
    }
    if (!toResponse(message)) {
        CHBProxyNotification *notification = toNotification(message);
        if (!notification)
            hbAssertFailed(303, "CSGDriveHandlerProxy.cpp");
        else
            onNotification(notification);
    }
}
