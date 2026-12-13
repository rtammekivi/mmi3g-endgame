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

private:
    char *m_p;
};

extern const CHBTraceInfo d_09d00fa4 __asm__("d_09d00fa4");
extern const CHBTraceInfo d_09d0104c __asm__("d_09d0104c");
extern const char d_096997ec[] __asm__("d_096997ec");
extern const char s_0969a568[] __asm__("s_0969a568");
extern const char s_0969a58c[] __asm__("s_0969a58c");
extern const char s_0969a59c[] __asm__("s_0969a59c");
extern const char s_0969a5c4[] __asm__("s_0969a5c4");
extern const char s_0969a5e4[] __asm__("s_0969a5e4");
extern const char s_0969a5e8[] __asm__("s_0969a5e8");
extern const char s_0969a5ec[] __asm__("s_0969a5ec");
extern const char s_0969a618[] __asm__("s_0969a618");
extern const char s_0969a654[] __asm__("s_0969a654");
extern const char s_0969a678[] __asm__("s_0969a678");
extern const char s_0969a6ac[] __asm__("s_0969a6ac");
extern const char s_0969a6e4[] __asm__("s_0969a6e4");
extern const char s_0969a718[] __asm__("s_0969a718");
extern const char s_0969a750[] __asm__("s_0969a750");
extern const char s_0969a784[] __asm__("s_0969a784");
extern const char s_0969a7bc[] __asm__("s_0969a7bc");
extern const char s_0969a7f0[] __asm__("s_0969a7f0");
extern const char s_0969a828[] __asm__("s_0969a828");
extern const char s_0969a84c[] __asm__("s_0969a84c");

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
int ddpListLine(const int &line) __asm__("FUN_088bcb34");
CHBString ddTrimString(const CHBString &s, unsigned int max) __asm__("FUN_088bd528");

class CDDPProxy {
public:
    CDDPMsg *msgSetText() __asm__("FUN_09203f0e");
};

struct CDDPState {
    char m_pad0[28];
    CDDPProxy *m_proxy;
    char m_pad32[52 - 32];
    int m_listDirty;
};

struct CDDPListLine {
    CHBString m_text;
    int m_highlighted;
};

class CDDPQueue {
public:
    void remove(int from, int to) __asm__("FUN_088bf5c0");
};

class CDataDisplayPresCtrl {
public:
    void processSetTextInList(const CHBString &text, const int &line, const int &highlighted, const int fromQueue) __asm__("FUN_088c0dc8");
    void requestSetTextInList(const CHBString &text, const int &line, const int &highlighted) __asm__("FUN_088c1060");
    int isReadyToSend(int fromQueue) __asm__("FUN_088bd6b4");
    void addToQueue(CDisplayOrder *order) __asm__("FUN_088c0030");
    void setFrame(const int &frame) __asm__("FUN_088bcc84");
    void countTx() __asm__("FUN_088bca14");

    char m_pad0[0x80];
    int m_powerState;
    const int &powerState() const { return m_powerState; }
    char m_pad84[0x17c - 0x84];
    CDDPState m_state;
    char m_pad1b4[0x1c0 - 0x17c - sizeof(CDDPState)];
    CDDPListLine m_list[4];
    char m_pad1e0[0x228 - 0x1e0];
    CDDPQueue m_queue;
    char m_pad22c[0x23c - 0x22c];
    int m_pending[40];
    void setPending(int id, const int &v) { m_pending[id] = v; }
};

void CDataDisplayPresCtrl::processSetTextInList(const CHBString &text, const int &line, const int &highlighted, const int fromQueue)
{
    CHBTrace trace(&d_09d00fa4);
    m_state.m_listDirty = 1;
    CDisplayOrder order;
    int idx;
    switch (line) {
    case 1:
        idx = 0;
        order.m_id = 22;
        break;
    case 2:
        idx = 1;
        order.m_id = 23;
        break;
    case 3:
        idx = 2;
        order.m_id = 24;
        break;
    case 4:
        idx = 3;
        order.m_id = 25;
        break;
    default:
        trace.warning(s_0969a568);
        return;
    }
    order.m_frame = 2;
    if (!fromQueue) {
        m_list[idx].m_text = text;
        m_list[idx].m_highlighted = highlighted;
    }
    if (trace.isEnabled(64))
        trace.debug(s_0969a59c, idx + 1, m_list[idx].m_text.c_str(), m_list[0].m_highlighted ? s_0969a58c : d_096997ec);
    if (!isReadyToSend(fromQueue)) {
        if (fromQueue == 0)
            addToQueue(&order);
        return;
    }
    int frame = 2;
    setFrame(frame);
    trace.info(s_0969a5c4);
    countTx();
    ddpSetTextLength(m_state.m_proxy->msgSetText(), (unsigned char)m_list[idx].m_text.size());
    ddpSetTextLine(m_state.m_proxy->msgSetText(), ddpListLine(line));
    ddpSetTextHighlight(m_state.m_proxy->msgSetText(), m_list[idx].m_highlighted);
    ddpSetTextString(m_state.m_proxy->msgSetText(), &m_list[idx].m_text);
    ddpSend(m_state.m_proxy->msgSetText(), 0);
    if (trace.isEnabled(64))
        trace.debug(s_0969a5ec, idx, m_list[idx].m_text.c_str(), highlighted ? s_0969a5e4 : s_0969a5e8);
    if (fromQueue) {
        m_queue.remove(0, 0);
        setPending(order.m_id, 0);
        trace.info(s_0969a618, idx + 1);
    }
}

void CDataDisplayPresCtrl::requestSetTextInList(const CHBString &text, const int &line, const int &highlighted)
{
    CHBTrace trace(&d_09d0104c);
    if (powerState() == 2) {
        if (trace.isEnabled(64))
            trace.debug(s_0969a654, text.c_str());
        if (line == 1) {
            if (highlighted) {
                if (trace.isEnabled(64))
                    trace.debug(s_0969a678, text.c_str());
            } else {
                if (trace.isEnabled(64))
                    trace.debug(s_0969a6ac, text.c_str());
            }
        } else if (line == 2) {
            if (highlighted) {
                if (trace.isEnabled(64))
                    trace.debug(s_0969a6e4, text.c_str());
            } else {
                if (trace.isEnabled(64))
                    trace.debug(s_0969a718, text.c_str());
            }
        } else if (line == 3) {
            if (highlighted) {
                if (trace.isEnabled(64))
                    trace.debug(s_0969a750, text.c_str());
            } else {
                if (trace.isEnabled(64))
                    trace.debug(s_0969a784, text.c_str());
            }
        } else if (line == 4) {
            if (highlighted) {
                if (trace.isEnabled(64))
                    trace.debug(s_0969a7bc, text.c_str());
            } else {
                if (trace.isEnabled(64))
                    trace.debug(s_0969a7f0, text.c_str());
            }
        } else {
            trace.warning(s_0969a828);
            return;
        }
        CHBString trimmed = ddTrimString(text, 45);
        processSetTextInList(trimmed, line, highlighted, 0);
    } else {
        trace.warning(s_0969a84c);
    }
}
