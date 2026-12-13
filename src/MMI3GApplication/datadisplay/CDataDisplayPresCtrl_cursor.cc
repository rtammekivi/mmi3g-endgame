/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CDisplayOrderC1Ev=0x088bc9e0 */

struct CHBTraceInfo;

class CHBTrace {
public:
    CHBTrace(const CHBTraceInfo *info);
    ~CHBTrace();
    void warning(const char *fmt, ...) __asm__("FUN_08079d18");
    void info(const char *fmt, ...) __asm__("FUN_08079ddc");

private:
    const CHBTraceInfo *m_info;
};

extern const CHBTraceInfo d_09d00f98 __asm__("d_09d00f98");
extern const CHBTraceInfo d_09d01040 __asm__("d_09d01040");
extern const char s_0969a0e8[] __asm__("s_0969a0e8");
extern const char s_0969a104[] __asm__("s_0969a104");
extern const char s_0969a134[] __asm__("s_0969a134");
extern const char s_0969a150[] __asm__("s_0969a150");
extern const char s_0969a184[] __asm__("s_0969a184");
extern const char s_0969a1b8[] __asm__("s_0969a1b8");
extern const char s_0969a1ec[] __asm__("s_0969a1ec");
extern const char s_0969a220[] __asm__("s_0969a220");
extern const char s_0969a240[] __asm__("s_0969a240");
extern const char s_0969a260[] __asm__("s_0969a260");
extern const char s_0969a280[] __asm__("s_0969a280");
extern const char s_0969a2a0[] __asm__("s_0969a2a0");
extern const char s_0969a2d8[] __asm__("s_0969a2d8");
extern const char s_0969a30c[] __asm__("s_0969a30c");
extern const char s_0969a340[] __asm__("s_0969a340");
extern const char s_0969a374[] __asm__("s_0969a374");
extern const char s_0969a3a8[] __asm__("s_0969a3a8");
extern const char s_0969a3dc[] __asm__("s_0969a3dc");
extern const char s_0969a410[] __asm__("s_0969a410");
extern const char s_0969a444[] __asm__("s_0969a444");
extern const char s_0969a47c[] __asm__("s_0969a47c");
extern const char s_0969a4b0[] __asm__("s_0969a4b0");
extern const char s_0969a4e4[] __asm__("s_0969a4e4");
extern const char s_0969a518[] __asm__("s_0969a518");
extern const char s_0969a538[] __asm__("s_0969a538");

struct CDisplayOrder {
    CDisplayOrder();
    CDisplayOrder(const CDisplayOrder &o);
    int m_frame;
    int m_id;
};

class CDDPMsg;

int ddpSetCursorLine(CDDPMsg *msg, int line) __asm__("FUN_088bc590");
int ddpSetCursorArrows(CDDPMsg *msg, int arrows) __asm__("FUN_088bc5d4");
int ddpSend(CDDPMsg *msg, int flags) __asm__("FUN_08c5ae20");
int ddpCursorLine(const int &line) __asm__("FUN_088bcb6c");
int ddpArrows(int up, int down) __asm__("FUN_088bcba4");

class CDDPProxy {
public:
    CDDPMsg *msgSetCursor() __asm__("FUN_09203f36");
};

struct CDDPState {
    char m_pad0[28];
    CDDPProxy *m_proxy;
    char m_pad32[52 - 32];
    int m_listDirty;
};

struct CDDPCursor {
    char m_pad0[16];
    int m_line;
    int m_show;
    int m_up;
    int m_down;
};

class CDDPQueue {
public:
    void remove(int from, int to) __asm__("FUN_088bf5c0");
};

class CDataDisplayPresCtrl {
public:
    void processSetCursor(const int &line, const int &show, const int &up, const int &down, const int fromQueue) __asm__("FUN_088c0948");
    void requestSetCursor(const int &line, const int &show, const int &up, const int &down) __asm__("FUN_088c0ad8");
    int isReadyToSend(int fromQueue) __asm__("FUN_088bd6b4");
    void addToQueue(CDisplayOrder *order) __asm__("FUN_088c0030");
    void setFrame(const int &frame) __asm__("FUN_088bcc84");
    void countTx() __asm__("FUN_088bca14");

    char m_pad0[0x80];
    int m_powerState;
    const int &powerState() const { return m_powerState; }
    char m_pad84[0x17c - 0x84];
    CDDPState m_state;
    char m_pad1b4[0x1fc - 0x17c - sizeof(CDDPState)];
    CDDPCursor m_cursor;
    char m_pad21c[0x228 - 0x1fc - sizeof(CDDPCursor)];
    CDDPQueue m_queue;
    char m_pad22c[0x23c - 0x22c];
    int m_pending[40];
    void setPending(int id, const int &v) { m_pending[id] = v; }
};

void CDataDisplayPresCtrl::processSetCursor(const int &line, const int &show, const int &up, const int &down, const int fromQueue)
{
    CHBTrace trace(&d_09d00f98);
    m_cursor.m_line = line;
    m_cursor.m_show = show;
    m_cursor.m_up = up;
    m_cursor.m_down = down;
    m_state.m_listDirty = 1;
    CDisplayOrder order;
    order.m_frame = 2;
    order.m_id = 26;
    if (!isReadyToSend(fromQueue)) {
        if (fromQueue == 0)
            addToQueue(&order);
        return;
    }
    int frame = 2;
    setFrame(frame);
    trace.info(s_0969a0e8);
    countTx();
    if (show)
        ddpSetCursorLine(m_state.m_proxy->msgSetCursor(), ddpCursorLine(line));
    else
        ddpSetCursorLine(m_state.m_proxy->msgSetCursor(), 0);
    ddpSetCursorArrows(m_state.m_proxy->msgSetCursor(), ddpArrows(up, down));
    ddpSend(m_state.m_proxy->msgSetCursor(), 0);
    if (fromQueue) {
        m_queue.remove(0, 0);
        setPending(26, 0);
        trace.info(s_0969a104);
    }
}

void CDataDisplayPresCtrl::requestSetCursor(const int &line, const int &show, const int &up, const int &down)
{
    CHBTrace trace(&d_09d01040);
    trace.info(s_0969a134);
    if (powerState() == 2) {
        if (line == 1) {
            if (show) {
                if (up) {
                    if (down)
                        trace.info(s_0969a150);
                    else
                        trace.info(s_0969a184);
                } else {
                    if (down)
                        trace.info(s_0969a1b8);
                    else
                        trace.info(s_0969a1ec);
                }
            } else {
                if (up) {
                    if (down)
                        trace.info(s_0969a220);
                    else
                        trace.info(s_0969a240);
                } else {
                    if (down)
                        trace.info(s_0969a260);
                    else
                        trace.info(s_0969a280);
                }
            }
        } else if (line == 2) {
            if (show) {
                if (up) {
                    if (down)
                        trace.info(s_0969a2a0);
                    else
                        trace.info(s_0969a2d8);
                } else {
                    if (down)
                        trace.info(s_0969a30c);
                    else
                        trace.info(s_0969a340);
                }
            } else {
                if (up) {
                    if (down)
                        trace.info(s_0969a220);
                    else
                        trace.info(s_0969a240);
                } else {
                    if (down)
                        trace.info(s_0969a260);
                    else
                        trace.info(s_0969a280);
                }
            }
        } else if (line == 3) {
            if (show) {
                if (up) {
                    if (down)
                        trace.info(s_0969a374);
                    else
                        trace.info(s_0969a3a8);
                } else {
                    if (down)
                        trace.info(s_0969a3dc);
                    else
                        trace.info(s_0969a410);
                }
            } else {
                if (up) {
                    if (down)
                        trace.info(s_0969a220);
                    else
                        trace.info(s_0969a240);
                } else {
                    if (down)
                        trace.info(s_0969a260);
                    else
                        trace.info(s_0969a280);
                }
            }
        } else if (line == 4) {
            if (show) {
                if (up) {
                    if (down)
                        trace.info(s_0969a444);
                    else
                        trace.info(s_0969a47c);
                } else {
                    if (down)
                        trace.info(s_0969a4b0);
                    else
                        trace.info(s_0969a4e4);
                }
            } else {
                if (up) {
                    if (down)
                        trace.info(s_0969a220);
                    else
                        trace.info(s_0969a240);
                } else {
                    if (down)
                        trace.info(s_0969a260);
                    else
                        trace.info(s_0969a280);
                }
            }
        } else {
            trace.warning(s_0969a518);
            return;
        }
        processSetCursor(line, show, up, down, 0);
    } else {
        trace.warning(s_0969a538);
    }
}
