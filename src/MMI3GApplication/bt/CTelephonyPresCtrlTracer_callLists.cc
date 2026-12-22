/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo callListTrace __asm__("d_09d0693c");
extern const char msgDumping[] __asm__("s_096fa52c");
extern const char msgIncomplete[] __asm__("s_096fa564");
extern const char msgUnresolved[] __asm__("s_096fa620");
extern const char msgDialedHU[] __asm__("s_096fa5e8");
extern const char msgDialedHUEntry[] __asm__("s_096fa62c");
extern const char msgDialedME[] __asm__("s_096fa664");
extern const char msgDialedMEEntry[] __asm__("s_096fa6a0");
extern const char msgAnsweredHU[] __asm__("s_096fa6d8");
extern const char msgAnsweredHUEntry[] __asm__("s_096fa714");
extern const char msgAnsweredME[] __asm__("s_096fa74c");
extern const char msgAnsweredMEEntry[] __asm__("s_096fa788");
extern const char msgMissedHU[] __asm__("s_096fa7c0");
extern const char msgMissedHUEntry[] __asm__("s_096fa7f4");
extern const char msgMissedME[] __asm__("s_096fa82c");
extern const char msgMissedMEEntry[] __asm__("s_096fa860");

struct CCallListEntry {
    int m_0;
    CHBString m_number;
    CHBString m_name;
    int m_12[2];
    unsigned char m_hour;
    unsigned char m_minute;
    unsigned char m_second;
};

class CCallList {
public:
    int count() const { return m_count; }
    CCallListEntry &operator[](int i) __asm__("FUN_08985708");
    CCallList &operator=(const CCallList &other) __asm__("FUN_08985b70");

private:
    int m_count;
    int m_4[8];
};

class CCallLists {
public:
    CCallList &dialedHU() { return m_dialedHU; }
    CCallList &dialedME() { return m_dialedME; }
    CCallList &answeredHU() { return m_answeredHU; }
    CCallList &answeredME() { return m_answeredME; }
    CCallList &missedHU() { return m_missedHU; }
    CCallList &missedME() { return m_missedME; }

private:
    int m_0[28];
    CCallList m_dialedHU;
    CCallList m_dialedME;
    CCallList m_answeredHU;
    CCallList m_answeredME;
    CCallList m_missedHU;
    CCallList m_missedME;
};

class CTelephonyPresCtrl {
public:
    CCallLists &callLists() { return m_callLists; }

private:
    int m_0[683];
    CCallLists m_callLists;
};

class CTelephonyPresCtrlTracer {
public:
    void dumpCallLists() __asm__("FUN_08985bb0");

private:
    int m_0[14];
    CTelephonyPresCtrl *m_presCtrl;
};

void CTelephonyPresCtrlTracer::dumpCallLists()
{
    CHBTrace trace(&callListTrace);
    trace.info(msgDumping);
    trace.info(msgIncomplete);
    CCallList &calls = m_presCtrl->callLists().dialedHU();
    if (trace.isEnabled(64))
        trace.debug(msgDialedHU, calls.count());
    for (int i = 0; i < calls.count(); i++) {
        if (trace.isEnabled(64)) {
                        const char *number = calls[i].m_number.c_str();
            const char *name = calls[i].m_name.length() != 0 ? calls[i].m_name.c_str() : msgUnresolved;
            unsigned char hour = calls[i].m_hour;
            unsigned char minute = calls[i].m_minute;
            unsigned char second = calls[i].m_second;
            trace.debug(msgDialedHUEntry, i, number, name, hour, minute, second);
        }
    }

    calls = m_presCtrl->callLists().dialedME();
    if (trace.isEnabled(64))
        trace.debug(msgDialedME, calls.count());
    for (int i = 0; i < calls.count(); i++) {
        if (trace.isEnabled(64)) {
                        const char *number = calls[i].m_number.c_str();
            const char *name = calls[i].m_name.length() != 0 ? calls[i].m_name.c_str() : msgUnresolved;
            unsigned char hour = calls[i].m_hour;
            unsigned char minute = calls[i].m_minute;
            unsigned char second = calls[i].m_second;
            trace.debug(msgDialedMEEntry, i, number, name, hour, minute, second);
        }
    }

    calls = m_presCtrl->callLists().answeredHU();
    if (trace.isEnabled(64))
        trace.debug(msgAnsweredHU, calls.count());
    for (int i = 0; i < calls.count(); i++) {
        if (trace.isEnabled(64)) {
                        const char *number = calls[i].m_number.c_str();
            const char *name = calls[i].m_name.length() != 0 ? calls[i].m_name.c_str() : msgUnresolved;
            unsigned char hour = calls[i].m_hour;
            unsigned char minute = calls[i].m_minute;
            unsigned char second = calls[i].m_second;
            trace.debug(msgAnsweredHUEntry, i, number, name, hour, minute, second);
        }
    }

    calls = m_presCtrl->callLists().answeredME();
    if (trace.isEnabled(64))
        trace.debug(msgAnsweredME, calls.count());
    for (int i = 0; i < calls.count(); i++) {
        if (trace.isEnabled(64)) {
                        const char *number = calls[i].m_number.c_str();
            const char *name = calls[i].m_name.length() != 0 ? calls[i].m_name.c_str() : msgUnresolved;
            unsigned char hour = calls[i].m_hour;
            unsigned char minute = calls[i].m_minute;
            unsigned char second = calls[i].m_second;
            trace.debug(msgAnsweredMEEntry, i, number, name, hour, minute, second);
        }
    }

    calls = m_presCtrl->callLists().missedHU();
    if (trace.isEnabled(64))
        trace.debug(msgMissedHU, calls.count());
    for (int i = 0; i < calls.count(); i++) {
        if (trace.isEnabled(64)) {
                        const char *number = calls[i].m_number.c_str();
            const char *name = calls[i].m_name.length() != 0 ? calls[i].m_name.c_str() : msgUnresolved;
            unsigned char hour = calls[i].m_hour;
            unsigned char minute = calls[i].m_minute;
            unsigned char second = calls[i].m_second;
            trace.debug(msgMissedHUEntry, i, number, name, hour, minute, second);
        }
    }

    calls = m_presCtrl->callLists().missedME();
    if (trace.isEnabled(64))
        trace.debug(msgMissedME, calls.count());
    for (int i = 0; i < calls.count(); i++) {
        if (trace.isEnabled(64)) {
                        const char *number = calls[i].m_number.c_str();
            const char *name = calls[i].m_name.length() != 0 ? calls[i].m_name.c_str() : msgUnresolved;
            unsigned char hour = calls[i].m_hour;
            unsigned char minute = calls[i].m_minute;
            unsigned char second = calls[i].m_second;
            trace.debug(msgMissedMEEntry, i, number, name, hour, minute, second);
        }
    }
}
