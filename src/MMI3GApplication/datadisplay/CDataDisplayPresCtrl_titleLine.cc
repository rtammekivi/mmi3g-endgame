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

extern const CHBTraceInfo d_09d00fb0 __asm__("d_09d00fb0");
extern const CHBTraceInfo d_09d01058 __asm__("d_09d01058");
extern const char s_0969a880[] __asm__("s_0969a880");
extern const char s_0969a8a0[] __asm__("s_0969a8a0");
extern const char s_0969a8b8[] __asm__("s_0969a8b8");
extern const char s_0969a8e0[] __asm__("s_0969a8e0");
extern const char s_0969a900[] __asm__("s_0969a900");
extern const char s_0969a934[] __asm__("s_0969a934");
extern const char s_0969a95c[] __asm__("s_0969a95c");
extern const char s_0969a980[] __asm__("s_0969a980");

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
    char m_pad32[48 - 32];
    int m_stateDirty;
    int m_listDirty;
};

struct CDDPFrameInfo {
    char m_pad0[0x6c];
    int m_powerState;
    char m_pad70[0x90 - 0x70];
    signed char m_frame;
    signed char frame() const { return m_frame; }
};

class CDDPQueue {
public:
    void remove(int from, int to) __asm__("FUN_088bf5c0");
};

class CDataDisplayPresCtrl {
public:
    void processSetTitleLine(const CHBString &title, const int fromQueue) __asm__("FUN_088c124c");
    void requestSetTitleLine(const CHBString &title) __asm__("FUN_088c1430");
    int isReadyToSend(int fromQueue) __asm__("FUN_088bd6b4");
    void addToQueue(CDisplayOrder *order) __asm__("FUN_088c0030");
    void setFrame(const int &frame) __asm__("FUN_088bcc84");
    void countTx() __asm__("FUN_088bca14");
    int titleLine() __asm__("FUN_088bc95c");

    char m_pad0[20];
    CDDPFrameInfo m_frameInfo;
    const int &powerState() const { return m_frameInfo.m_powerState; }
    char m_pad_b0[0x17c - 20 - sizeof(CDDPFrameInfo)];
    CDDPState m_state;
    char m_pad1b4[0x1bc - 0x17c - sizeof(CDDPState)];
    CHBString m_title;
    char m_pad1c0[0x228 - 0x1c0];
    CDDPQueue m_queue;
    char m_pad22c[0x23c - 0x22c];
    int m_pending[40];
    void setPending(int id, const int &v) { m_pending[id] = v; }
};

void CDataDisplayPresCtrl::processSetTitleLine(const CHBString &title, const int fromQueue)
{
    CHBTrace trace(&d_09d00fb0);
    m_title = title;
    CDisplayOrder order;
    order.m_frame = 0;
    order.m_id = 21;
    if (m_frameInfo.frame() == 2) {
        trace.info(s_0969a880);
        m_state.m_stateDirty = 1;
    } else if (m_frameInfo.frame() == 1) {
        trace.info(s_0969a8a0);
        m_state.m_listDirty = 1;
    } else {
        trace.warning(s_0969a8b8);
        return;
    }
    if (!isReadyToSend(fromQueue)) {
        if (fromQueue == 0)
            addToQueue(&order);
        return;
    }
    if (m_frameInfo.frame() == 2) {
        int frame = 1;
        setFrame(frame);
    } else {
        int frame = 2;
        setFrame(frame);
    }
    trace.info(s_0969a8e0);
    countTx();
    ddpSetTextLength(m_state.m_proxy->msgSetText(), (unsigned char)m_title.size());
    ddpSetTextLine(m_state.m_proxy->msgSetText(), titleLine());
    ddpSetTextHighlight(m_state.m_proxy->msgSetText(), 0);
    ddpSetTextString(m_state.m_proxy->msgSetText(), &m_title);
    ddpSend(m_state.m_proxy->msgSetText(), 0);
    if (fromQueue) {
        m_queue.remove(0, 0);
        setPending(21, 0);
        trace.info(s_0969a900);
    }
}

void CDataDisplayPresCtrl::requestSetTitleLine(const CHBString &title)
{
    CHBTrace trace(&d_09d01058);
    if (title.length() == 0)
        trace.warning(s_0969a934);
    if (powerState() == 2) {
        if (trace.isEnabled(64))
            trace.debug(s_0969a95c, title.c_str());
        CHBString trimmed = ddTrimString(title, 45);
        processSetTitleLine(trimmed, 0);
    } else {
        trace.warning(s_0969a980);
    }
}
