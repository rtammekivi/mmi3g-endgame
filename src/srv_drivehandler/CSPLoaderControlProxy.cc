/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _Znwj=0x080550a0 _ZN10CHBAddressD1Ev=0x080467d0 _ZN23CSPLoaderControlMessageC1ERK10CHBAddressi=0x08063b80 _ZN12CHBProxyBaseC2EPvS0_iPK12CHBProxyInfoS0_i=0x080721f4 _ZTV21CSPLoaderControlProxy=0x0807df10 _ZN21CSPLoaderControlProxyC1EPvS0_=0x08073ce0 */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

struct LoaderPair {
    int m_0;
    int m_4;
};

void *operator new(unsigned size) throw();

struct CHBAddress {
    ~CHBAddress();
    int m_0[4];
};

struct CSPLoaderControlMessage {
    CSPLoaderControlMessage(const CHBAddress &address, int kind);
    char m_0[88];
};

CHBAddress proxyAddress(CHBProxy *self) __asm__("FUN_08071c7c");
void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08071ca4");
char *newMsg(CHBProxy *self, int kind) __asm__("FUN_08073a50");

char *newMsg(CHBProxy *self, int kind)
{
    return (char *)new CSPLoaderControlMessage(proxyAddress(self), kind);
}
char *assignString(char *dst, const void *src) __asm__("FUN_080672fc");

static inline void putB(char *p, const char &v) { *p = v; }

void send08073aa0(CHBProxy *self, const void *p1) __asm__("FUN_08073aa0");

void send08073aa0(CHBProxy *self, const void *p1)
{
    char *msg = newMsg(self, 0);
    assignString(msg + 56, p1);
    proxySend(self, msg);
}

void send08073b84(CHBProxy *self, char p1) __asm__("FUN_08073b84");

void send08073b84(CHBProxy *self, char p1)
{
    char *msg = newMsg(self, 5);
    putB(msg + 72, p1);
    proxySend(self, msg);
}

void send08073bbc(CHBProxy *self, char p1) __asm__("FUN_08073bbc");

void send08073bbc(CHBProxy *self, char p1)
{
    char *msg = newMsg(self, 6);
    putB(msg + 72, p1);
    proxySend(self, msg);
}

void send08073c54(CHBProxy *self, const LoaderPair *p1) __asm__("FUN_08073c54");

void send08073c54(CHBProxy *self, const LoaderPair *p1)
{
    char *msg = newMsg(self, 9);
    char *body0 = msg + 56;
    *(LoaderPair *)(body0 + 24) = *p1;
    proxySend(self, msg);
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
extern const char proxyFile[] __asm__("s_0807df3c");

struct CHBProxyInfo {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    const void *m_28;
};

extern int proxyInfoInit __asm__("d_0807fca4");
extern int proxyInfoVersion __asm__("d_0807fca8");
extern const void *proxyInfoName __asm__("d_0807fcac");
extern const char proxyInfoText[] __asm__("d_0807df58");
extern CHBProxyInfo proxyInfo __asm__("d_08080d58");

const CHBProxyInfo *loaderControlProxyInfo() __asm__("FUN_08073c90");

const CHBProxyInfo *loaderControlProxyInfo()
{
    if (!proxyInfoInit) {
        proxyInfoName = proxyInfoText;
        proxyInfo.m_0 = 10;
        proxyInfo.m_8 = 3;
        proxyInfo.m_4 = 0;
        proxyInfo.m_12 = 0;
        proxyInfo.m_24 = proxyInfoVersion;
        proxyInfo.m_28 = proxyInfoText;
        proxyInfo.m_16 = 0;
        proxyInfo.m_20 = 0;
        proxyInfoInit = 1;
    }
    return &proxyInfo;
}

struct CHBProxyBase {
    CHBProxyBase(void *a, void *b, int c, const CHBProxyInfo *info, void *d, int e);
    virtual ~CHBProxyBase();
};

struct CSPLoaderControlProxy : CHBProxyBase {
    CSPLoaderControlProxy(void *a, void *b);
    virtual ~CSPLoaderControlProxy();
    char m_4[748];
    int m_752;
};

CSPLoaderControlProxy::CSPLoaderControlProxy(void *a, void *b)
    : CHBProxyBase(a, b, 13, loaderControlProxyInfo(), &m_752, 0)
{
}

struct CHBMessage;
int addressEqual(const void *a, const void *b) __asm__("FUN_0804c300");
void *hbCastTo(CHBMessage *msg, const void *id) __asm__("FUN_080628e4");
extern const char idA[] __asm__("d_08080980");
extern const char idB[] __asm__("d_08080d14");
void handleA(void *self, void *msg) __asm__("FUN_08073e38");
void handleB(void *self, void *msg) __asm__("FUN_08072a98");

static inline void *castA(CHBMessage *msg) { return msg ? hbCastTo(msg, idA) : 0; }
static inline void *castB(CHBMessage *msg) { return msg ? hbCastTo(msg, idB) : 0; }

void dispatch08073f3c(char *self, CHBMessage *msg) __asm__("FUN_08073f3c");

void dispatch08073f3c(char *self, CHBMessage *msg)
{
    if (!addressEqual((char *)msg + 20, self + 20)) {
        hbAssertFailed(403, proxyFile);
        return;
    }
    if (void *a = castA(msg))
        handleA(self, a);
    else {
        void *b = castB(msg);
        if (!b)
            hbAssertFailed(413, proxyFile);
        else
            handleB(self, b);
    }
}
