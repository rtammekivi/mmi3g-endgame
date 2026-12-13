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

extern const CHBTraceInfo d_09d00e18 __asm__("d_09d00e18");
extern const char s_0969b1d0[] __asm__("s_0969b1d0");
extern const char s_0969b1e8[] __asm__("s_0969b1e8");
extern const char s_0969b204[] __asm__("s_0969b204");
extern const char s_0969b218[] __asm__("s_0969b218");
extern const char s_0969b234[] __asm__("s_0969b234");
extern const char s_0969b250[] __asm__("s_0969b250");

struct CDDPFrameInfo {
    char m_pad0[0x90];
    signed char m_frame;
    signed char frame() const { return m_frame; }
};

struct CDDPListLine {
    CHBString m_text;
    int m_highlighted;
};

class CDataDisplayPresCtrl {
public:
    void sendFrameDataNew(const int &frameId, int fromQueue) __asm__("FUN_088c26ec");
    void processSetStateLine(const CHBString &text, const int &kind, const int fromQueue) __asm__("FUN_088c14ec");
    void processSetTitleLine(const CHBString &title, const int fromQueue) __asm__("FUN_088c124c");
    void processSetPhoneFieldStrength(const CHBString &strength, const int fromQueue) __asm__("FUN_088c0694");
    void processSetTextInList(const CHBString &text, const int &line, const int &highlighted, const int fromQueue) __asm__("FUN_088c0dc8");
    void processSetCursor(const int &line, const int &show, const int &up, const int &down, const int fromQueue) __asm__("FUN_088c0948");
    void processSetDistanceBar(const signed char &percent, const int fromQueue) __asm__("FUN_088c2568");
    void processSetStreetName(const CHBString &text, const int fromQueue) __asm__("FUN_088c2348");
    void processSetDistanceToManeuver(const CHBString &text, const int fromQueue) __asm__("FUN_088c2124");
    void processSetEstimatedTimeOfArrival(const CHBString &text, const int fromQueue) __asm__("FUN_088c1f04");
    void processSetDistanceToDestination(const CHBString &text, const int fromQueue) __asm__("FUN_088c1ce4");

    char m_pad0[20];
    CDDPFrameInfo m_frameInfo;
    char m_pad_b0[0x1b4 - 20 - sizeof(CDDPFrameInfo)];
    CHBString m_stateLineText;
    int m_stateLineKind;
    CHBString m_title;
    CDDPListLine m_list[4];
    CHBString m_fieldStrength;
    char m_pad1e4[0x1f8 - 0x1e4];
    signed char m_distanceBar;
    char m_pad1f9[0x1fc - 0x1f9];
    CHBString m_streetName;
    CHBString m_distToManeuver;
    CHBString m_eta;
    CHBString m_distToDest;
    int m_cursorLine;
    int m_cursorShow;
    int m_cursorUp;
    int m_cursorDown;
};

void CDataDisplayPresCtrl::sendFrameDataNew(const int &frameId, int fromQueue)
{
    CHBTrace trace(&d_09d00e18);
    trace.info(s_0969b1d0);
    switch (frameId) {
    case 1:
        trace.info(s_0969b1e8);
        processSetStateLine(m_stateLineText, m_stateLineKind, fromQueue);
        if (m_frameInfo.frame() == 2) {
            trace.info(s_0969b204);
            processSetTitleLine(m_title, fromQueue);
        }
        processSetPhoneFieldStrength(m_fieldStrength, fromQueue);
        break;
    case 2: {
        trace.info(s_0969b218);
        if (m_frameInfo.frame() == 1) {
            trace.info(s_0969b204);
            processSetTitleLine(m_title, fromQueue);
        }
        int line1 = 1;
        processSetTextInList(m_list[0].m_text, line1, m_list[0].m_highlighted, fromQueue);
        int line2 = 2;
        processSetTextInList(m_list[1].m_text, line2, m_list[1].m_highlighted, fromQueue);
        int line3 = 3;
        processSetTextInList(m_list[2].m_text, line3, m_list[2].m_highlighted, fromQueue);
        int line4 = 4;
        processSetTextInList(m_list[3].m_text, line4, m_list[3].m_highlighted, fromQueue);
        processSetCursor(m_cursorLine, m_cursorShow, m_cursorUp, m_cursorDown, fromQueue);
        break;
    }
    case 3:
        trace.info(s_0969b234);
        processSetDistanceBar(m_distanceBar, fromQueue);
        processSetDistanceBar(m_distanceBar, fromQueue);
        processSetStreetName(m_streetName, fromQueue);
        processSetDistanceToManeuver(m_distToManeuver, fromQueue);
        processSetEstimatedTimeOfArrival(m_eta, fromQueue);
        processSetDistanceToDestination(m_distToDest, fromQueue);
        break;
    default:
        trace.warning(s_0969b250, frameId);
        break;
    }
}
