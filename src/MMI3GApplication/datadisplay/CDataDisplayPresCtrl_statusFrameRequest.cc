/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CDDErrorInfoD1Ev=0x0807d524 */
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


class CDDErrorInfo {
public:
    ~CDDErrorInfo();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int read(void *data, int len);

    char m_pad4[20 - 4];
    int m_readPos;
};

struct CDDValue {
    int get() __asm__("FUN_0809d03c");
};

class CDDFrameRequest {
public:
    unsigned char getErrorCode() __asm__("FUN_080b40c0");
    CDDErrorInfo getErrorInfo() __asm__("FUN_08409f6c");

    char m_pad0[0x1a8];
    CDDValue m_frame;
    char m_pad1a9[0x1c0 - 0x1a9];
    CDDValue m_stateLine;
    char m_pad1c1[0x1d8 - 0x1c1];
    CDDValue m_list;
};

extern const CHBTraceInfo traceProcessStatusFrameRequest __asm__("d_09d00ee4");
extern const char s_0969c1c0[] __asm__("s_0969c1c0");
extern const char s_0969c1f4[] __asm__("s_0969c1f4");
extern const char s_0969c22c[] __asm__("s_0969c22c");
extern const char s_0969c24c[] __asm__("s_0969c24c");
extern const char s_0969c278[] __asm__("s_0969c278");
extern const char s_0969c288[] __asm__("s_0969c288");
extern const char s_0969c29c[] __asm__("s_0969c29c");
extern const char s_0969c2bc[] __asm__("s_0969c2bc");
extern const char s_0969c2c8[] __asm__("s_0969c2c8");
extern const char s_0969c2e4[] __asm__("s_0969c2e4");
extern const char s_0969c2f0[] __asm__("s_0969c2f0");
extern const char s_0969c308[] __asm__("s_0969c308");
extern const char s_0969c318[] __asm__("s_0969c318");
extern const char s_0969c330[] __asm__("s_0969c330");
extern const char s_0969c360[] __asm__("s_0969c360");

void CDataDisplayPresCtrl::processStatusFrameRequest(int error)
{
    CHBTrace trace(&traceProcessStatusFrameRequest);
    CDDFrameRequest *req = m_fblock.proxy()->frameRequest();
    const int &frame = req->m_frame.get();
    if (error == 0) {
        trace.info(s_0969c1c0, frame);
        if (frame == 0) {
            if (m_notification.m_frameArrived == 0) {
                trace.warning(s_0969c1f4);
                m_notification.m_frameArrived = 1;
                if (isAllNotified()) {
                    m_state.m_main = 2;
                    trace.warning(s_0969c22c);
                    commonHandlingOfEvents(1);
                }
            } else {
                trace.warning(s_0969c24c);
            }
        } else {
            switch (frame) {
            case 1:
                trace.info(s_0969c278);
                m_requestedFrames |= 1;
                signed char stateLine = req->m_stateLine.get();
                setStateLineFrame(stateLine);
                if (m_state.m_main == 3) {
                    if (m_state.m_init == 9) {
                        trace.info(s_0969c288);
                        m_state.m_init = 10;
                    } else {
                        trace.info(s_0969c29c);
                        return;
                    }
                }
                break;
            case 2:
                trace.info(s_0969c2bc);
                m_requestedFrames |= 2;
                signed char list = req->m_list.get();
                setListFrame(list);
                if (m_state.m_main == 3) {
                    if (m_state.m_init == 11) {
                        trace.info(s_0969c288);
                        m_state.m_init = 12;
                    } else {
                        trace.info(s_0969c2c8);
                        return;
                    }
                }
                break;
            case 3:
                trace.info(s_0969c2e4);
                m_requestedFrames |= 4;
                if (m_state.m_main == 3) {
                    if (m_state.m_init == 13) {
                        trace.info(s_0969c288);
                        m_state.m_init = 14;
                    } else {
                        trace.info(s_0969c2f0);
                        return;
                    }
                }
                break;
            case 0xff:
                trace.warning(s_0969c308);
                break;
            default:
                trace.info(s_0969c318, frame);
                return;
            }
            if (m_state.m_main == 3) {
                trace.warning(s_0969c330);
                continueInit();
            }
        }
    } else {
        trace.warning(s_0969c360);
        CDDFrameRequest *r = m_fblock.proxy()->frameRequest();
        unsigned char code = r->getErrorCode();
        handleError(code, r->getErrorInfo());
    }
}
