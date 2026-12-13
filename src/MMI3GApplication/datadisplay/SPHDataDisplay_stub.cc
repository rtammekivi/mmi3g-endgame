/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBHandleC1ERKS_=0x08072692 */

class CHBHandle {
public:
    CHBHandle(const CHBHandle &h);
    int m_0;
    int m_4;
};

class CHBRequestId {
public:
    CHBRequestId(const unsigned int &kind, int seq, CHBHandle h) { init(kind, seq, h); }
    void init(int kind, int seq, const CHBHandle &h) __asm__("FUN_080604ec");
    int m_kind;
    int m_seq;
    int m_handle[2];
};

struct CDDRequestMessage {
    char m_pad0[20];
    CHBHandle m_sender;
    char m_pad28[44 - 28];
    int m_type;
    unsigned int m_kind;
    char m_pad52[4];
    int m_data;
};

class CSPHDataDisplayStubP6 {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void request0();
    virtual void request1(const int &data);
    virtual void request2();

    void handleRequest(const CDDRequestMessage &m) __asm__("FUN_091739c0");

    char m_pad4[96];
    int m_pending;
};

void CSPHDataDisplayStubP6::handleRequest(const CDDRequestMessage &m)
{
    CHBRequestId id(m.m_kind, 0, m.m_sender);
    if (m.m_type == 0x100) {
        switch (m.m_kind) {
        case 0:
            request0();
            break;
        case 1:
            request1(m.m_data);
            break;
        case 2:
            request2();
            break;
        }
        m_pending = 0;
    }
}

class CHBString;
class CDDManeuver;

struct CDDStubRequestData {
    int m_frame;
    int m_style;
    char m_maneuver[16];
    unsigned char m_distanceBar;
    char m_pad25[3];
    char m_streetName[4];
    char m_distanceToManeuver[4];
    char m_estimatedTimeOfArrive[4];
    char m_text[4];
    int m_stateLineIcon;
    int m_line;
    int m_textAttr;
    int m_cursorLine;
    int m_cursorColumn;
    int m_cursorStyle;
    char m_phoneFieldStrength[4];
};

struct CDDStubMessage {
    char m_pad0[20];
    CHBHandle m_sender;
    char m_pad28[44 - 28];
    int m_type;
    unsigned int m_kind;
    char m_pad52[4];
    CDDStubRequestData m_data;
};

class CSPHDataDisplayStub {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void requestShowFrame(const int &frame);
    virtual void requestHideFrame(const int &frame);
    virtual void requestSetStyle(const int &style);
    virtual void requestSetManeuver(const CDDManeuver &maneuver);
    virtual void requestSetDistanceBar(const unsigned char &bar);
    virtual void requestSetStreetName(const CHBString &name);
    virtual void requestSetDistanceToManeuver(const CHBString &distance);
    virtual void requestSetEstimatedTimeOfArrive(const CHBString &eta);
    virtual void requestSetDistanceToDestination(const CHBString &distance);
    virtual void requestSetStateLine(const CHBString &text, const int &icon);
    virtual void requestSetTitleLine(const CHBString &text);
    virtual void requestSetTextInList(const CHBString &text, const int &line, const int &attr);
    virtual void requestSetCursor(const int &line, const int &column, const int &row, const int &style);
    virtual void requestSetPhoneFieldStrength(const CHBString &strength);

    void handleRequest(const CDDStubMessage &m) __asm__("FUN_091714f0");

    char m_pad4[96];
    int m_pending;
};

void CSPHDataDisplayStub::handleRequest(const CDDStubMessage &m)
{
    CHBRequestId id(m.m_kind, 0, m.m_sender);
    if (m.m_type == 0x100) {
        switch (m.m_kind) {
        case 1:
            requestHideFrame(m.m_data.m_frame);
            break;
        case 11:
            requestSetCursor(m.m_data.m_line, m.m_data.m_cursorLine, m.m_data.m_cursorColumn, m.m_data.m_cursorStyle);
            break;
        case 2:
            requestSetDistanceBar(m.m_data.m_distanceBar);
            break;
        case 9:
            requestSetDistanceToDestination(*(const CHBString *)m.m_data.m_distanceToManeuver);
            break;
        case 8:
            requestSetDistanceToManeuver(*(const CHBString *)m.m_data.m_distanceToManeuver);
            break;
        case 10:
            requestSetEstimatedTimeOfArrive(*(const CHBString *)m.m_data.m_estimatedTimeOfArrive);
            break;
        case 13:
            requestSetManeuver(*(const CDDManeuver *)m.m_data.m_maneuver);
            break;
        case 6:
            requestSetPhoneFieldStrength(*(const CHBString *)m.m_data.m_phoneFieldStrength);
            break;
        case 5:
            requestSetStateLine(*(const CHBString *)m.m_data.m_text, m.m_data.m_stateLineIcon);
            break;
        case 7:
            requestSetStreetName(*(const CHBString *)m.m_data.m_streetName);
            break;
        case 12:
            requestSetStyle(m.m_data.m_style);
            break;
        case 3:
            requestSetTextInList(*(const CHBString *)m.m_data.m_text, m.m_data.m_line, m.m_data.m_textAttr);
            break;
        case 4:
            requestSetTitleLine(*(const CHBString *)m.m_data.m_text);
            break;
        case 0:
            requestShowFrame(m.m_data.m_frame);
            break;
        }
        m_pending = 0;
    }
}
