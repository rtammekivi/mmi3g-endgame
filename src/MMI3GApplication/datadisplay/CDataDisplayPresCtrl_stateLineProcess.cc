/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-follow-jumps */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CDisplayOrderC1Ev=0x088bc9e0 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZZN20CDataDisplayPresCtrl19processSetStateLineERK9CHBStringRKiiE6center=0x09d01178 _ZGVZN20CDataDisplayPresCtrl19processSetStateLineERK9CHBStringRKiiE6center=0x09d01158 _ZZN20CDataDisplayPresCtrl19processSetStateLineERK9CHBStringRKiiE8complete=0x09d0117c _ZGVZN20CDataDisplayPresCtrl19processSetStateLineERK9CHBStringRKiiE8complete=0x09d01150 __tcf_0=0x088bcafc __tcf_1=0x088bcb18 atexit=0x0804bfac */

struct CHBTraceInfo;

class CHBTrace {
public:
    CHBTrace(const CHBTraceInfo *info);
    ~CHBTrace();
    void error(const char *fmt, ...) __asm__("FUN_08079c54");
    void warning(const char *fmt, ...) __asm__("FUN_08079d18");
    void info(const char *fmt, ...) __asm__("FUN_08079ddc");
    bool isEnabled(int level) __asm__("FUN_080796b0");
    void debug(const char *fmt, ...) __asm__("FUN_08079b9c");

private:
    const CHBTraceInfo *m_info;
};

extern char hbEmptyString[] __asm__("d_09a31390");

class CHBString {
public:
    CHBString() : m_p(hbEmptyString) {}
    CHBString(const char *s);
    ~CHBString();
    CHBString &operator=(const char *s) __asm__("FUN_0806a1b8");
    bool operator!=(const CHBString &s) const __asm__("FUN_0813706c");
    CHBString &operator=(const CHBString &s) __asm__("FUN_080641d0");
    const char *c_str() const { return m_p + 17; }
    unsigned int size() const { return *(unsigned int *)(m_p + 8); }
    unsigned int length() const { return *(unsigned int *)(m_p + 12); }

private:
    char *m_p;
};

extern const CHBTraceInfo d_09d00fbc __asm__("d_09d00fbc");
extern const char d_096997b8[] __asm__("d_096997b8");
extern const char s_0969a9b0[] __asm__("s_0969a9b0");
extern const char s_0969a9d4[] __asm__("s_0969a9d4");
extern const char s_0969a9fc[] __asm__("s_0969a9fc");
extern const char s_0969aa24[] __asm__("s_0969aa24");
extern const char s_0969aa48[] __asm__("s_0969aa48");
extern const char s_0969aa68[] __asm__("s_0969aa68");
extern const char s_0969aa88[] __asm__("s_0969aa88");
extern const char s_0969aa90[] __asm__("s_0969aa90");
extern const char s_0969aa98[] __asm__("s_0969aa98");
extern const char s_0969aae4[] __asm__("s_0969aae4");
extern const char s_0969aaec[] __asm__("s_0969aaec");
extern const char s_0969aaf8[] __asm__("s_0969aaf8");
extern const char s_0969ab44[] __asm__("s_0969ab44");
extern const char s_0969ab58[] __asm__("s_0969ab58");
extern const char s_0969ab7c[] __asm__("s_0969ab7c");
extern const char s_0969ab90[] __asm__("s_0969ab90");
extern const char s_0969abb4[] __asm__("s_0969abb4");
extern const char s_0969abd4[] __asm__("s_0969abd4");
extern const char s_0969ac18[] __asm__("s_0969ac18");
extern const char s_0969ac30[] __asm__("s_0969ac30");
extern const char s_0969ac54[] __asm__("s_0969ac54");
extern const char s_0969ac74[] __asm__("s_0969ac74");
extern const char s_0969ac80[] __asm__("s_0969ac80");
extern const char s_0969ac90[] __asm__("s_0969ac90");
extern const char s_0969aca4[] __asm__("s_0969aca4");
extern const char s_096997e4[] __asm__("s_096997e4");

CHBString ddTrimString(const CHBString &s, unsigned int max) __asm__("FUN_088bd528");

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
int ddpSetTextString(CDDPMsg *msg, const CHBString *text) __asm__("FUN_088bc50c");
int ddpSend(CDDPMsg *msg, int flags) __asm__("FUN_08c5ae20");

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
    CHBString m_stateLineText;
    int m_stateLineKind;
};

class CDDPQueue {
public:
    void remove(int from, int to) __asm__("FUN_088bf5c0");
};

class CDataDisplayPresCtrl {
public:
    void processSetStateLine(const CHBString &text, const int &kind, const int fromQueue) __asm__("FUN_088c14ec");
    void requestSetStateLine(const CHBString &text, const int &kind) __asm__("FUN_088c1b98");
    int titleLine() __asm__("FUN_088bc95c");
    int isReadyToSend(int fromQueue) __asm__("FUN_088bd6b4");
    void addToQueue(CDisplayOrder *order) __asm__("FUN_088c0030");
    void setFrame(const int &frame) __asm__("FUN_088bcc84");
    void countTx() __asm__("FUN_088bca14");

    char m_pad0[0x80];
    int m_powerState;
    const int &powerState() const { return m_powerState; }
    char m_pad84[0x17c - 0x84];
    CDDPState m_state;
    char m_pad1bc[0x1e0 - 0x17c - sizeof(CDDPState)];
    CHBString m_fieldStrength;
    char m_pad1e4[0x228 - 0x1e4];
    CDDPQueue m_queue;
    char m_pad22c[0x23c - 0x22c];
    int m_pending[39];
    char m_pad2d8[0x2da - 0x2d8];
    unsigned char m_numFreeElems;
    void setPending(int id, const int &v) { m_pending[id] = v; }
};

void CDataDisplayPresCtrl::processSetStateLine(const CHBString &text, const int &kind, const int fromQueue)
{
    CHBTrace trace(&d_09d00fbc);
    static CHBString center;
    static CHBString complete;
    CDisplayOrder order;
    order.m_frame = 1;
    if (kind == 1) {
        trace.info(s_0969a9b0, fromQueue ? s_096997e4 : d_096997b8);
        order.m_id = 19;
    } else {
        trace.info(s_0969a9d4, fromQueue ? s_096997e4 : d_096997b8);
        order.m_id = 20;
    }
    unsigned char additional = 0;
    if (kind != m_state.m_stateLineKind) {
        trace.info(s_0969a9fc, kind, m_state.m_stateLineKind);
        if (kind == 1 && m_state.m_stateLineText != CHBString(d_096997b8)) {
            trace.info(s_0969aa24);
            additional = 1;
        } else if (kind == 2) {
            if (m_state.m_stateLineText != CHBString(d_096997b8)) {
                additional = 1;
                trace.info(s_0969aa48);
            }
            if (m_fieldStrength != CHBString(d_096997b8)) {
                additional++;
                trace.info(s_0969aa68);
            }
        }
    }
    if (!isReadyToSend(fromQueue) || m_numFreeElems <= additional + 1) {
        trace.info(s_0969aa98, m_numFreeElems, additional, fromQueue ? s_0969aa88 : s_0969aa90);
        if (!fromQueue) {
            trace.info(s_0969aaf8, kind == 1 ? s_0969aae4 : s_0969aaec, text.c_str());
            if (kind == 1)
                center = text;
            else if (kind == 2)
                complete = text;
            addToQueue(&order);
        }
        return;
    }
    int frame = 1;
    setFrame(frame);
    if (kind != m_state.m_stateLineKind) {
        trace.info(s_0969ab44);
        if (kind == 1 && m_state.m_stateLineText != CHBString(d_096997b8)) {
            trace.info(s_0969ab58);
            countTx();
            ddpSetTextLength(m_state.m_proxy->msgSetText(), 0);
            ddpSetTextLine(m_state.m_proxy->msgSetText(), 1);
            ddpSetTextHighlight(m_state.m_proxy->msgSetText(), 0);
            ddpSetTextString(m_state.m_proxy->msgSetText(), &CHBString(d_096997b8));
            ddpSend(m_state.m_proxy->msgSetText(), 0);
        } else if (kind == 2) {
            trace.info(s_0969ab7c);
            if (m_state.m_stateLineText != CHBString(d_096997b8)) {
                trace.info(s_0969ab90);
                countTx();
                ddpSetTextLength(m_state.m_proxy->msgSetText(), 0);
                ddpSetTextLine(m_state.m_proxy->msgSetText(), 3);
                ddpSetTextHighlight(m_state.m_proxy->msgSetText(), 0);
                ddpSetTextString(m_state.m_proxy->msgSetText(), &CHBString(d_096997b8));
                ddpSend(m_state.m_proxy->msgSetText(), 0);
            }
            if (m_fieldStrength != CHBString(d_096997b8)) {
                trace.info(s_0969abb4);
                m_fieldStrength = d_096997b8;
                countTx();
                ddpSetTextLength(m_state.m_proxy->msgSetText(), 0);
                ddpSetTextLine(m_state.m_proxy->msgSetText(), 4);
                ddpSetTextHighlight(m_state.m_proxy->msgSetText(), 0);
                ddpSetTextString(m_state.m_proxy->msgSetText(), &CHBString(d_096997b8));
                ddpSend(m_state.m_proxy->msgSetText(), 0);
            }
        }
    }
    if (fromQueue) {
        const char *saved;
        const char *name;
        if (kind == 1)
            saved = center.c_str();
        else {
            saved = complete.c_str();
            name = s_0969aaec;
        }
        if (kind == 1)
            name = s_0969aae4;
        trace.info(s_0969abd4, name, saved);
        if (kind == 1)
            m_state.m_stateLineText = center;
        else if (kind == 2)
            m_state.m_stateLineText = complete;
    } else {
        trace.info(s_0969ac18, text.c_str());
        m_state.m_stateLineText = text;
    }
    trace.info(s_0969ac30, m_state.m_stateLineKind, kind);
    m_state.m_stateLineKind = kind;
    m_state.m_stateDirty = 1;
    trace.info(s_0969ac54);
    ddpSetTextLength(m_state.m_proxy->msgSetText(), (unsigned char)m_state.m_stateLineText.size());
    if (kind == 1) {
        trace.info(s_0969ac74);
        ddpSetTextLine(m_state.m_proxy->msgSetText(), 3);
    } else if (kind == 2) {
        trace.info(s_0969ac80);
        ddpSetTextLine(m_state.m_proxy->msgSetText(), 1);
    } else {
        trace.error(s_0969ac90);
        return;
    }
    trace.info(s_0969ac54);
    countTx();
    ddpSetTextHighlight(m_state.m_proxy->msgSetText(), 0);
    ddpSetTextString(m_state.m_proxy->msgSetText(), &m_state.m_stateLineText);
    ddpSend(m_state.m_proxy->msgSetText(), 0);
    if (fromQueue) {
        m_queue.remove(0, 0);
        setPending(order.m_id, 0);
        trace.info(s_0969aca4);
    }
}
