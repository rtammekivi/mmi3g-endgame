/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN18CAdbGetEntryActionC1EP20CAddressbookPresCtrlx=0x08879f24 _ZN21CAdbDeleteEntryActionC1EP20CAddressbookPresCtrlx=0x08879f9c _ZN20CAdbViewWindowActionC1EP20CAddressbookPresCtrlxi=0x0887a1d4 _ZN23CAdbViewWindow2ndActionC1EP20CAddressbookPresCtrlxi=0x0887a200 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceGetEntry __asm__("d_09cff5d0");
extern const CHBTraceInfo traceDeleteEntry __asm__("d_09cff5a0");
extern const CHBTraceInfo traceViewWindow __asm__("d_09cff558");
extern const CHBTraceInfo traceViewWindow2nd __asm__("d_09cff54c");
extern const char sGetEntry[] __asm__("s_096809e0");
extern const char sDeleteEntry[] __asm__("s_09680aa4");
extern const char sViewWindow[] __asm__("s_09680d10");
extern const char sViewWindow2nd[] __asm__("s_09680d40");

class CAddressbookPresCtrl;

class CAdbAction {
public:
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
};

class CAdbGetEntryAction : public CAdbAction {
public:
    CAdbGetEntryAction(CAddressbookPresCtrl *owner, long long id);

private:
    int m_0[5];
};

class CAdbDeleteEntryAction : public CAdbAction {
public:
    CAdbDeleteEntryAction(CAddressbookPresCtrl *owner, long long id);

private:
    int m_0[5];
};

class CAdbViewWindowAction : public CAdbAction {
public:
    CAdbViewWindowAction(CAddressbookPresCtrl *owner, long long id, int movement);

private:
    int m_0[6];
};

class CAdbViewWindow2ndAction : public CAdbAction {
public:
    CAdbViewWindow2ndAction(CAddressbookPresCtrl *owner, long long id, int movement);

private:
    int m_0[6];
};

class CAdbActionQueue {
public:
    void add(CAdbAction *action) __asm__("FUN_08883278");

private:
    int m_0[9];
};

class CAdbEntryData {
public:
    void clear() __asm__("FUN_085be108");
    void reset() __asm__("FUN_085bd384");

private:
    char m_0[0x564 - 0x22c];
};

class CAdbEntryReader {
public:
    void read(CAdbEntryData *data) __asm__("FUN_088836f0");
};

class CAddressbookPresCtrl {
public:
    void requestGetEntry(const long long &id) __asm__("FUN_0887a920");
    void requestDeleteEntry(const long long &id) __asm__("FUN_0887ac74");
    void requestViewWindow(const long long &id, const int &movement) __asm__("FUN_0887b4f8");
    void requestViewWindow2nd(const long long &id, const int &movement) __asm__("FUN_0887b5b8");
    void getEntry(const long long &id) __asm__("FUN_0887aa74");

private:
    static const char *movementName(const int &movement) __asm__("FUN_0887b47c");
    void responseGetEntry(const int &result, CAdbEntryData *data) __asm__("FUN_0887a9a8");

    char m_0[0x19c];
    int m_entryRequested;
    char m_1a0[0x22c - 0x1a0];
    CAdbEntryData m_entry;
    CAdbEntryReader *m_reader;
    char m_568[8];
    CAdbActionQueue m_actions;
};

void CAddressbookPresCtrl::requestGetEntry(const long long &id)
{
    CHBTrace trace(&traceGetEntry);
    trace.info(sGetEntry, id);
    m_actions.add(new CAdbGetEntryAction(this, id));
}

void CAddressbookPresCtrl::requestDeleteEntry(const long long &id)
{
    CHBTrace trace(&traceDeleteEntry);
    trace.info(sDeleteEntry, id);
    m_actions.add(new CAdbDeleteEntryAction(this, id));
}

void CAddressbookPresCtrl::requestViewWindow(const long long &id, const int &movement)
{
    CHBTrace trace(&traceViewWindow);
    if (trace.isEnabled(64))
        trace.debug(sViewWindow, id, movementName(movement));
    m_actions.add(new CAdbViewWindowAction(this, id, movement));
}

void CAddressbookPresCtrl::requestViewWindow2nd(const long long &id, const int &movement)
{
    CHBTrace trace(&traceViewWindow2nd);
    if (trace.isEnabled(64))
        trace.debug(sViewWindow2nd, id, movementName(movement));
    m_actions.add(new CAdbViewWindow2ndAction(this, id, movement));
}

void CAddressbookPresCtrl::getEntry(const long long &id)
{
    if (id == 0) {
        m_entry.clear();
        responseGetEntry(2, &m_entry);
    } else {
        m_entryRequested = 1;
        m_entry.reset();
        m_reader->read(&m_entry);
    }
}
