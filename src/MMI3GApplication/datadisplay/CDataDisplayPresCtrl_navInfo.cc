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

extern const CHBTraceInfo d_09d00fec __asm__("d_09d00fec");
extern const CHBTraceInfo d_09d01094 __asm__("d_09d01094");
extern const char s_0969b068[] __asm__("s_0969b068");
extern const char s_0969b088[] __asm__("s_0969b088");
extern const char s_0969b0c0[] __asm__("s_0969b0c0");
extern const char s_0969b0e8[] __asm__("s_0969b0e8");
extern const char s_0969b10c[] __asm__("s_0969b10c");
extern const CHBTraceInfo d_09d00fe0 __asm__("d_09d00fe0");
extern const CHBTraceInfo d_09d01088 __asm__("d_09d01088");
extern const char s_0969af84[] __asm__("s_0969af84");
extern const char s_0969afac[] __asm__("s_0969afac");
extern const char s_0969afdc[] __asm__("s_0969afdc");
extern const char s_0969b004[] __asm__("s_0969b004");
extern const char s_0969b02c[] __asm__("s_0969b02c");
extern const CHBTraceInfo d_09d00fd4 __asm__("d_09d00fd4");
extern const CHBTraceInfo d_09d0107c __asm__("d_09d0107c");
extern const char s_0969aec4[] __asm__("s_0969aec4");
extern const char s_0969aedc[] __asm__("s_0969aedc");
extern const char s_0969af0c[] __asm__("s_0969af0c");
extern const char s_0969af2c[] __asm__("s_0969af2c");
extern const char s_0969af48[] __asm__("s_0969af48");
extern const CHBTraceInfo d_09d00fc8 __asm__("d_09d00fc8");
extern const CHBTraceInfo d_09d01070 __asm__("d_09d01070");
extern const char s_0969ade0[] __asm__("s_0969ade0");
extern const char s_0969ae0c[] __asm__("s_0969ae0c");
extern const char s_0969ae3c[] __asm__("s_0969ae3c");
extern const char s_0969ae64[] __asm__("s_0969ae64");
extern const char s_0969ae88[] __asm__("s_0969ae88");

struct CDisplayOrder {
    CDisplayOrder();
    CDisplayOrder(const CDisplayOrder &o);
    int m_frame;
    int m_id;
};

class CDDPMsg;

int ddpSetTextLength(CDDPMsg *msg, int length) __asm__("FUN_088bc44c");
int ddpSetTextLine(CDDPMsg *msg, int line) __asm__("FUN_088bc48c");
int ddpSetTextHighlight(CDDPMsg *msg, int highlighted) __asm__("FUN_088bc4cc");
int ddpSetTextString(CDDPMsg *msg, CHBString *text) __asm__("FUN_088bc50c");
int ddpSend(CDDPMsg *msg, int flags) __asm__("FUN_08c5ae20");
CHBString ddTrimString(const CHBString &s, unsigned int max) __asm__("FUN_088bd528");

class CDDPProxy {
public:
    CDDPMsg *msgSetText() __asm__("FUN_09203f0e");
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
    void processSetStreetName(const CHBString &text, const int fromQueue) __asm__("FUN_088c2348");
    void requestSetStreetName(const CHBString &text) __asm__("FUN_088c24a8");
    void processSetDistanceToManeuver(const CHBString &text, const int fromQueue) __asm__("FUN_088c2124");
    void requestSetDistanceToManeuver(const CHBString &text) __asm__("FUN_088c2284");
    void processSetEstimatedTimeOfArrival(const CHBString &text, const int fromQueue) __asm__("FUN_088c1f04");
    void requestSetEstimatedTimeOfArrival(const CHBString &text) __asm__("FUN_088c2064");
    void processSetDistanceToDestination(const CHBString &text, const int fromQueue) __asm__("FUN_088c1ce4");
    void requestSetDistanceToDestination(const CHBString &text) __asm__("FUN_088c1e44");
    int isReadyToSend(int fromQueue) __asm__("FUN_088bd6b4");
    void addToQueue(CDisplayOrder *order) __asm__("FUN_088c0030");
    void setFrame(const int &frame) __asm__("FUN_088bcc84");
    void countTx() __asm__("FUN_088bca14");

    char m_pad0[0x80];
    int m_powerState;
    const int &powerState() const { return m_powerState; }
    char m_pad84[0x17c - 0x84];
    CDDPState m_state;
    char m_pad1a0[0x1fc - 0x17c - sizeof(CDDPState)];
    CHBString m_streetName;
    CHBString m_distToManeuver;
    CHBString m_eta;
    CHBString m_distToDest;
    char m_pad20c[0x228 - 0x20c];
    CDDPQueue m_queue;
    char m_pad22c[0x23c - 0x22c];
    int m_pending[40];
    void setPending(int id, const int &v) { m_pending[id] = v; }
};

void CDataDisplayPresCtrl::processSetStreetName(const CHBString &text, const int fromQueue)
{
    CHBTrace trace(&d_09d00fec);
    m_streetName = text;
    CDisplayOrder order;
    order.m_frame = 3;
    order.m_id = 15;
    if (!isReadyToSend(fromQueue)) {
        if (fromQueue == 0)
            addToQueue(&order);
        return;
    }
    int frame = 3;
    setFrame(frame);
    trace.info(s_0969b068);
    countTx();
    ddpSetTextLength(m_state.m_proxy->msgSetText(), (unsigned char)m_streetName.size());
    ddpSetTextLine(m_state.m_proxy->msgSetText(), 10);
    ddpSetTextHighlight(m_state.m_proxy->msgSetText(), 0);
    ddpSetTextString(m_state.m_proxy->msgSetText(), &m_streetName);
    ddpSend(m_state.m_proxy->msgSetText(), 0);
    if (fromQueue) {
        m_queue.remove(0, 0);
        setPending(15, 0);
        trace.info(s_0969b088);
    }
}

void CDataDisplayPresCtrl::requestSetStreetName(const CHBString &text)
{
    CHBTrace trace(&d_09d01094);
    if (text.length() == 0)
        trace.warning(s_0969b0c0);
    else if (trace.isEnabled(64))
        trace.debug(s_0969b0e8, text.c_str());
    if (powerState() == 2) {
        CHBString trimmed = ddTrimString(text, 45);
        processSetStreetName(trimmed, 0);
    } else {
        trace.warning(s_0969b10c);
    }
}

void CDataDisplayPresCtrl::processSetDistanceToManeuver(const CHBString &text, const int fromQueue)
{
    CHBTrace trace(&d_09d00fe0);
    m_distToManeuver = text;
    CDisplayOrder order;
    order.m_frame = 3;
    order.m_id = 16;
    if (!isReadyToSend(fromQueue)) {
        if (fromQueue == 0)
            addToQueue(&order);
        return;
    }
    int frame = 3;
    setFrame(frame);
    trace.info(s_0969af84);
    countTx();
    ddpSetTextLength(m_state.m_proxy->msgSetText(), (unsigned char)m_distToManeuver.size());
    ddpSetTextLine(m_state.m_proxy->msgSetText(), 11);
    ddpSetTextHighlight(m_state.m_proxy->msgSetText(), 0);
    ddpSetTextString(m_state.m_proxy->msgSetText(), &m_distToManeuver);
    ddpSend(m_state.m_proxy->msgSetText(), 0);
    if (fromQueue) {
        m_queue.remove(0, 0);
        setPending(16, 0);
        trace.info(s_0969afac);
    }
}

void CDataDisplayPresCtrl::requestSetDistanceToManeuver(const CHBString &text)
{
    CHBTrace trace(&d_09d01088);
    if (text.length() == 0)
        trace.info(s_0969afdc);
    else if (trace.isEnabled(64))
        trace.debug(s_0969b004, text.c_str());
    if (powerState() == 2) {
        CHBString trimmed = ddTrimString(text, 45);
        processSetDistanceToManeuver(trimmed, 0);
    } else {
        trace.warning(s_0969b02c);
    }
}

void CDataDisplayPresCtrl::processSetEstimatedTimeOfArrival(const CHBString &text, const int fromQueue)
{
    CHBTrace trace(&d_09d00fd4);
    m_eta = text;
    CDisplayOrder order;
    order.m_frame = 3;
    order.m_id = 17;
    if (!isReadyToSend(fromQueue)) {
        if (fromQueue == 0)
            addToQueue(&order);
        return;
    }
    int frame = 3;
    setFrame(frame);
    trace.info(s_0969aec4);
    countTx();
    ddpSetTextLength(m_state.m_proxy->msgSetText(), (unsigned char)m_eta.size());
    ddpSetTextLine(m_state.m_proxy->msgSetText(), 13);
    ddpSetTextHighlight(m_state.m_proxy->msgSetText(), 0);
    ddpSetTextString(m_state.m_proxy->msgSetText(), &m_eta);
    ddpSend(m_state.m_proxy->msgSetText(), 0);
    if (fromQueue) {
        m_queue.remove(0, 0);
        setPending(17, 0);
        trace.info(s_0969aedc);
    }
}

void CDataDisplayPresCtrl::requestSetEstimatedTimeOfArrival(const CHBString &text)
{
    CHBTrace trace(&d_09d0107c);
    if (text.length() == 0)
        trace.warning(s_0969af0c);
    else if (trace.isEnabled(64))
        trace.debug(s_0969af2c, text.c_str());
    if (powerState() == 2) {
        CHBString trimmed = ddTrimString(text, 45);
        processSetEstimatedTimeOfArrival(trimmed, 0);
    } else {
        trace.warning(s_0969af48);
    }
}

void CDataDisplayPresCtrl::processSetDistanceToDestination(const CHBString &text, const int fromQueue)
{
    CHBTrace trace(&d_09d00fc8);
    m_distToDest = text;
    CDisplayOrder order;
    order.m_frame = 3;
    order.m_id = 18;
    if (!isReadyToSend(fromQueue)) {
        if (fromQueue == 0)
            addToQueue(&order);
        return;
    }
    int frame = 3;
    setFrame(frame);
    trace.info(s_0969ade0);
    countTx();
    ddpSetTextLength(m_state.m_proxy->msgSetText(), (unsigned char)m_distToDest.size());
    ddpSetTextLine(m_state.m_proxy->msgSetText(), 12);
    ddpSetTextHighlight(m_state.m_proxy->msgSetText(), 0);
    ddpSetTextString(m_state.m_proxy->msgSetText(), &m_distToDest);
    ddpSend(m_state.m_proxy->msgSetText(), 0);
    if (fromQueue) {
        m_queue.remove(0, 0);
        setPending(18, 0);
        trace.info(s_0969ae0c);
    }
}

void CDataDisplayPresCtrl::requestSetDistanceToDestination(const CHBString &text)
{
    CHBTrace trace(&d_09d01070);
    if (text.length() == 0)
        trace.warning(s_0969ae3c);
    else if (trace.isEnabled(64))
        trace.debug(s_0969ae64, text.c_str());
    if (powerState() == 2) {
        CHBString trimmed = ddTrimString(text, 45);
        processSetDistanceToDestination(trimmed, 0);
    } else {
        trace.warning(s_0969ae88);
    }
}
