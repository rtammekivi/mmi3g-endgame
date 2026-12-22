/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CHBMessage {
public:
    virtual ~CHBMessage();
    virtual void *castTo(const void *type);

    char m_4[16];
    int m_receiver[2];
    int m_sender[2];
};

bool sameReceiver(const int *a, const int *b) __asm__("FUN_08072604");
bool sameSender(const int *a, const int *b) __asm__("FUN_08073cb0");

extern const char sourceFileHydraProxy[] __asm__("s_0980aacc");
extern const char sourceFileHydraStub[] __asm__("s_0980aa84");
extern const char typeHydraMessage[] __asm__("d_09d0af58");
extern const char typeProxyNotification[] __asm__("d_09a6b1c8");
extern const char typeHydraRequest[] __asm__("d_09d0af68");
extern const char typeStubNotification[] __asm__("d_09a6b1d8");

class CGHydraInterfaceProxyReceiver {
public:
    void onMessage(CHBMessage *message) __asm__("FUN_08c8a220");

private:
    void onHydraMessage(void *message) __asm__("FUN_08c89e28");
    void onNotification(void *notification) __asm__("FUN_08093fbc");

    char m_0[20];
    int m_address[2];
};

class CGHydraInterfaceStubReceiver {
public:
    void onMessage(CHBMessage *message) __asm__("FUN_08c895c4");

private:
    void onRequest(void *request) __asm__("FUN_08c87834");
    void onNotification(void *notification) __asm__("FUN_08c892b8");

    char m_0[52];
    int m_address[2];
};

void CGHydraInterfaceProxyReceiver::onMessage(CHBMessage *message)
{
    if (!sameReceiver(message->m_receiver, m_address)) {
        hbAssertFailed(561, sourceFileHydraProxy);
        return;
    }
    if (void *hydraMessage = message ? message->castTo(typeHydraMessage) : 0) {
        onHydraMessage(hydraMessage);
        return;
    }
    void *notification = message ? message->castTo(typeProxyNotification) : 0;
    if (!notification) {
        hbAssertFailed(571, sourceFileHydraProxy);
        return;
    }
    onNotification(notification);
}

void CGHydraInterfaceStubReceiver::onMessage(CHBMessage *message)
{
    if (!sameSender(message->m_sender, m_address)) {
        hbAssertFailed(539, sourceFileHydraStub);
        return;
    }
    if (void *request = message ? message->castTo(typeHydraRequest) : 0) {
        onRequest(request);
        return;
    }
    void *notification = message ? message->castTo(typeStubNotification) : 0;
    if (!notification) {
        hbAssertFailed(549, sourceFileHydraStub);
        return;
    }
    onNotification(notification);
}
