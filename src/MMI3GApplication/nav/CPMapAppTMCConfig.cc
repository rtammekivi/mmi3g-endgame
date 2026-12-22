/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN14CNavVoiceEntryC1Ev=0x08560a74 _Z10hbListCopyI14CNavVoiceEntryEvPT_PKS1_i=0x08566804 _ZN7CHBListI14CNavVoiceEntryE6insertEiiPKS0_=0x08566864 _Z10hbListCopyI17CNavMessageRecordEvPT_PKS1_i=0x0856a338 _ZN7CHBListI17CNavMessageRecordE7reserveEi=0x08576aa4 _ZN14CSystemFscListC1Ev=0x08099b5c _ZN14CSystemFscListD1Ev=0x080728e0 _ZN16CGMapTrafficAreaC1Ev=0x08d65b54 _ZN16CGMapTrafficAreaD1Ev=0x0811175c _ZN16CGMapTrafficAreaC1Ei12CTmcPositioni=0x08d65bc8 _ZN12CTmcPositionC1ERKiS1_=0x080c0750 _ZN12CTmcPositionC1ERKS_=0x08340424 _ZN12CTmcPositionD1Ev=0x0834043a _ZN20CTmcMessageStateListC1ERKS_=0x0810d884 _ZN20CTmcMessageStateListC1Ev=0x080d5024 _ZN20CTmcMessageStateListD1Ev=0x080d509c _ZN11CTmcMessageC1Ev=0x080f6bd0 _ZN11CTmcMessageD1Ev=0x080d538c _ZN15CTmcMessageListC1Ev=0x080d5a44 _ZN15CTmcMessageListD1Ev=0x080d53f4 _ZN19CTmcCoordinatesListC1Ev=0x080d47d4 _ZN19CTmcCoordinatesListD1Ev=0x080d5254 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceResponseGetMessages __asm__("d_09ce0888");
extern const char s_messagePosition[] __asm__("s_09562c60");

struct CTmcCoordinates {
    int m_longitude;
    int m_latitude;
};

class CTmcPosition {
public:
    CTmcPosition(const int &longitude, const int &latitude);
    CTmcPosition(const CTmcPosition &other);
    ~CTmcPosition();
    CHBString toString() const __asm__("FUN_08340560");

private:
    int m_longitude;
    int m_latitude;
};

class CTmcCoordinatesList {
public:
    CTmcCoordinatesList();
    ~CTmcCoordinatesList();
    CTmcCoordinatesList &operator=(const CTmcCoordinatesList &other) __asm__("FUN_080d6b68");
    const int &count() const { return m_count; }
    CTmcCoordinates &operator[](int index) __asm__("FUN_0856cea4");

private:
    int m_count;
    int m_4[5];
};

class CTmcMessage {
public:
    CTmcMessage();
    ~CTmcMessage();
    CTmcMessage &operator=(const CTmcMessage &other) __asm__("FUN_080d76f4");
    int id() const __asm__("FUN_080f6980");
    int version() const __asm__("FUN_080f6990");
    const CTmcCoordinatesList &positions() const __asm__("FUN_080f6b7a");

private:
    int m_0[38];
};

class CTmcMessageList {
public:
    CTmcMessageList();
    ~CTmcMessageList();
    CTmcMessageList &operator=(const CTmcMessageList &other) __asm__("FUN_0810e09c");
    const int &count() const { return m_count; }
    CTmcMessage &operator[](int index) __asm__("FUN_0856ce68");

private:
    int m_count;
    int m_4[40];
};

struct CTmcMessageState {
    int m_id;
    int m_4;
    int m_version;
    int m_12;
};

class CTmcMessageStateList {
public:
    CTmcMessageStateList();
    CTmcMessageStateList(const CTmcMessageStateList &other);
    ~CTmcMessageStateList();
    const int &count() const { return m_count; }
    CTmcMessageState &operator[](int index) __asm__("FUN_0856ce30");
    void append(const CTmcMessageState &state) __asm__("FUN_080d86d8");

private:
    int m_count;
    int m_4[6];
};

class CTmcResponseListener {
private:
    int m_0[4];
};

class CTmcDevCtrl {
public:
    int requestMessages(CTmcResponseListener *listener, const CTmcMessageStateList &messages) __asm__("FUN_08da4a74");

    int m_0[26];
    CTmcMessageStateList m_states;
    int m_132[14];
    int m_responseStatus;
    int m_192;
    CTmcMessageList m_messages;
};

class CNavPersistenceNotifier {
public:
    void notify(int id) __asm__("FUN_0811e570");

private:
    int m_0[5];
};

class CGMapTrafficArea {
public:
    CGMapTrafficArea();
    CGMapTrafficArea(int id, CTmcPosition position, int version);
    ~CGMapTrafficArea();
    CGMapTrafficArea &operator=(const CGMapTrafficArea &other) __asm__("FUN_08d65c50");

    int m_0;
    int m_id;
    int m_8[4];
    int m_version;
};

class CTrafficAreaList {
public:
    const int &count() const { return m_count; }
    CGMapTrafficArea &operator[](int index) __asm__("FUN_0856cd44");
    void append(const CGMapTrafficArea &area) __asm__("FUN_0856d21c");
    void remove(int first, int last) __asm__("FUN_0856cedc");

private:
    int m_count;
    int m_4[9];
};

class CPMapAppTMCConfig {
public:
    void selectMessage(const int &id) __asm__("FUN_0856cd88");
    void requestChangedMessages() __asm__("FUN_0856cf54");
    void responseGetMessages() __asm__("FUN_0856d238");

private:
    int m_0[5];
    CNavPersistenceNotifier m_notifier;
    CTmcResponseListener m_responseListener;
    CTmcDevCtrl *m_devCtrl;
    int m_60[17];
    CTrafficAreaList m_areas;
    CGMapTrafficArea m_selectedArea;
};

void CPMapAppTMCConfig::selectMessage(const int &id)
{
    m_selectedArea = CGMapTrafficArea();
    for (unsigned short i = 0; i < m_areas.count(); i++) {
        if (id == m_areas[i].m_id) {
            m_selectedArea = m_areas[i];
            break;
        }
    }
    m_notifier.notify(0);
}

void CPMapAppTMCConfig::requestChangedMessages()
{
    CTmcMessageStateList states(m_devCtrl->m_states);
    CTmcMessageStateList changed;
    int i = m_areas.count();
    int j;
    while (i != 0) {
        i--;
        int id = m_areas[i].m_id;
        for (j = 0; j < states.count(); j++) {
            if (states[j].m_id == id)
                break;
        }
        if (j == states.count())
            m_areas.remove(i, i);
    }
    for (i = 0; i < states.count(); i++) {
        CTmcMessageState state = states[i];
        for (j = 0; j < m_areas.count(); j++) {
            if (m_areas[j].m_id == state.m_id) {
                if (m_areas[j].m_version != state.m_version) {
                    m_areas.remove(j, j);
                    changed.append(state);
                }
                break;
            }
        }
        if (j == m_areas.count())
            changed.append(state);
    }
    m_devCtrl->requestMessages(&m_responseListener, changed);
}

void CPMapAppTMCConfig::responseGetMessages()
{
    CHBTrace trace(&traceResponseGetMessages);
    CTmcMessage message;
    CTmcMessageList messages;
    CGMapTrafficArea area;
    int status = m_devCtrl->m_responseStatus;
    messages = m_devCtrl->m_messages;
    if (status == 2) {
        CTmcCoordinatesList positions;
        for (int i = 0; i < messages.count(); i++) {
            message = messages[i];
            positions = message.positions();
            if (positions.count() > 0) {
                CTmcPosition position(positions[0].m_longitude, positions[0].m_latitude);
                if (trace.isEnabled(64))
                    trace.debug(s_messagePosition, message.id(), position.toString().c_str());
                area = CGMapTrafficArea(message.id(), position, message.version());
            }
            m_areas.append(area);
        }
    }
}
