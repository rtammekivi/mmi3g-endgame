/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CDisplayOrderC1Ev=0x088bc9e0 _ZN9CHBStringD1Ev=0x08077774 */

struct CHBTraceInfo;

class CHBTrace {
public:
    CHBTrace(const CHBTraceInfo *info);
    ~CHBTrace();
    void warning(const char *fmt, ...) __asm__("FUN_08079d18");
    void info(const char *fmt, ...) __asm__("FUN_08079ddc");
    bool isEnabled(int level) __asm__("FUN_080796b0");
    void debug(const char *fmt, ...) __asm__("FUN_08079b9c");

private:
    const CHBTraceInfo *m_info;
};

class CHBString {
public:
    ~CHBString();
    CHBString &operator=(const CHBString &s) __asm__("FUN_080641d0");
    const char *c_str() const { return m_p + 17; }
    unsigned int size() const { return *(unsigned int *)(m_p + 8); }
    unsigned int length() const { return *(unsigned int *)(m_p + 12); }

private:
    char *m_p;
};

extern const CHBTraceInfo d_09d00ff8 __asm__("d_09d00ff8");
extern const char s_0969b140[] __asm__("s_0969b140");
extern const char s_0969b160[] __asm__("s_0969b160");
extern const char s_0969b17c[] __asm__("s_0969b17c");
extern const char s_0969b198[] __asm__("s_0969b198");

struct CDisplayOrder {
    CDisplayOrder();
    CDisplayOrder(const CDisplayOrder &o);
    int m_frame;
    int m_id;
};

class CDDPMsg;

int ddpSetBarLength(CDDPMsg *msg, unsigned char length) __asm__("FUN_088bc40c");
int ddpSend(CDDPMsg *msg, int flags) __asm__("FUN_08c5ae20");

class CDDPProxy {
public:
    CDDPMsg *msgSetDistanceBar() __asm__("FUN_09203ee6");
    CDDPMsg *msgRemoveDistanceBar() __asm__("FUN_09203efa");
};

struct CDDPState {
    char m_pad0[28];
    CDDPProxy *m_proxy;
};

class CDDPQueue {
public:
    void remove(int from, int to) __asm__("FUN_088bf5c0");
};

class CDataDisplayPresCtrl {
public:
    void processSetDistanceBar(const signed char &percent, const int fromQueue) __asm__("FUN_088c2568");
    int isReadyToSend(int fromQueue) __asm__("FUN_088bd6b4");
    void addToQueue(CDisplayOrder *order) __asm__("FUN_088c0030");
    void setFrame(const int &frame) __asm__("FUN_088bcc84");
    void countTx() __asm__("FUN_088bca14");

    char m_pad0[0x17c];
    CDDPState m_state;
    char m_pad1a0[0x1f8 - 0x17c - sizeof(CDDPState)];
    signed char m_distanceBar;
    char m_pad1f9[0x228 - 0x1f9];
    CDDPQueue m_queue;
    char m_pad22c[0x23c - 0x22c];
    int m_pending[40];
    void setPending(int id, const int &v) { m_pending[id] = v; }
};

void CDataDisplayPresCtrl::processSetDistanceBar(const signed char &percent, const int fromQueue)
{
    CHBTrace trace(&d_09d00ff8);
    if (percent > 100)
        m_distanceBar = 100;
    else if (percent < -1)
        m_distanceBar = -1;
    else
        m_distanceBar = percent;
    CDisplayOrder order;
    order.m_frame = 3;
    order.m_id = 14;
    if (!isReadyToSend(fromQueue)) {
        if (fromQueue == 0)
            addToQueue(&order);
        return;
    }
    int frame = 3;
    setFrame(frame);
    trace.info(s_0969b140);
    countTx();
    if (m_distanceBar == -1) {
        trace.info(s_0969b160);
        ddpSend(m_state.m_proxy->msgRemoveDistanceBar(), 0);
    } else {
        unsigned short length = m_distanceBar * 255 / 100;
        trace.info(s_0969b17c, length);
        ddpSetBarLength(m_state.m_proxy->msgSetDistanceBar(), length);
        ddpSend(m_state.m_proxy->msgSetDistanceBar(), 0);
    }
    if (fromQueue) {
        m_queue.remove(0, 0);
        setPending(14, 0);
        trace.info(s_0969b198);
    }
}
