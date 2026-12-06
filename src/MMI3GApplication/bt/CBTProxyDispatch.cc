/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CHBMessage;
struct CHBMessageTag;
struct CHBSender {
    int equals(const CHBSender &other) const __asm__("FUN_08072604");
};
void *hbMessageCast(CHBMessage *msg, const CHBMessageTag *tag) __asm__("FUN_080604b4");
extern const CHBMessageTag tagResponse __asm__("d_09a6b1c8");
class CHBResponseMessage;

extern const char fileCSGBluetoothVariantCodingProviderProxy[] __asm__("s_0997d248");
extern const CHBMessageTag tagCSGBluetoothVariantCodingProviderProxy __asm__("d_09d7d890");

class CSGBluetoothVariantCodingProviderProxyRequestMsg;

class CSGBluetoothVariantCodingProviderProxy {
public:
    void dispatch(CHBMessage *msg) __asm__("FUN_09031a00");

private:
    void onRequest(CSGBluetoothVariantCodingProviderProxyRequestMsg *msg) __asm__("FUN_09031940");
    void onResponse(CHBResponseMessage *msg) __asm__("FUN_08093fbc");
    char m_0[20];
    CHBSender m_sender;
};

void CSGBluetoothVariantCodingProviderProxy::dispatch(CHBMessage *msg)
{
    if (!((CHBSender *)((char *)msg + 20))->equals(m_sender)) {
        hbAssertFailed(297, fileCSGBluetoothVariantCodingProviderProxy);
        return;
    }
    CSGBluetoothVariantCodingProviderProxyRequestMsg *request = msg ? (CSGBluetoothVariantCodingProviderProxyRequestMsg *)hbMessageCast(msg, &tagCSGBluetoothVariantCodingProviderProxy) : 0;
    if (request) {
        onRequest(request);
        return;
    }
    CHBResponseMessage *response = msg ? (CHBResponseMessage *)hbMessageCast(msg, &tagResponse) : 0;
    if (response == 0) {
        hbAssertFailed(307, fileCSGBluetoothVariantCodingProviderProxy);
        return;
    }
    onResponse(response);
}

extern const char fileCSGBluetoothDeviceProxy[] __asm__("s_095237cc");
extern const CHBMessageTag tagCSGBluetoothDeviceProxy __asm__("d_09cdcfe0");

class CSGBluetoothDeviceProxyRequestMsg;

class CSGBluetoothDeviceProxy {
public:
    void dispatch(CHBMessage *msg) __asm__("FUN_0848aef8");

private:
    void onRequest(CSGBluetoothDeviceProxyRequestMsg *msg) __asm__("FUN_0848acec");
    void onResponse(CHBResponseMessage *msg) __asm__("FUN_08093fbc");
    char m_0[20];
    CHBSender m_sender;
};

void CSGBluetoothDeviceProxy::dispatch(CHBMessage *msg)
{
    if (!((CHBSender *)((char *)msg + 20))->equals(m_sender)) {
        hbAssertFailed(475, fileCSGBluetoothDeviceProxy);
        return;
    }
    CSGBluetoothDeviceProxyRequestMsg *request = msg ? (CSGBluetoothDeviceProxyRequestMsg *)hbMessageCast(msg, &tagCSGBluetoothDeviceProxy) : 0;
    if (request) {
        onRequest(request);
        return;
    }
    CHBResponseMessage *response = msg ? (CHBResponseMessage *)hbMessageCast(msg, &tagResponse) : 0;
    if (response == 0) {
        hbAssertFailed(485, fileCSGBluetoothDeviceProxy);
        return;
    }
    onResponse(response);
}

extern const char fileCSGBluetoothProxy[] __asm__("s_09951e44");
extern const CHBMessageTag tagCSGBluetoothProxy __asm__("d_09d78220");

class CSGBluetoothProxyRequestMsg;

class CSGBluetoothProxy {
public:
    void dispatch(CHBMessage *msg) __asm__("FUN_08fb3b24");

private:
    void onRequest(CSGBluetoothProxyRequestMsg *msg) __asm__("FUN_08fb372c");
    void onResponse(CHBResponseMessage *msg) __asm__("FUN_08093fbc");
    char m_0[20];
    CHBSender m_sender;
};

void CSGBluetoothProxy::dispatch(CHBMessage *msg)
{
    if (!((CHBSender *)((char *)msg + 20))->equals(m_sender)) {
        hbAssertFailed(721, fileCSGBluetoothProxy);
        return;
    }
    CSGBluetoothProxyRequestMsg *request = msg ? (CSGBluetoothProxyRequestMsg *)hbMessageCast(msg, &tagCSGBluetoothProxy) : 0;
    if (request) {
        onRequest(request);
        return;
    }
    CHBResponseMessage *response = msg ? (CHBResponseMessage *)hbMessageCast(msg, &tagResponse) : 0;
    if (response == 0) {
        hbAssertFailed(731, fileCSGBluetoothProxy);
        return;
    }
    onResponse(response);
}

extern const char fileCSPHBluetoothProxy[] __asm__("d_099d2a4c");
extern const CHBMessageTag tagCSPHBluetoothProxy __asm__("d_09d803f8");

class CSPHBluetoothProxyRequestMsg;

class CSPHBluetoothProxy {
public:
    void dispatch(CHBMessage *msg) __asm__("FUN_09136c30");

private:
    void onRequest(CSPHBluetoothProxyRequestMsg *msg) __asm__("FUN_09136844");
    void onResponse(CHBResponseMessage *msg) __asm__("FUN_08093fbc");
    char m_0[20];
    CHBSender m_sender;
};

void CSPHBluetoothProxy::dispatch(CHBMessage *msg)
{
    if (!((CHBSender *)((char *)msg + 20))->equals(m_sender)) {
        hbAssertFailed(581, fileCSPHBluetoothProxy);
        return;
    }
    CSPHBluetoothProxyRequestMsg *request = msg ? (CSPHBluetoothProxyRequestMsg *)hbMessageCast(msg, &tagCSPHBluetoothProxy) : 0;
    if (request) {
        onRequest(request);
        return;
    }
    CHBResponseMessage *response = msg ? (CHBResponseMessage *)hbMessageCast(msg, &tagResponse) : 0;
    if (response == 0) {
        hbAssertFailed(591, fileCSPHBluetoothProxy);
        return;
    }
    onResponse(response);
}

extern const char fileCSPHBluetoothPrioManagementProxy[] __asm__("s_099d30bc");
extern const CHBMessageTag tagCSPHBluetoothPrioManagementProxy __asm__("d_09d80498");

class CSPHBluetoothPrioManagementProxyRequestMsg;

class CSPHBluetoothPrioManagementProxy {
public:
    void dispatch(CHBMessage *msg) __asm__("FUN_0913c0f0");

private:
    void onRequest(CSPHBluetoothPrioManagementProxyRequestMsg *msg) __asm__("FUN_0913bfd4");
    void onResponse(CHBResponseMessage *msg) __asm__("FUN_08093fbc");
    char m_0[20];
    CHBSender m_sender;
};

void CSPHBluetoothPrioManagementProxy::dispatch(CHBMessage *msg)
{
    if (!((CHBSender *)((char *)msg + 20))->equals(m_sender)) {
        hbAssertFailed(305, fileCSPHBluetoothPrioManagementProxy);
        return;
    }
    CSPHBluetoothPrioManagementProxyRequestMsg *request = msg ? (CSPHBluetoothPrioManagementProxyRequestMsg *)hbMessageCast(msg, &tagCSPHBluetoothPrioManagementProxy) : 0;
    if (request) {
        onRequest(request);
        return;
    }
    CHBResponseMessage *response = msg ? (CHBResponseMessage *)hbMessageCast(msg, &tagResponse) : 0;
    if (response == 0) {
        hbAssertFailed(315, fileCSPHBluetoothPrioManagementProxy);
        return;
    }
    onResponse(response);
}


struct CHBSender2 {
    int equals(const CHBSender2 &other) const __asm__("FUN_08073cb0");
};
extern const CHBMessageTag tagResponse2 __asm__("d_09a6b1d8");
extern const char fileCSPHBtPresCtrlStub[] __asm__("s_099d2db4");
extern const CHBMessageTag tagCSPHBtPresCtrlStub __asm__("d_09d80458");

class CSPHBtPresCtrlStubRequestMsg;

class CSPHBtPresCtrlStub {
public:
    void dispatch(CHBMessage *msg) __asm__("FUN_091395f0");

private:
    void onRequest(CSPHBtPresCtrlStubRequestMsg *msg) __asm__("FUN_09138b04");
    void onResponse(CHBResponseMessage *msg) __asm__("FUN_091393b8");
    char m_0[52];
    CHBSender2 m_sender;
};

void CSPHBtPresCtrlStub::dispatch(CHBMessage *msg)
{
    if (!((CHBSender2 *)((char *)msg + 28))->equals(m_sender)) {
        hbAssertFailed(419, fileCSPHBtPresCtrlStub);
        return;
    }
    CSPHBtPresCtrlStubRequestMsg *request = msg ? (CSPHBtPresCtrlStubRequestMsg *)hbMessageCast(msg, &tagCSPHBtPresCtrlStub) : 0;
    if (request) {
        onRequest(request);
        return;
    }
    CHBResponseMessage *response = msg ? (CHBResponseMessage *)hbMessageCast(msg, &tagResponse2) : 0;
    if (response == 0) {
        hbAssertFailed(429, fileCSPHBtPresCtrlStub);
        return;
    }
    onResponse(response);
}

extern const char fileCSPHBluetoothPrioManagementStub[] __asm__("s_099d3060");
extern const CHBMessageTag tagCSPHBluetoothPrioManagementStub __asm__("d_09d804a8");

class CSPHBluetoothPrioManagementStubRequestMsg;

class CSPHBluetoothPrioManagementStub {
public:
    void dispatch(CHBMessage *msg) __asm__("FUN_0913badc");

private:
    void onRequest(CSPHBluetoothPrioManagementStubRequestMsg *msg) __asm__("FUN_0913b1e0");
    void onResponse(CHBResponseMessage *msg) __asm__("FUN_0913b860");
    char m_0[52];
    CHBSender2 m_sender;
};

void CSPHBluetoothPrioManagementStub::dispatch(CHBMessage *msg)
{
    if (!((CHBSender2 *)((char *)msg + 28))->equals(m_sender)) {
        hbAssertFailed(275, fileCSPHBluetoothPrioManagementStub);
        return;
    }
    CSPHBluetoothPrioManagementStubRequestMsg *request = msg ? (CSPHBluetoothPrioManagementStubRequestMsg *)hbMessageCast(msg, &tagCSPHBluetoothPrioManagementStub) : 0;
    if (request) {
        onRequest(request);
        return;
    }
    CHBResponseMessage *response = msg ? (CHBResponseMessage *)hbMessageCast(msg, &tagResponse2) : 0;
    if (response == 0) {
        hbAssertFailed(285, fileCSPHBluetoothPrioManagementStub);
        return;
    }
    onResponse(response);
}

extern const char fileCSGBluetoothStub[] __asm__("s_09951e04");
extern const CHBMessageTag tagCSGBluetoothStub __asm__("d_09d78230");

class CSGBluetoothStubRequestMsg;

class CSGBluetoothStubDispatch {
public:
    void dispatch(CHBMessage *msg) __asm__("FUN_08fb274c");

private:
    void onRequest(CSGBluetoothStubRequestMsg *msg) __asm__("FUN_08fb024c");
    void onResponse(CHBResponseMessage *msg) __asm__("FUN_08fb2304");
    char m_0[52];
    CHBSender2 m_sender;
};

void CSGBluetoothStubDispatch::dispatch(CHBMessage *msg)
{
    if (!((CHBSender2 *)((char *)msg + 28))->equals(m_sender)) {
        hbAssertFailed(957, fileCSGBluetoothStub);
        return;
    }
    CSGBluetoothStubRequestMsg *request = msg ? (CSGBluetoothStubRequestMsg *)hbMessageCast(msg, &tagCSGBluetoothStub) : 0;
    if (request) {
        onRequest(request);
        return;
    }
    CHBResponseMessage *response = msg ? (CHBResponseMessage *)hbMessageCast(msg, &tagResponse2) : 0;
    if (response == 0) {
        hbAssertFailed(967, fileCSGBluetoothStub);
        return;
    }
    onResponse(response);
}
