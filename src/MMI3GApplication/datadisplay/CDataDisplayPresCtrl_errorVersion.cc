/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CDDErrorInfoD1Ev=0x0807d524 _ZN14CDDVersionInfoC1Ev=0x09170f58 _ZN14CDDVersionInfoD1Ev=0x09171050 */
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

int ddErrorCode(const unsigned char &code) __asm__("FUN_088bd3b4");
int ddRejectReason(int code) __asm__("FUN_088bd3d8");
int ddRejectedOrder(int order) __asm__("FUN_088bd460");

extern const CHBTraceInfo traceHandleError __asm__("d_09d00e78");
extern const char s_0969bf88[] __asm__("s_0969bf88");
extern const char s_0969bfac[] __asm__("s_0969bfac");
extern const char s_0969bfe4[] __asm__("s_0969bfe4");
extern const char s_0969c018[] __asm__("s_0969c018");
extern const char s_0969c048[] __asm__("s_0969c048");
extern const char s_0969c07c[] __asm__("s_0969c07c");
extern const char s_0969c0a4[] __asm__("s_0969c0a4");
extern const char s_0969c0c4[] __asm__("s_0969c0c4");
extern const char s_0969c0e0[] __asm__("s_0969c0e0");
extern const char s_0969c104[] __asm__("s_0969c104");
extern const char s_0969c128[] __asm__("s_0969c128");
extern const char s_0969c150[] __asm__("s_0969c150");
extern const char s_0969c178[] __asm__("s_0969c178");
extern const char s_0969c1a0[] __asm__("s_0969c1a0");

void CDataDisplayPresCtrl::handleError(const unsigned char &code, const CDDErrorInfo &cinfo)
{
    CHBTrace trace(&traceHandleError);
    CDDErrorInfo &info = const_cast<CDDErrorInfo &>(cinfo);
    int error = ddErrorCode(code);
    if (m_state.m_main != 4) {
        trace.warning(s_0969bf88, error);
        resetMembers();
        startTimer(0, 200);
        return;
    }
    switch (error) {
    case 1:
        if (stlValidity() == 2) {
            trace.warning(s_0969bfac);
            sendFrameDataNew(1, 0);
            processShowFrame(1, 0);
        }
        if (listValidity() == 2) {
            trace.warning(s_0969bfe4);
            sendFrameDataNew(2, 0);
            processShowFrame(2, 0);
        }
        if (rgiValidity() == 2) {
            trace.warning(s_0969c018);
            sendFrameDataNew(3, 0);
            processShowFrame(3, 0);
        }
        break;
    case 2: {
        unsigned char buf[3];
        info.m_readPos = 0;
        info.read(buf, 3);
        CDDQueueElement elem;
        trace.warning(s_0969c048, buf[0], buf[1], buf[2]);
        switch (buf[0]) {
        case 1:
            trace.error(s_0969c07c);
            resetMembers();
            startTimer(0, 200);
            break;
        case 2:
            trace.error(s_0969c0a4);
            resetMembers();
            startTimer(0, 500);
            break;
        case 3:
            trace.error(s_0969c0c4);
            resetMembers();
            startTimer(0, 500);
            break;
        case 0xc0: {
            int reason = buf[1];
            switch (ddRejectReason(reason)) {
            case 2:
            case 4:
            case 5:
            case 18:
                trace.error(s_0969c0e0, reason, buf[2]);
                resetMembers();
                startTimer(0, 200);
                return;
            case 1:
            case 3:
            case 10:
            case 12:
            case 13:
            case 15:
            case 16:
            case 17:
                trace.error(s_0969c0e0, reason, buf[2]);
                return;
            case 6:
            case 7:
            case 8:
            case 9:
            case 11:
            case 14:
                trace.warning(s_0969c0e0, reason, buf[2]);
                if (++m_numOfErrors > 6) {
                    trace.error(s_0969c104);
                    resetMembers();
                    startTimer(0, 200);
                    return;
                }
                switch (ddRejectedOrder(buf[2])) {
                case 1:
                    elem.m_frame = 0;
                    elem.m_order = 1;
                    break;
                case 2:
                    elem.m_frame = 0;
                    elem.m_order = 2;
                    break;
                case 3: {
                    unsigned char rf = m_requestedFrames;
                    if (!(rf & 1)) {
                        elem.m_frame = 1;
                        elem.m_order = 3;
                    } else if (!((rf >> 1) & 1)) {
                        elem.m_frame = 2;
                        elem.m_order = 4;
                    } else if (!((rf >> 2) & 1)) {
                        elem.m_frame = 3;
                        elem.m_order = 5;
                    } else {
                        return;
                    }
                    break;
                }
                case 4:
                    elem.m_frame = m_fblock.m_activeFrame;
                    switch (elem.m_frame) {
                    case 1:
                        elem.m_order = 6;
                        break;
                    case 2:
                        elem.m_order = 7;
                        break;
                    case 3:
                        elem.m_order = 8;
                        break;
                    }
                    break;
                case 5:
                    elem.m_frame = m_fblock.m_activeFrame;
                    switch (elem.m_frame) {
                    case 1:
                        elem.m_order = 9;
                        break;
                    case 2:
                        elem.m_order = 10;
                        break;
                    case 3:
                        elem.m_order = 11;
                        break;
                    }
                    break;
                case 8:
                    m_fblock.m_activeFrame = 0;
                    return;
                case 9:
                    elem.m_frame = 3;
                    elem.m_order = 13;
                    break;
                case 10:
                    elem.m_frame = 3;
                    elem.m_order = 14;
                    break;
                case 12:
                    elem.m_frame = 2;
                    elem.m_order = 12;
                    break;
                case 13:
                    elem.m_frame = 2;
                    elem.m_order = 26;
                    break;
                default:
                    trace.error(s_0969c128, buf[2]);
                    return;
                }
                storeToVector(elem);
                break;
            default:
                trace.error(s_0969c150, buf[1]);
                break;
            }
            break;
        }
        default:
            trace.error(s_0969c178, buf[0]);
            break;
        }
        break;
    }
    default:
        trace.error(s_0969c1a0, error);
        break;
    }
}

struct CDDValue {
    int get() __asm__("FUN_0809d03c");
};

class CDDStringValue {
public:
    const CHBString &get() __asm__("FUN_08c57118");
};

class CDDVersion {
public:
    unsigned char getErrorCode() __asm__("FUN_080b40c0");
    CDDErrorInfo getErrorInfo() __asm__("FUN_08409f6c");

    char m_pad0[0x1a8];
    CDDValue m_status;
    char m_pad1a9[0x1c0 - 0x1a9];
    CDDValue m_swYear;
    char m_pad1c1[0x1d8 - 0x1c1];
    CDDValue m_swWeek;
    char m_pad1d9[0x1f0 - 0x1d9];
    CDDStringValue m_projectDescription;
    char m_pad1f1[0x220 - 0x1f1];
    CDDValue m_countryVariant;
    char m_pad221[0x250 - 0x221];
    CDDValue m_minor;
    char m_pad251[0x268 - 0x251];
    CDDValue m_major;
    char m_pad269[0x280 - 0x269];
    CDDValue m_frameVersion;
    char m_pad281[0x298 - 0x281];
    CDDValue m_bitmapVersion;
};

class CDDVersionInfo {
public:
    CDDVersionInfo();
    ~CDDVersionInfo();

    int m_manufacturer;
    char m_swYear;
    char m_swWeek;
    CHBString m_projectDescription;
    int m_country;
    int m_variant;
    int m_language;
    char m_minor;
    char m_major;
    char m_frameVersion;
    char m_bitmapVersion;
    int m_colorDepth;
};

int ddManufacturer(CDDVersion *v) __asm__("FUN_088bcf94");
char ddBcdToDec(unsigned char v) __asm__("FUN_088bcffc");
int ddCountry(const unsigned char &cv) __asm__("FUN_088bd048");
int ddVariant(const unsigned char &cv) __asm__("FUN_088bd098");
int ddLanguage(CDDVersion *v) __asm__("FUN_088bd0dc");
int ddColorDepth(CDDVersion *v) __asm__("FUN_088bd138");

extern const CHBTraceInfo traceProcessStatusVersion __asm__("d_09d00ef0");
extern const char s_0969c390[] __asm__("s_0969c390");
extern const char s_0969c3b4[] __asm__("s_0969c3b4");
extern const char s_0969c22c[] __asm__("s_0969c22c");
extern const char s_0969c3e8[] __asm__("s_0969c3e8");
extern const char s_0969c410[] __asm__("s_0969c410");
extern const char s_0969c45c[] __asm__("s_0969c45c");
extern const char s_0969c49c[] __asm__("s_0969c49c");
extern const char s_0969c4f0[] __asm__("s_0969c4f0");

void CDataDisplayPresCtrl::processStatusVersion(int error)
{
    CHBTrace trace(&traceProcessStatusVersion);
    if (error == 0) {
        trace.info(s_0969c390);
        CDDVersion *ver = m_fblock.proxy()->version();
        if (ver->m_status.get() == 0xff) {
            if (m_notification.m_versionArrived == 0) {
                trace.warning(s_0969c3b4);
                m_notification.m_versionArrived = 1;
                if (isAllNotified()) {
                    m_state.m_main = 2;
                    trace.warning(s_0969c22c);
                    commonHandlingOfEvents(1);
                }
            } else {
                trace.warning(s_0969c3e8);
            }
        } else if (m_state.m_init == 7) {
            CDDVersionInfo info;
            info.m_manufacturer = ddManufacturer(ver);
            info.m_swYear = ddBcdToDec(ver->m_swYear.get());
            info.m_swWeek = ddBcdToDec(ver->m_swWeek.get());
            info.m_projectDescription = ver->m_projectDescription.get();
            unsigned char countryVariant = ver->m_countryVariant.get();
            info.m_country = ddCountry(countryVariant);
            info.m_variant = ddVariant(countryVariant);
            info.m_language = ddLanguage(ver);
            info.m_minor = ver->m_minor.get();
            info.m_major = ver->m_major.get();
            info.m_frameVersion = ver->m_frameVersion.get();
            info.m_bitmapVersion = ver->m_bitmapVersion.get();
            info.m_colorDepth = ddColorDepth(ver);
            setVersion(info);
            m_state.m_init = 8;
            if (trace.isEnabled(32))
                trace.notice(s_0969c410, info.m_manufacturer, info.m_swYear, info.m_swWeek,
                             info.m_projectDescription.c_str());
            trace.warning(s_0969c45c, countryVariant, info.m_country, info.m_variant, info.m_language);
            trace.warning(s_0969c49c, info.m_major, info.m_minor, info.m_frameVersion, info.m_bitmapVersion,
                          info.m_colorDepth);
            continueInit();
        }
    } else {
        trace.warning(s_0969c4f0);
        CDDVersion *v = m_fblock.proxy()->version();
        unsigned char code = v->getErrorCode();
        handleError(code, v->getErrorInfo());
    }
}
