/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CDDByteBufC1Ev=0x0807dd08 _ZN10CDDByteBufD1Ev=0x0807d524 atexit=0x0804bfac __tcf_0=0x088bcae0 _ZGVZN20CDataDisplayPresCtrl18processSetManeuverERK12CHBByteArrayiE6buffer=0x09d01160 _ZZN20CDataDisplayPresCtrl18processSetManeuverERK12CHBByteArrayiE6buffer=0x09d01180 */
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

class CDDStreamBase {
public:
    virtual void v0();
};

class CDDOutStream {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int write(const void *data, int len);
    void append(const char &c) { write(&c, 1); }
};

class CDDByteBuf : public CDDStreamBase, public CDDOutStream {
public:
    CDDByteBuf();
    ~CDDByteBuf();

    int m_8;
    int m_12;
    int m_pos;
    int m_20;
};

extern const CHBTraceInfo traceProcessSetManeuver __asm__("d_09d01004");
extern const char s_0969b2dc[] __asm__("s_0969b2dc");
extern const char s_0969b2f8[] __asm__("s_0969b2f8");
extern const char s_0969b310[] __asm__("s_0969b310");
extern const char s_0969b330[] __asm__("s_0969b330");

void CDataDisplayPresCtrl::processSetManeuver(const CHBByteArray &maneuver, int fromQueue)
{
    CHBTrace trace(&traceProcessSetManeuver);
    m_maneuver = maneuver;
    CDDQueueElement elem;
    CDDQueueElement *e = &elem;
    e->m_frame = 3;
    e->m_order = 13;
    for (unsigned char i = 0; i < maneuver.count(); i++)
        trace.info(s_0969b2dc, i, (unsigned char)maneuver[i]);
    m_fblock.m_proxy->maneuverProperty()->setManeuverLength(m_maneuver.count());
    trace.info(s_0969b2f8);
    static CDDByteBuf buffer;
    buffer.m_pos = 0;
    for (int j = 0; j < m_maneuver.count(); j++) {
        buffer.append(m_maneuver[j]);
    }
    if (canSendToFBlock(fromQueue) == 0) {
        if (!fromQueue)
            storeToVector(*e);
        return;
    } else {
        int frame = 3;
        activateFrame(frame);
        trace.info(s_0969b310);
        useFBlockSlot();
        m_fblock.proxy()->maneuverProperty()->setManeuver(&buffer);
        ddSend(m_fblock.proxy()->maneuverProperty(), 0);
        if (fromQueue) {
            m_queue.remove(0, 0);
            int zero = 0;
            m_maneuverPending = zero;
            trace.info(s_0969b330);
        }
    }
}

extern const CHBTraceInfo traceRequestSetManeuver __asm__("d_09d010ac");
extern const char s_0969b364[] __asm__("s_0969b364");
extern const char s_0969b384[] __asm__("s_0969b384");
extern const char s_0969b3a0[] __asm__("s_0969b3a0");
extern const char s_0969b3c8[] __asm__("s_0969b3c8");
extern const char s_0969b3f0[] __asm__("s_0969b3f0");
extern const char s_0969b414[] __asm__("s_0969b414");
extern const char s_0969b43c[] __asm__("s_0969b43c");
extern const char s_0969b460[] __asm__("s_0969b460");
extern const char s_0969b488[] __asm__("s_0969b488");
extern const char s_0969b4c4[] __asm__("s_0969b4c4");

void CDataDisplayPresCtrl::requestSetManeuver(const CHBByteArray &maneuver)
{
    CHBTrace trace(&traceRequestSetManeuver);
    if (powerState() == 2) {
        trace.info(s_0969b364);
        if (maneuver[0] != (char)0xdc) {
            trace.warning(s_0969b384);
            return;
        }
        int one = 1;
        if (maneuver[one] == 0)
            trace.warning(s_0969b3a0);
        switch ((unsigned char)maneuver[2]) {
        case 0:
            trace.warning(s_0969b3c8);
            break;
        case 1:
            trace.warning(s_0969b3f0);
            break;
        case 6:
            trace.warning(s_0969b414);
            break;
        case 7:
            trace.warning(s_0969b43c);
            break;
        case 8:
            trace.warning(s_0969b460);
            break;
        case 34:
        case 35:
            trace.warning(s_0969b488, (unsigned char)maneuver[2], (unsigned char)maneuver[3]);
            break;
        }
        processSetManeuver(maneuver, 0);
    } else {
        trace.warning(s_0969b4c4);
    }
}

extern const CHBTraceInfo traceProcessSetStyle __asm__("d_09d01010");
extern const char s_0969b4f4[] __asm__("s_0969b4f4");
extern const char s_0969b510[] __asm__("s_0969b510");

void CDataDisplayPresCtrl::processSetStyle(const int &style, int fromQueue)
{
    CHBTrace trace(&traceProcessSetStyle);
    m_style = style;
    m_fblock.m_isListItemChanged = 1;
    CDDQueueElement elem;
    CDDQueueElement *e = &elem;
    e->m_frame = 2;
    e->m_order = 12;
    if (canSendToFBlock(fromQueue) == 0) {
        if (!fromQueue)
            storeToVector(*e);
        return;
    } else {
        int frame = 2;
        activateFrame(frame);
        trace.info(s_0969b4f4);
        useFBlockSlot();
        m_fblock.proxy()->styleProperty()->setStyle(ddStyle(style));
        ddSend(m_fblock.proxy()->styleProperty(), 0);
        if (fromQueue) {
            m_queue.remove(0, 0);
            int zero = 0;
            m_stylePending = zero;
            trace.info(s_0969b510);
        }
    }
}

extern const CHBTraceInfo traceRequestSetStyle __asm__("d_09d010b8");
extern const char s_0969b540[] __asm__("s_0969b540");
extern const char s_0969b56c[] __asm__("s_0969b56c");
extern const char s_0969b594[] __asm__("s_0969b594");
extern const char s_0969b5c4[] __asm__("s_0969b5c4");
extern const char s_0969b5ec[] __asm__("s_0969b5ec");
extern const char s_0969b61c[] __asm__("s_0969b61c");
extern const char s_0969b644[] __asm__("s_0969b644");
extern const char s_0969b668[] __asm__("s_0969b668");

void CDataDisplayPresCtrl::requestSetStyle(const int &style)
{
    CHBTrace trace(&traceRequestSetStyle);
    if (m_state.m_init == 14 && powerState() == 2) {
        if (style == 1) {
            trace.info(s_0969b540);
        } else if (style == 2) {
            trace.info(s_0969b56c);
        } else if (style == 3) {
            trace.info(s_0969b594);
        } else if (style == 4) {
            trace.info(s_0969b5c4);
        } else if (style == 5) {
            trace.info(s_0969b5ec);
            return;
        } else if (style == 6) {
            trace.info(s_0969b61c);
        } else {
            trace.error(s_0969b644);
            return;
        }
        processSetStyle(style, 0);
    } else {
        trace.warning(s_0969b668);
    }
}

extern const CHBTraceInfo traceRequestSetDistanceBar __asm__("d_09d010a0");
extern const char s_0969b27c[] __asm__("s_0969b27c");
extern const char s_0969b2a8[] __asm__("s_0969b2a8");

void CDataDisplayPresCtrl::requestSetDistanceBar(const signed char &percent)
{
    CHBTrace trace(&traceRequestSetDistanceBar);
    trace.info(s_0969b27c, percent);
    if (powerState() == 2)
        processSetDistanceBar(percent, 0);
    else
        trace.warning(s_0969b2a8);
}
