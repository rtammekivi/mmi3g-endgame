/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _Znwj=0x080550a0 _ZN10CHBAddressD1Ev=0x080467d0 _ZN22CSGDriveHandlerMessageC1ERK10CHBAddressi=0x080695d8 _ZN12CHBProxyBaseC2EPvS0_iPK12CHBProxyInfoS0_i=0x080721f4 _ZTV19CSGDriveHandlerStub=0x0807b22c _ZN19CSGDriveHandlerStubC1EPvS0_=0x08068d04 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
extern const char stubFile[] __asm__("s_0807b214");

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void *operator new(unsigned size) throw();

struct CHBAddress {
    ~CHBAddress();
    int m_0[4];
};

struct CSGDriveHandlerMessage {
    CSGDriveHandlerMessage(const CHBAddress &address, int kind);
    char m_0[88];
};

CHBAddress proxyAddress(CHBProxy *self) __asm__("FUN_08071c7c");
void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08071ca4");
char *newMsg(CHBProxy *self, int kind) __asm__("FUN_08068c20");
char *assignInfo(char *dst, const void *src) __asm__("FUN_0806834c");

char *newMsg(CHBProxy *self, int kind)
{
    return (char *)new CSGDriveHandlerMessage(proxyAddress(self), kind);
}

void send08068c70(CHBProxy *self, const void *p1) __asm__("FUN_08068c70");

void send08068c70(CHBProxy *self, const void *p1)
{
    char *msg = newMsg(self, 0);
    assignInfo(msg + 56, p1);
    proxySend(self, msg);
}

struct CHBProxyInfo;
const CHBProxyInfo *driveHandlerStubInfo() __asm__("FUN_08068cb4");

struct CHBProxyBase {
    CHBProxyBase(void *a, void *b, int c, const CHBProxyInfo *info, void *d, int e);
    virtual ~CHBProxyBase();
};

struct CSGDriveHandlerStub : CHBProxyBase {
    CSGDriveHandlerStub(void *a, void *b);
    virtual ~CSGDriveHandlerStub();
};

CSGDriveHandlerStub::CSGDriveHandlerStub(void *a, void *b)
    : CHBProxyBase(a, b, 2, driveHandlerStubInfo(), 0, 0)
{
}

struct CHBMessage;
int addressEqual(const void *a, const void *b) __asm__("FUN_0804c938");
void *hbCastTo(CHBMessage *msg, const void *id) __asm__("FUN_080628e4");
extern const char idA[] __asm__("d_08080b84");
extern const char idB[] __asm__("d_08080354");
void handleA(void *self, void *msg) __asm__("FUN_080687fc");
void handleB(void *self, void *msg) __asm__("FUN_080688b8");

static inline void *castA(CHBMessage *msg) { return msg ? hbCastTo(msg, idA) : 0; }
static inline void *castB(CHBMessage *msg) { return msg ? hbCastTo(msg, idB) : 0; }

void dispatch08068a50(char *self, CHBMessage *msg) __asm__("FUN_08068a50");

void dispatch08068a50(char *self, CHBMessage *msg)
{
    if (!addressEqual((char *)msg + 28, self + 52)) {
        hbAssertFailed(100, stubFile);
        return;
    }
    if (void *a = castA(msg))
        handleA(self, a);
    else {
        void *b = castB(msg);
        if (!b)
            hbAssertFailed(110, stubFile);
        else
            handleB(self, b);
    }
}

extern const char stubFile08063500[] __asm__("s_0807948c");
extern const char idA08063500[] __asm__("d_08080990");
void handleA08063500(void *self, void *msg) __asm__("FUN_08062a50");
void handleB08063500(void *self, void *msg) __asm__("FUN_080632b8");

static inline void *castA08063500(CHBMessage *msg) { return msg ? hbCastTo(msg, idA08063500) : 0; }

void dispatch08063500(char *self, CHBMessage *msg) __asm__("FUN_08063500");

void dispatch08063500(char *self, CHBMessage *msg)
{
    if (!addressEqual((char *)msg + 28, self + 52)) {
        hbAssertFailed(223, stubFile08063500);
        return;
    }
    if (void *a = castA08063500(msg))
        handleA08063500(self, a);
    else {
        void *b = castB(msg);
        if (!b)
            hbAssertFailed(233, stubFile08063500);
        else
            handleB08063500(self, b);
    }
}
