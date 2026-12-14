/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void opDeleteArr(void *p) __asm__("FUN_0807e79c");
void *opNewArr(unsigned n) __asm__("FUN_0807e760");
void hbListInit(void *list, int capacity) __asm__("FUN_0808489c");

struct IntList {
    int m_count;
    int m_capacity;
    int *m_data;
    int m_c;
    void freeData() __asm__("FUN_087f1894");
    void init(int cap) __asm__("FUN_087f19d4");
    int lastIndexOf(const int &v) const __asm__("FUN_087f159c");
    void append(const int &v) __asm__("FUN_087f1c14");
    void remove(int first, int last) __asm__("FUN_087f215c");
    void removeValue(const int &v) __asm__("FUN_087f21bc");
    const int &at(int i) const __asm__("FUN_087f1a90");
};

int hbListCheckRemove(const void *list, int first, int last, int line) __asm__("FUN_08084924");

void IntList::remove(int first, int last)
{
    if (hbListCheckRemove(this, first, last, 779)) {
        int j = last + 1;
        int d = first;
        while (j < m_count) {
            m_data[d] = m_data[j];
            d++;
            j++;
        }
        m_count += first - last - 1;
    }
}

void IntList::removeValue(const int &v)
{
    int i = lastIndexOf(v);
    if (i >= 0)
        remove(i, i);
}

void IntList::freeData()
{
    if (m_data)
        opDeleteArr(m_data);
    m_data = 0;
}

void IntList::init(int cap)
{
    hbListInit(this, cap);
    m_data = (int *)opNewArr(m_capacity << 2);
    m_c = 0;
}

int IntList::lastIndexOf(const int &v) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
    again:
        i--;
        if (i != -1 && v != m_data[i])
            goto again;
    }
    return i;
}

struct CMicProxy {
    void setMode(const int &mode) __asm__("FUN_08fb5fa0");
};

struct CMicHandler {
    char m_pad[32];
    CMicProxy *m_proxy;
    void setPreProcessing(const int &on) __asm__("FUN_087f15cc");
};

void CMicHandler::setPreProcessing(const int &on)
{
    if (on)
        m_proxy->setMode(0);
    else
        m_proxy->setMode(1);
}

struct CMicEvent {
    char m_pad[28];
    unsigned m_id;
};

extern const char msgMicPreProcessing[] __asm__("s_096379c8");

class CMicHandler2 {
public:
    void onEvent(const CMicEvent &ev) __asm__("FUN_087f182c");
    void switchMicMode() __asm__("FUN_087f1710");
    char m_pad[92];
    int m_newMode;
};

void CMicHandler2::onEvent(const CMicEvent &ev)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb330);
    if (ev.m_id == 0xc0000002) {
        trace.info(msgMicPreProcessing);
        m_newMode = 0;
        switchMicMode();
    }
}

void micUnregisterDevCtrl(const char *name) __asm__("FUN_08fb5ec8");
void micUnregister(const char *name) __asm__("FUN_091406b0");
void micListDtor(char *p) __asm__("FUN_087f1894");
void micBase2Dtor(char *p) __asm__("FUN_08fb6564");
void micBase1Dtor(char *p) __asm__("FUN_09140e20");
void opDelete(void *p) __asm__("FUN_0807e414");
extern const char nameMicrophoneDevCtrl[] __asm__("s_096379ec");
extern const char nameBths1[] __asm__("s_09637a00");
extern const char nameBths2[] __asm__("s_09637a08");

void micDelete(char *self) __asm__("FUN_087f18c8");
void micDelete(char *self)
{
    char *base2 = self + 16;
    *(int *)self = 0x09637018;
    *(int *)(self + 16) = 0x09637018 + 24;
    micUnregisterDevCtrl(nameMicrophoneDevCtrl);
    micUnregister(nameBths1);
    micUnregister(nameBths2);
    micListDtor(self + 72);
    micListDtor(self + 56);
    micBase2Dtor(base2);
    micBase1Dtor(self);
    opDelete(self);
}

const char *connectionName(const int &conn) __asm__("FUN_087e41e4");
extern const char msgMicMode2[] __asm__("s_09637a24");
extern const char msgMicMode3[] __asm__("s_09637a4c");
extern const char msgMicMode6[] __asm__("s_09637a74");
extern const char msgMicMode7[] __asm__("s_09637a9c");
extern const char msgMicMode8[] __asm__("s_09637ac4");
extern const char msgMicModeNone[] __asm__("s_09637aec");
extern const char msgMicConnAdded[] __asm__("s_09637b10");
extern const char msgMicConnect[] __asm__("s_09637b40");
extern const char msgMicKnown[] __asm__("s_09637b64");
extern const char msgMicActive[] __asm__("s_09637b8c");
extern const char msgMicNotify[] __asm__("s_09637bb8");
class CMicListener {
public:
    virtual void l0(); virtual void l1(); virtual void l2(); virtual void l3();
    virtual void l4(); virtual void l5(); virtual void l6(); virtual void l7();
    virtual void l8(); virtual void l9(); virtual void l10(); virtual void l11();
    virtual void l12();
    virtual void connected(const int &conn);
};
struct CMicOwner {
    CMicListener *listener() { return (CMicListener *)((char *)this + 108); }
};
class CMicHandler3 {
public:
    void stopAudioDone(const int &conn) __asm__("FUN_087f21f4");
    void connect(const int &conn) __asm__("FUN_087f1d68");
    void setMicMode(const int &conn) __asm__("FUN_087f1c30");
    void switchMicMode() __asm__("FUN_087f1710");
    char m_pad[44];
    CMicOwner *m_owner;
    int m_mode;
    int m_pad2;
    IntList m_active;
    IntList m_known;
};
void CMicHandler3::setMicMode(const int &conn)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb324);
    switch (conn) {
    case 86: case 112:
        trace.info(msgMicMode2);
        m_mode = 2;
        break;
    case 88: case 103: case 104:
        trace.info(msgMicMode3);
        m_mode = 3;
        break;
    case 99:
        trace.info(msgMicMode6);
        m_mode = 6;
        break;
    case 110:
        trace.info(msgMicMode7);
        m_mode = 7;
        break;
    case 111:
        trace.info(msgMicMode8);
        m_mode = 8;
        break;
    case 87: case 89: case 90: case 97: case 98: case 114: case 115:
        break;
    default:
        trace.info(msgMicModeNone);
        m_mode = 0;
        return;
    }
    if (m_active.lastIndexOf(conn) == -1) {
        m_active.append(conn);
        if (trace.isEnabled(64)) {
            int n = m_active.m_count;
            trace.debug(msgMicConnAdded, connectionName(conn), n);
        }
    }
}

extern const char msgMicStopAudioDone[] __asm__("s_09637cc8");
extern const char msgMicRemovedAudio[] __asm__("s_09637cdc");
extern const char msgMicRemovedMic[] __asm__("s_09637d08");
extern const char msgMicNoItems[] __asm__("s_09637d38");
extern const char msgMicSwitchTo[] __asm__("s_09637d44");
extern const char msgMicWait[] __asm__("s_09637d68");
extern const char msgMicFirst[] __asm__("s_09637d94");
extern const char msgMicSecond[] __asm__("s_09637dac");

void CMicHandler3::stopAudioDone(const int &conn)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb324);
    if (trace.isEnabled(64))
        trace.debug(msgMicStopAudioDone, connectionName(conn));
    switch (conn) {
    case 86: case 87: case 88: case 89: case 90:
    case 97: case 98: case 99:
    case 103: case 104:
    case 110: case 111: case 112:
    case 114: case 115:
        break;
    default:
        return;
    }
    IntList &known = m_known;
    if (known.lastIndexOf(conn) != -1) {
        if (trace.isEnabled(64))
            trace.debug(msgMicRemovedAudio, known.m_count);
        known.removeValue(conn);
    }
    if (m_active.lastIndexOf(conn) != -1) {
        if (trace.isEnabled(64))
            trace.debug(msgMicRemovedMic, m_active.m_count);
        m_active.removeValue(conn);
        int n = m_active.m_count;
        switch (n) {
        case 0:
            trace.info(msgMicNoItems);
            m_mode = n;
            switchMicMode();
            break;
        case 1:
            if (known.lastIndexOf(m_active.at(0)) != -1) {
                if (trace.isEnabled(64))
                    trace.debug(msgMicSwitchTo, connectionName(m_active.at(0)));
                setMicMode(m_active.at(0));
                switchMicMode();
            } else {
                trace.info(msgMicWait);
            }
            break;
        default:
            if (trace.isEnabled(64))
                trace.debug(msgMicFirst, connectionName(m_active.at(0)));
            if (trace.isEnabled(64))
                trace.debug(msgMicSecond, connectionName(m_active.at(1)));
            break;
        }
    }
}

void CMicHandler3::connect(const int &conn)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb324);
    if (trace.isEnabled(64))
        trace.debug(msgMicConnect, connectionName(conn));
    IntList &known = m_known;
    if (known.lastIndexOf(conn) == -1) {
        known.append(conn);
        if (trace.isEnabled(64))
            trace.debug(msgMicKnown, known.m_count);
    }
    if (m_active.lastIndexOf(conn) == -1) {
        m_active.append(conn);
        if (trace.isEnabled(64))
            trace.debug(msgMicActive, m_active.m_count);
        setMicMode(conn);
    }
    if (m_active.m_count == 1)
        switchMicMode();
    trace.info(msgMicNotify);
    m_owner->listener()->connected(conn);
}

struct CBthsDevice {
    char m_pad[0xa0];
    int m_state;
};

struct CBthsEvent {
    char m_pad[20];
    CBthsDevice *m_device;
    int m_type;
    unsigned m_id;
};

class CMicListener2 {
public:
    virtual void l0(); virtual void l1(); virtual void l2(); virtual void l3();
    virtual void l4(); virtual void l5(); virtual void l6(); virtual void l7();
    virtual void l8(); virtual void l9(); virtual void l10();
    virtual void stopConnection(const int &conn);
};
struct CMicOwner2 {
    CMicListener2 *listener() { return (CMicListener2 *)((char *)this + 108); }
};

extern const char strOn[] __asm__("s_09637894");
extern const char strOff[] __asm__("s_09637898");
extern const char msgBths1[] __asm__("s_09637bd4");
extern const char msgBths2[] __asm__("s_09637bec");
extern const char msgStopConnection[] __asm__("s_09637c04");
extern const char msgBthsSwitchError[] __asm__("s_09637c28");
extern const char msgSwitchAudio[] __asm__("s_09637c64");
extern const char msgInvalidRequest[] __asm__("s_09637c98");
extern const char msgSameBths[] __asm__("s_09637ca8");

class CMicHandler4 {
public:
    void onBthsEvent(const CBthsEvent &ev) __asm__("FUN_087f1e78");
    void switchAudioBTHS(const int &conn, const int &on) __asm__("FUN_087f2004");
    void connect(const int &conn) __asm__("FUN_087f1d68");
    void setMicMode(const int &conn) __asm__("FUN_087f1c30");
    void switchMicMode() __asm__("FUN_087f1710");
    void muteByConnection(const int &old, int &current, const int &on) __asm__("FUN_087f1604");
    char m_pad[36];
    CBthsDevice *m_bths1;
    CBthsDevice *m_bths2;
    CMicOwner2 *m_owner;
    int m_mode;
    int m_current;
    IntList m_active;
    IntList m_known;
};

void CMicHandler4::onBthsEvent(const CBthsEvent &ev)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb330);
    if (ev.m_type == 0x200 && ev.m_id == 0x80000000) {
        int conn = 110;
        int state;
        CBthsDevice *dev = ev.m_device;
        if (dev == m_bths1) {
            const int *p = &dev->m_state;
            state = *p;
            trace.info(msgBths1, state ? strOn : strOff);
        } else {
            const CBthsDevice *d2 = m_bths2;
            const int *p = &d2->m_state;
            state = *p;
            conn = 111;
            trace.info(msgBths2, state ? strOn : strOff);
        }
        if (m_current == conn) {
            if (state) {
                connect(conn);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(msgStopConnection, connectionName(conn));
                m_current = state;
                m_owner->listener()->stopConnection(conn);
                if (m_mode == 7 || m_mode == 8) {
                    trace.info(msgBthsSwitchError);
                    if (m_known.lastIndexOf(99) != 1)
                        m_mode = 6;
                    else
                        m_mode = 0;
                }
            }
            switchMicMode();
        } else {
            if (trace.isEnabled(64))
                trace.debug(msgStopConnection, connectionName(conn));
            m_owner->listener()->stopConnection(conn);
            muteByConnection(0, m_current, 1);
        }
    }
}

void CMicHandler4::switchAudioBTHS(const int &conn, const int &on)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb318);
    if (trace.isEnabled(64))
        trace.debug(msgSwitchAudio, connectionName(m_current), connectionName(conn),
                    on ? strOn : strOff);
    if (m_current != conn && !on) {
        trace.info(msgInvalidRequest);
        return;
    }
    int old = m_current;
    if (conn != 110 && conn != 111)
        return;
    m_current = conn;
    if (on) {
        setMicMode(conn);
    } else if (m_known.lastIndexOf(99) != 1) {
        setMicMode(99);
    } else {
        setMicMode(0);
    }
    if (m_current == old && on) {
        trace.info(msgSameBths);
        return;
    }
    muteByConnection(old, m_current, on);
}

class CMicProxy2 {
public:
    void setNotification(unsigned id, void *listener) __asm__("FUN_08fb5f28");
    void setMicMode(const int &mode) __asm__("FUN_08fb5fd4");
    char m_pad[112];
    int m_mode;
};

extern const char msgMicSetNotification[] __asm__("s_096378d4");
extern const char msgMicProcessing[] __asm__("s_096378f0");
extern const char msgMicSwitch[] __asm__("s_09637908");
extern const char msgMicSame[] __asm__("s_09637944");
extern const char msgMicStop[] __asm__("s_0963796c");
extern const char msgMicSend[] __asm__("s_0963799c");

class CMicHandler5 {
public:
    void switchMicMode() __asm__("FUN_087f1710");
    char m_pad[16];
    char m_listener[16];
    CMicProxy2 *m_proxy;
    char m_pad2[12];
    int m_mode;
    char m_pad3[36];
    int m_notified;
    int m_busy;
};

void CMicHandler5::switchMicMode()
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb324);
    if (m_notified == 0) {
        trace.info(msgMicSetNotification);
        m_notified = 1;
        m_busy = 1;
        m_proxy->setNotification(0xc0000002, m_listener);
        return;
    }
    int busy = m_busy;
    if (busy) {
        trace.info(msgMicProcessing);
        return;
    }
    const int &cur = m_proxy->m_mode;
    trace.info(msgMicSwitch, cur, m_mode);
    if (cur == m_mode) {
        trace.info(msgMicSame, m_mode);
        return;
    }
    m_busy = 1;
    if (cur != 0) {
        trace.info(msgMicStop, cur);
        m_proxy->setMicMode(0);
    } else {
        trace.info(msgMicSend, m_mode);
        m_proxy->setMicMode(m_mode);
    }
}

extern const char msgMicMuteOff110[] __asm__("s_09637864");
extern const char msgMicMuteOff111[] __asm__("s_0963787c");
extern const char textMicOn[] __asm__("s_09637894");
extern const char textMicOff[] __asm__("s_09637898");
extern const char msgMicMute110[] __asm__("s_0963789c");
extern const char msgMicMute111[] __asm__("s_096378b8");
class CMicHandler6;
struct CMicMuteProxy {
    int setMute(CMicHandler6 *client, const int &on) __asm__("FUN_091407d8");
};
class CMicHandler6 {
public:
    void setMute(const int &active, const int &conn, const int &on) __asm__("FUN_087f1604");
    char m_pad[36];
    CMicMuteProxy *m_proxy110;
    CMicMuteProxy *m_proxy111;
};
void CMicHandler6::setMute(const int &active, const int &conn, const int &on)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb318);
    int muted;
    if (on)
        muted = 1;
    else
        muted = 0;
    int value = muted;
    if (active != 0 && on != 0) {
        switch (active) {
        case 110:
            trace.info(msgMicMuteOff110);
            m_proxy110->setMute(this, 0);
            break;
        case 111:
            trace.info(msgMicMuteOff111);
            m_proxy111->setMute(this, 0);
            break;
        }
    } else {
        switch (conn) {
        case 110:
            trace.info(msgMicMute110, on ? textMicOn : textMicOff);
            m_proxy110->setMute(this, value);
            break;
        case 111:
            trace.info(msgMicMute111, on ? textMicOn : textMicOff);
            m_proxy111->setMute(this, value);
            break;
        }
    }
}
