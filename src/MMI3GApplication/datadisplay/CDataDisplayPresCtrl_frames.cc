/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CDDVisibilitiesC1Ev=0x0917112c _ZN15CDDVisibilitiesD1Ev=0x0917115c */
struct CHBTraceInfo;

class CHBTrace {
public:
    CHBTrace(const CHBTraceInfo *info);
    ~CHBTrace();
    void error(const char *fmt, ...) __asm__("FUN_08079c54");
    void warning(const char *fmt, ...) __asm__("FUN_08079d18");
    void info(const char *fmt, ...) __asm__("FUN_08079ddc");
    bool isEnabled(int level) __asm__("FUN_080796b0");
    void notice(const char *fmt, ...) __asm__("FUN_08079ae4");

private:
    const CHBTraceInfo *m_info;
};

class CHBByteArray {
public:
    int count() const { return m_count; }
    const char &operator[](int i) const __asm__("FUN_08085ec0");
    char &operator[](int i) __asm__("FUN_08085ef4");
    CHBByteArray &operator=(const CHBByteArray &o) __asm__("FUN_08086194");

private:
    int m_count;
    unsigned char *m_data;
};

class CDDProperty {
public:
    int setManeuverLength(unsigned char n) __asm__("FUN_088bc38c");
    int setManeuver(const void *data) __asm__("FUN_088bc3cc");
    int setStyle(int style) __asm__("FUN_088bc54c");
    int setFrame(int frame) __asm__("FUN_088bc2c0");
    int setCommand(int cmd) __asm__("FUN_088bc304");
};

class CDDFBlockProxy {
public:
    CDDProperty *maneuverProperty() __asm__("FUN_09203ed2");
    CDDProperty *styleProperty() __asm__("FUN_09203f22");
    CDDProperty *frameStatus() __asm__("FUN_09203eaa");
    class CDDFrameRequest *frameRequest() __asm__("FUN_09203e96");
    class CDDVersion *version() __asm__("FUN_09203e82");
};

int ddSend(CDDProperty *p, int flag) __asm__("FUN_08c5ae20");

class CDDPowerStatus {
public:
    CDDPowerStatus(const CDDPowerStatus &other);
    ~CDDPowerStatus();

    int m_0;
    int m_klemme15;
    int m_8;
    int m_12;
};

struct CDDState {
    int m_main;
    int m_init;
};

struct CDDNotification {
    char m_pad0[8];
    int m_versionArrived;
    int m_frameArrived;
};

struct CDDValidity {
    int m_value;
    int m_4;
};

struct CDDPowerManagement {
    const int &powerState() const { return m_state; }

    char m_pad0[100];
    int m_state;
    int m_validity;
};

struct CDDCarService {
    char m_pad0[0xbc];
    CDDPowerStatus m_clamp;
    char m_padcc[0x12c - 0xcc];
    int m_validity;
};

struct CDDOnOff {
    char m_pad0[120];
    int m_state;
    char m_pad7c[176 - 124];
    CDDValidity m_validity;
};

class CDDFBlock {
public:
    CDDFBlockProxy *proxy() const { return m_proxy; }

    char m_pad0[28];
    CDDFBlockProxy *m_proxy;
    CDDPowerManagement *m_power;
    CDDCarService *m_carService;
    CDDOnOff *m_onOff;
    int m_activeFrame;
    int m_isStateLineChanged;
    int m_isListItemChanged;
};

class CHBString {
public:
    CHBString &operator=(const CHBString &s) __asm__("FUN_080641d0");
    const char *c_str() const { return m_p + 17; }

private:
    char *m_p;
};

struct CDDListLine {
    CHBString m_text;
    int m_highlighted;
};

struct CDDQueueElement {
    CDDQueueElement() { init(); }
    ~CDDQueueElement() {}
    void init() __asm__("FUN_088bc9e0");
    int m_frame;
    int m_order;
};

class CDDQueue {
public:
    void remove(int from, int to) __asm__("FUN_088bf5c0");
    CDDQueueElement *at(int i) __asm__("FUN_088bef50");
    void clear() __asm__("FUN_088bfcfc");
    int size() const { return m_size; }

    int m_size;
};

class CDDFrameValidity {
public:
    int isValid(int f) const { return m_state[f] == 2; }
    int m_state[3];
};

class CDDPresCtrlBase {
public:
    virtual void b0();
    char m_pad4[16];
};

class CDDDisplayHandler {
public:
    virtual void h0();
    virtual void h1();
    virtual void h2();
    virtual void h3();
    virtual void processEvent(const int &event);
    virtual void setVersion(const class CDDVersionInfo &info);
    virtual void setStateLineFrame(signed char value);
    virtual void setListFrame(signed char value);
    virtual void setStateLine(class CDDVisibilities &v);
    virtual void setList(class CDDVisibilities &v);
    virtual void setRGI(class CDDVisibilities &v);
    virtual void h11();
    virtual void h12();
    virtual void h13();
    virtual void h14();
    virtual void h15();
    virtual void h16();
    virtual void h17();
    virtual void h18();
    virtual void h19();
    virtual void h20();
    virtual void h21();
    virtual void h22();
    virtual void h23();
    virtual void h24();
    virtual void setDsiState(const int &state);
    const int &powerState() const { return m_powerState; }
    const int &stlValidity() const { return m_stlValidity; }
    const int &listValidity() const { return m_listValidity; }
    const int &rgiValidity() const { return m_rgiValidity; }

    char m_pad4[104];
    int m_powerState;
    char m_pad70[0x94 - 0x70];
    int m_stlValidity;
    int m_stl4;
    int m_listValidity;
    int m_list4;
    int m_rgiValidity;
};

class CDataDisplayPresCtrl : public CDDPresCtrlBase, public CDDDisplayHandler {
public:
    void processSetDistanceBar(const signed char &percent, int fromQueue) __asm__("FUN_088c2568");
    void requestSetDistanceBar(const signed char &percent) __asm__("FUN_088c292c");
    void processSetManeuver(const CHBByteArray &maneuver, int fromQueue) __asm__("FUN_088c29a4");
    void requestSetManeuver(const CHBByteArray &maneuver) __asm__("FUN_088c2b98");
    void processSetStyle(const int &style, int fromQueue) __asm__("FUN_088c2d04");
    void requestSetStyle(const int &style) __asm__("FUN_088c2e34");
    int canSendToFBlock(int fromQueue) __asm__("FUN_088bd6b4");
    void storeToVector(const CDDQueueElement &e) __asm__("FUN_088c0030");
    void activateFrame(const int &frame) __asm__("FUN_088bcc84");
    void useFBlockSlot() __asm__("FUN_088bca14");
    void processHideFrame(const int &frame, int fromQueue) __asm__("FUN_088c2f40");
    void startTimer(int id, int ms) __asm__("FUN_088bd5ac");
    void hideAllFrames() __asm__("FUN_088c3298");
    void processCombiSwitchOff() __asm__("FUN_088c3398");
    void commonHandlingOfEvents(int startInit) __asm__("FUN_088c3440");
    void processCarServiceEvent(const struct CDDEvent &event) __asm__("FUN_088c3708");
    void processPowerManagementEvent(const struct CDDEvent &event) __asm__("FUN_088c378c");
    void processOnOffEvent(const struct CDDEvent &event) __asm__("FUN_088c3810");
    void requestHideFrame(const int &frame) __asm__("FUN_088c3890");
    void processShowFrame(const int &frame, int fromQueue) __asm__("FUN_088c3958");
    void processGetTxBufferFreeElements() __asm__("FUN_088bd628");
    void handleError(const unsigned char &code, const class CDDErrorInfo &info) __asm__("FUN_088c3d88");
    void resetMembers() __asm__("FUN_088bfd2c");
    void sendFrameDataNew(const int &frame, int fromQueue) __asm__("FUN_088c26ec");
    void processStatusFrameRequest(int error) __asm__("FUN_088c4220");
    void processStatusVersion(int error) __asm__("FUN_088c44cc");
    void requestShowFrame(const int &frame) __asm__("FUN_088c47a8");
    void processNextQueueElement() __asm__("FUN_088c4870");
    void processToSendElements() __asm__("FUN_088c4c74");
    void processFrameRequest(const int &frame, bool fromQueue) __asm__("FUN_088c015c");
    void processSetStreetName(const CHBString &text, int fromQueue) __asm__("FUN_088c2348");
    void processSetDistanceToManeuver(const CHBString &text, int fromQueue) __asm__("FUN_088c2124");
    void processSetEstimatedTimeOfArrival(const CHBString &text, int fromQueue) __asm__("FUN_088c1f04");
    void processSetDistanceToDestination(const CHBString &text, int fromQueue) __asm__("FUN_088c1ce4");
    void processSetStateLine(const CHBString &text, const int &kind, int fromQueue) __asm__("FUN_088c14ec");
    void processSetTitleLine(const CHBString &title, int fromQueue) __asm__("FUN_088c124c");
    void processSetTextInList(const CHBString &text, const int &line, const int &highlighted, int fromQueue) __asm__("FUN_088c0dc8");
    void processSetCursor(const int &line, const int &show, const int &up, const int &down, int fromQueue) __asm__("FUN_088c0948");
    void processSetPhoneFieldStrength(const CHBString &strength, int fromQueue) __asm__("FUN_088c0694");
    const char *orderName(const int &order) __asm__("FUN_088bd21c");
    const char *frameName(const int &frame) __asm__("FUN_088bd374");
    int isAllNotified() __asm__("FUN_088bc784");
    void stopTimer(int id) __asm__("FUN_088bd7cc");
    void continueInit() __asm__("FUN_088c04a0");
    void onCombiOn() __asm__("FUN_088bcd64");

    char m_padbc[0xd0 - 0xbc];
    CDDFrameValidity m_frameValidity;
    char m_paddc[0x17c - 0xdc];
    CDDFBlock m_fblock;
    CHBString m_stateLine;
    int m_stateLineKind;
    CHBString m_titleLine;
    CDDListLine m_listLines[4];
    CHBString m_phoneFieldStrength;
    int m_style;
    CHBByteArray m_maneuver;
    char m_pad1f0[0x1f8 - 0x1f0];
    signed char m_distanceBar;
    char m_pad1f9[0x1fc - 0x1f9];
    CHBString m_streetName;
    CHBString m_distanceToManeuver;
    CHBString m_eta;
    CHBString m_distanceToDestination;
    int m_cursorLine;
    int m_cursorShow;
    int m_cursorUp;
    int m_cursorDown;
    CDDState m_state;
    unsigned char m_requestedFrames;
    char m_pad225[0x228 - 0x225];
    CDDQueue m_queue;
    char m_pad22c[0x254 - 0x22c];
    int m_showStlPending;
    int m_showListPending;
    int m_showRgiPending;
    int m_hideStlPending;
    int m_hideListPending;
    int m_hideRgiPending;
    int m_stylePending;
    int m_maneuverPending;
    char m_pad274[0x2bc - 0x274];
    CDDNotification m_notification;
    char m_pad2cc[0x2d4 - 0x2bc - sizeof(CDDNotification)];
    int m_feedbackArrived;
    char m_pad2d8_[0x2d8 - 0x2d8];
    unsigned char m_hideAllFramesStep;
    unsigned char m_numOfErrors;

    int isHidingAllFrames() const { return m_hideAllFramesStep != 0; }
};

class CDDVisibilities {
public:
    CDDVisibilities();
    ~CDDVisibilities();
    int m_visibility;
    int m_command;
};

int ddStyle(const int &style) __asm__("FUN_088bcaa0");

extern const CHBTraceInfo traceProcessHideFrame __asm__("d_09d0101c");
extern const char s_096997b8[] __asm__("d_096997b8");
extern const char s_0969b694[] __asm__("s_0969b694");
extern const char s_0969b6a8[] __asm__("s_0969b6a8");
extern const char s_0969b6c8[] __asm__("s_0969b6c8");
extern const char s_0969b6e8[] __asm__("s_0969b6e8");
extern const char s_0969b708[] __asm__("s_0969b708");
extern const char s_0969b740[] __asm__("s_0969b740");
extern const char s_0969b770[] __asm__("s_0969b770");
extern const char s_0969b7a0[] __asm__("s_0969b7a0");
extern const char s_0969b7d0[] __asm__("s_0969b7d0");
extern const char s_0969b814[] __asm__("s_0969b814");

void CDataDisplayPresCtrl::processHideFrame(const int &frame, int fromQueue)
{
    CHBTrace trace(&traceProcessHideFrame);
    CDDQueueElement elem;
    elem.m_frame = frame;
    switch (frame) {
    case 1:
        elem.m_order = 9;
        trace.info(s_0969b6a8, m_feedbackArrived ? s_096997b8 : s_0969b694);
        break;
    case 2:
        elem.m_order = 10;
        trace.info(s_0969b6c8, m_feedbackArrived ? s_096997b8 : s_0969b694);
        break;
    case 3:
        elem.m_order = 11;
        trace.info(s_0969b6e8, m_feedbackArrived ? s_096997b8 : s_0969b694);
        break;
    default:
        trace.warning(s_0969b708);
        break;
    }
    if (canSendToFBlock(fromQueue) == 0) {
        if (!fromQueue)
            storeToVector(elem);
        return;
    }
    {
        CDDVisibilities vis;
        int id = frame;
        if (id == 1) {
            if (m_feedbackArrived) {
                m_feedbackArrived = 0;
                startTimer(1, 200);
                useFBlockSlot();
                m_fblock.proxy()->frameStatus()->setFrame(1);
                m_fblock.proxy()->frameStatus()->setCommand(1);
                ddSend(m_fblock.proxy()->frameStatus(), 0);
                if (fromQueue) {
                    m_queue.remove(0, 0);
                    m_hideStlPending = 0;
                    trace.info(s_0969b740);
                }
            } else if (!fromQueue) {
                storeToVector(elem);
            }
        } else if (id == 2) {
            if (m_feedbackArrived) {
                m_feedbackArrived = 0;
                startTimer(1, 200);
                useFBlockSlot();
                m_fblock.proxy()->frameStatus()->setFrame(2);
                m_fblock.proxy()->frameStatus()->setCommand(1);
                ddSend(m_fblock.proxy()->frameStatus(), 0);
                if (fromQueue) {
                    m_queue.remove(0, 0);
                    m_hideListPending = 0;
                    trace.info(s_0969b770);
                }
            } else if (!fromQueue) {
                storeToVector(elem);
            }
        } else if (id == 3) {
            if (m_feedbackArrived) {
                m_feedbackArrived = 0;
                startTimer(1, 200);
                useFBlockSlot();
                m_fblock.proxy()->frameStatus()->setFrame(3);
                m_fblock.proxy()->frameStatus()->setCommand(1);
                ddSend(m_fblock.proxy()->frameStatus(), 0);
                if (fromQueue) {
                    m_queue.remove(0, 0);
                    m_hideRgiPending = 0;
                    trace.info(s_0969b7a0);
                }
            } else if (!fromQueue) {
                storeToVector(elem);
            }
        } else {
            trace.warning(s_0969b7d0, id, m_requestedFrames);
            trace.warning(s_0969b814, m_frameValidity.isValid(0), m_frameValidity.isValid(1), m_frameValidity.isValid(2));
        }
    }
}

extern const CHBTraceInfo traceHideAllFrames __asm__("d_09d00f50");
extern const char s_0969b844[] __asm__("s_0969b844");
extern const char s_0969b858[] __asm__("s_0969b858");
extern const char s_0969b870[] __asm__("s_0969b870");
extern const char s_0969b88c[] __asm__("s_0969b88c");
extern const char s_0969b8a4[] __asm__("s_0969b8a4");

void CDataDisplayPresCtrl::hideAllFrames()
{
    CHBTrace trace(&traceHideAllFrames);
    trace.info(s_0969b844);
    processEvent(1);
    switch (m_hideAllFramesStep) {
    case 0: {
        trace.warning(s_0969b858);
        m_hideAllFramesStep = 1;
        int frame = 3;
        processHideFrame(frame, 0);
        break;
    }
    case 1: {
        trace.warning(s_0969b870);
        m_hideAllFramesStep = 2;
        int frame = 2;
        processHideFrame(frame, 0);
        break;
    }
    case 2: {
        trace.warning(s_0969b88c);
        m_hideAllFramesStep = 3;
        int frame = 1;
        processHideFrame(frame, 0);
        break;
    }
    default:
        trace.warning(s_0969b8a4);
        m_hideAllFramesStep = 0;
        break;
    }
}

extern const CHBTraceInfo traceProcessCombiSwitchOff __asm__("d_09d00e00");
extern const char s_0969b8c4[] __asm__("s_0969b8c4");
extern const char s_0969b8e0[] __asm__("s_0969b8e0");
extern const char s_0969b90c[] __asm__("s_0969b90c");

void CDataDisplayPresCtrl::processCombiSwitchOff()
{
    CHBTrace trace(&traceProcessCombiSwitchOff);
    if (powerState() == 2) {
        trace.warning(s_0969b8c4);
        processEvent(1);
        if (!isHidingAllFrames()) {
            trace.info(s_0969b8e0);
            hideAllFrames();
        }
    } else {
        trace.warning(s_0969b90c, powerState(), m_hideAllFramesStep);
    }
}

extern const CHBTraceInfo traceRequestHideFrame __asm__("d_09d010c4");
extern const char s_0969bc70[] __asm__("s_0969bc70");
extern const char s_0969bc90[] __asm__("s_0969bc90");
extern const char s_0969bcb4[] __asm__("s_0969bcb4");
extern const char s_0969bcd4[] __asm__("s_0969bcd4");
extern const char s_0969bcfc[] __asm__("s_0969bcfc");

void CDataDisplayPresCtrl::requestHideFrame(const int &frame)
{
    CHBTrace trace(&traceRequestHideFrame);
    if (m_state.m_init == 14 && powerState() == 2) {
        if (frame == 1) {
            trace.info(s_0969bc70);
        } else if (frame == 2) {
            trace.info(s_0969bc90);
        } else if (frame == 3) {
            trace.info(s_0969bcb4);
        } else {
            trace.error(s_0969bcd4);
            return;
        }
        processHideFrame(frame, 0);
    } else {
        trace.warning(s_0969bcfc);
    }
}

extern const CHBTraceInfo traceProcessShowFrame __asm__("d_09d01028");
extern const char s_096997b8[] __asm__("d_096997b8");
extern const char s_0969b694[] __asm__("s_0969b694");
extern const char s_0969bd2c[] __asm__("s_0969bd2c");
extern const char s_0969bd4c[] __asm__("s_0969bd4c");
extern const char s_0969bd6c[] __asm__("s_0969bd6c");
extern const char s_0969bd8c[] __asm__("s_0969bd8c");
extern const char s_0969bdc4[] __asm__("s_0969bdc4");
extern const char s_0969bdf4[] __asm__("s_0969bdf4");
extern const char s_0969be38[] __asm__("s_0969be38");
extern const char s_0969be7c[] __asm__("s_0969be7c");
extern const char s_0969beac[] __asm__("s_0969beac");
extern const char s_0969beec[] __asm__("s_0969beec");
extern const char s_0969bf1c[] __asm__("s_0969bf1c");
extern const char s_0969b814[] __asm__("s_0969b814");
extern const char s_0969bf60[] __asm__("s_0969bf60");

void CDataDisplayPresCtrl::processShowFrame(const int &frame, int fromQueue)
{
    CHBTrace trace(&traceProcessShowFrame);
    CDDQueueElement elem;
    CDDQueueElement *e = &elem;
    e->m_frame = frame;
    switch (frame) {
    case 1:
        e->m_order = 6;
        trace.info(s_0969bd2c, m_feedbackArrived ? s_096997b8 : s_0969b694);
        break;
    case 2:
        e->m_order = 7;
        trace.info(s_0969bd4c, m_feedbackArrived ? s_096997b8 : s_0969b694);
        break;
    case 3:
        e->m_order = 8;
        trace.info(s_0969bd6c, m_feedbackArrived ? s_096997b8 : s_0969b694);
        break;
    default:
        trace.error(s_0969bd8c);
        break;
    }
    if (canSendToFBlock(fromQueue) == 0) {
        if (!fromQueue)
            storeToVector(*e);
        return;
    }
    {
        CDDVisibilities vis;
        int id = frame;
        switch (id) {
        case 1:
            if (m_fblock.m_isStateLineChanged) {
                if (m_feedbackArrived) {
                    m_feedbackArrived = 0;
                    m_fblock.m_isStateLineChanged = 0;
                    startTimer(1, 200);
                    useFBlockSlot();
                    m_fblock.proxy()->frameStatus()->setFrame(1);
                    m_fblock.proxy()->frameStatus()->setCommand(0);
                    ddSend(m_fblock.proxy()->frameStatus(), 0);
                    if (fromQueue) {
                        m_queue.remove(0, 0);
                        m_showStlPending = 0;
                        trace.info(s_0969bdc4);
                    }
                } else if (!fromQueue) {
                    storeToVector(*e);
                }
            } else {
                trace.info(s_0969bdf4);
                if (fromQueue) {
                    m_queue.remove(0, 0);
                    m_showStlPending = 0;
                    trace.warning(s_0969be38);
                    processGetTxBufferFreeElements();
                }
                vis.m_visibility = 2;
                vis.m_command = 1;
                setStateLine(vis);
                setDsiState(2);
            }
            break;
        case 2:
            if (m_fblock.m_isListItemChanged) {
                if (m_feedbackArrived) {
                    m_feedbackArrived = 0;
                    m_fblock.m_isListItemChanged = 0;
                    startTimer(1, 200);
                    useFBlockSlot();
                    m_fblock.proxy()->frameStatus()->setFrame(2);
                    m_fblock.proxy()->frameStatus()->setCommand(0);
                    ddSend(m_fblock.proxy()->frameStatus(), 0);
                    if (fromQueue) {
                        m_queue.remove(0, 0);
                        m_showListPending = 0;
                        trace.info(s_0969be7c);
                    }
                } else if (!fromQueue) {
                    storeToVector(*e);
                }
            } else {
                trace.info(s_0969beac);
                vis.m_command = 1;
                vis.m_visibility = 2;
                setList(vis);
                setDsiState(2);
            }
            break;
        case 3:
            if (m_feedbackArrived) {
                m_feedbackArrived = 0;
                startTimer(1, 200);
                useFBlockSlot();
                m_fblock.proxy()->frameStatus()->setFrame(3);
                m_fblock.proxy()->frameStatus()->setCommand(0);
                ddSend(m_fblock.proxy()->frameStatus(), 0);
                if (fromQueue) {
                    m_queue.remove(0, 0);
                    m_showRgiPending = 0;
                    trace.info(s_0969beec);
                }
            } else if (!fromQueue) {
                storeToVector(*e);
            }
            break;
        default:
            trace.warning(s_0969bf1c, frame, m_requestedFrames);
            trace.warning(s_0969b814, m_frameValidity.isValid(0), m_frameValidity.isValid(1), m_frameValidity.isValid(2));
            trace.warning(s_0969bf60, m_fblock.m_isStateLineChanged, m_fblock.m_isListItemChanged);
            break;
        }
    }
}

extern const CHBTraceInfo traceRequestShowFrame __asm__("d_09d010d0");
extern const char s_0969c51c[] __asm__("s_0969c51c");
extern const char s_0969c53c[] __asm__("s_0969c53c");
extern const char s_0969c560[] __asm__("s_0969c560");
extern const char s_0969c580[] __asm__("s_0969c580");
extern const char s_0969c5a8[] __asm__("s_0969c5a8");

void CDataDisplayPresCtrl::requestShowFrame(const int &frame)
{
    CHBTrace trace(&traceRequestShowFrame);
    if (m_state.m_init == 14 && powerState() == 2) {
        if (frame == 1) {
            trace.info(s_0969c51c);
        } else if (frame == 2) {
            trace.info(s_0969c53c);
        } else if (frame == 3) {
            trace.info(s_0969c560);
        } else {
            trace.error(s_0969c580);
            return;
        }
        processShowFrame(frame, 0);
    } else {
        trace.warning(s_0969c5a8);
    }
}
