/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"

class CAMDevCtrl;
CAMDevCtrl *amLock(CAMDevCtrl *c) __asm__("FUN_09131d3c");
void amUnlock(CAMDevCtrl *c) __asm__("FUN_09131d80");
void amRequestAudioConnection(CAMDevCtrl *c, const int *conn) __asm__("FUN_09131e58");
void amReleaseAudioConnection(CAMDevCtrl *c, const int *conn) __asm__("FUN_09131e8c");
void amRequestFadeInConnection(CAMDevCtrl *c, const int *conn) __asm__("FUN_09131ec0");

extern const char msgRequestAudioConnection[] __asm__("s_09631e50");
extern const char msgReleaseAudioConnection[] __asm__("s_09631e70");
extern const char msgRequestFadeInConnection[] __asm__("s_09631e90");

#define CB_TRACE ((const CHBTraceInfo *)0x09cfae8c)
#define CB_DEVCTRL (*(CAMDevCtrl **)0x09a39d40)

int cbRequestAudioConnection(int conn) __asm__("FUN_087e96a0");
int cbRequestAudioConnection(int conn)
{
    CHBTrace trace(CB_TRACE);
    trace.info(msgRequestAudioConnection);
    int id = conn;
    CAMDevCtrl *c = amLock(CB_DEVCTRL);
    amRequestAudioConnection(c, &id);
    amUnlock(c);
    return 0;
}

int cbReleaseAudioConnection(int conn) __asm__("FUN_087e9710");
int cbReleaseAudioConnection(int conn)
{
    CHBTrace trace(CB_TRACE);
    trace.info(msgReleaseAudioConnection);
    int id = conn;
    CAMDevCtrl *c = amLock(CB_DEVCTRL);
    amReleaseAudioConnection(c, &id);
    amUnlock(c);
    return 0;
}

int cbRequestFadeInConnection(int conn) __asm__("FUN_087e9780");
int cbRequestFadeInConnection(int conn)
{
    CHBTrace trace(CB_TRACE);
    trace.info(msgRequestFadeInConnection);
    int id = conn;
    CAMDevCtrl *c = amLock(CB_DEVCTRL);
    amRequestFadeInConnection(c, &id);
    amUnlock(c);
    return 0;
}

struct CAMTimerEvent {
    char m_pad[28];
    int m_id;
};

class CAudioManagementPresCtrlT {
public:
    void onDisplayTimer(const CAMTimerEvent &ev) __asm__("FUN_087e4ff0");
    void onTimerDisplay(const CAMTimerEvent &ev) __asm__("FUN_087e5228");
    void onSinkName(const CAMTimerEvent &ev) __asm__("FUN_087e84e8");
    void onTimerSinkName(const CAMTimerEvent &ev) __asm__("FUN_087e8588");
};

void CAudioManagementPresCtrlT::onTimerDisplay(const CAMTimerEvent &ev)
{
    if (ev.m_id == (int)0xc0000005)
        onDisplayTimer(ev);
}

void CAudioManagementPresCtrlT::onTimerSinkName(const CAMTimerEvent &ev)
{
    if (ev.m_id == (int)0xc0000001)
        onSinkName(ev);
}

#include "CHBString.h"

struct CConsoleCommand;
struct CConsoleArg;
void getArgInt(CConsoleCommand *cmd, CConsoleArg *arg, int *out) __asm__("FUN_0807c07c");
void getArgString(CConsoleCommand *cmd, CConsoleArg *arg, CHBString *out) __asm__("FUN_0807c09c");

class CAMUserDataDevCtrl;
CAMUserDataDevCtrl *udLock(CAMUserDataDevCtrl *c) __asm__("FUN_091ace38");
void udUnlock(CAMUserDataDevCtrl *c) __asm__("FUN_091ace7c");
void udRequestCreateExportFile(CAMUserDataDevCtrl *c, const CHBString &name, unsigned short n) __asm__("FUN_091ad8c4");
void udRequestImportFile(CAMUserDataDevCtrl *c, const CHBString &name, unsigned short n) __asm__("FUN_091ad918");

extern const char msgCreateExportFile[] __asm__("s_09631eb4");
extern const char msgImportFile[] __asm__("s_09631ef4");

int cbRequestCreateExportFile() __asm__("FUN_087e97f0");
int cbRequestCreateExportFile()
{
    CHBTrace trace(CB_TRACE);
    trace.info(msgCreateExportFile);
    CHBString name;
    getArgString((CConsoleCommand *)0x09cfade4, (CConsoleArg *)0x09cfad34, &name);
    int n;
    getArgInt((CConsoleCommand *)0x09cfade4, (CConsoleArg *)0x09cfad24, &n);
    CAMUserDataDevCtrl *c = udLock(*(CAMUserDataDevCtrl **)0x09a39d40);
    udRequestCreateExportFile(c, name, n);
    udUnlock(c);
    return 0;
}

int cbRequestImportFile() __asm__("FUN_087e98a4");
int cbRequestImportFile()
{
    CHBTrace trace(CB_TRACE);
    trace.info(msgImportFile);
    CHBString name;
    getArgString((CConsoleCommand *)0x09cfadc8, (CConsoleArg *)0x09cfad14, &name);
    int n;
    getArgInt((CConsoleCommand *)0x09cfadc8, (CConsoleArg *)0x09cfad04, &n);
    CAMUserDataDevCtrl *c = udLock(*(CAMUserDataDevCtrl **)0x09a39d40);
    udRequestImportFile(c, name, n);
    udUnlock(c);
    return 0;
}

class CAMRegistry;
CAMRegistry *rgLock(CAMRegistry *c) __asm__("FUN_0839075c");
void rgUnlock(CAMRegistry *c) __asm__("FUN_083907fc");
void rgRegisterSource(CAMRegistry *c, const int &id, unsigned char fblock, unsigned char inst, unsigned char nr) __asm__("FUN_08390948");
void rgRegisterSink(CAMRegistry *c, const int &id, unsigned char fblock, unsigned char inst, unsigned char nr) __asm__("FUN_083909fc");
const char *amSinkName(int sink) __asm__("FUN_083816d8");
const char *amSourceName(int src) __asm__("FUN_08381cb0");
extern const char msgRegisterSource[] __asm__("s_09631dc4");
extern const char msgRegisterSink[] __asm__("s_09631e0c");

int cbRegisterSource() __asm__("FUN_087e94c0");
int cbRegisterSource()
{
    CHBTrace trace(CB_TRACE);
    int a, b, c, d;
    getArgInt((CConsoleCommand *)0x09cfae70, (CConsoleArg *)0x09cfadb4, &a);
    getArgInt((CConsoleCommand *)0x09cfae70, (CConsoleArg *)0x09cfada4, &b);
    getArgInt((CConsoleCommand *)0x09cfae70, (CConsoleArg *)0x09cfad94, &c);
    getArgInt((CConsoleCommand *)0x09cfae70, (CConsoleArg *)0x09cfad84, &d);
    int id = a;
    if (trace.isEnabled(64))
        trace.debug(msgRegisterSource, amSinkName(id), b, c, d);
    CAMRegistry *r = rgLock(*(CAMRegistry **)0x09a39d44);
    rgRegisterSource(r, id, b, c, d);
    rgUnlock(r);
    return 0;
}

int cbRegisterSink() __asm__("FUN_087e95b0");
int cbRegisterSink()
{
    CHBTrace trace(CB_TRACE);
    int a, b, c, d;
    getArgInt((CConsoleCommand *)0x09cfae54, (CConsoleArg *)0x09cfad74, &a);
    getArgInt((CConsoleCommand *)0x09cfae54, (CConsoleArg *)0x09cfad64, &b);
    getArgInt((CConsoleCommand *)0x09cfae54, (CConsoleArg *)0x09cfad54, &c);
    getArgInt((CConsoleCommand *)0x09cfae54, (CConsoleArg *)0x09cfad44, &d);
    int id = a;
    if (trace.isEnabled(64))
        trace.debug(msgRegisterSink, amSourceName(id), b, c, d);
    CAMRegistry *r = rgLock(*(CAMRegistry **)0x09a39d44);
    rgRegisterSink(r, id, b, c, d);
    rgUnlock(r);
    return 0;
}

struct CAMEvent {
    char m_pad[28];
    unsigned m_id;
};

class CAudioManagementPresCtrlT2 {
public:
    void onAudioManagementTimer(const CAMEvent &ev) __asm__("FUN_087ea224");
    void onTimer5(const CAMEvent &ev) __asm__("FUN_087e530c");
    void onTimer7(const CAMEvent &ev) __asm__("FUN_087e4940");
    void onTimer8(const CAMEvent &ev) __asm__("FUN_087ea0e0");
};

void CAudioManagementPresCtrlT2::onAudioManagementTimer(const CAMEvent &ev)
{
    switch (ev.m_id) {
    case 0xc0000005:
        onTimer5(ev);
        break;
    case 0xc0000007:
        onTimer7(ev);
        break;
    case 0xc0000008:
        onTimer8(ev);
        break;
    }
}

void mpwCtor(void *w, int pin) __asm__("FUN_087ed290");
void mpwDtor(void *w) __asm__("FUN_087ed31c");
void mpwStart(void *thread, void *w) __asm__("FUN_08083618");

struct CMutePinOwner {
    int m_pin;
    void startWorker(void *thread) __asm__("FUN_087eaa10");
};

void CMutePinOwner::startWorker(void *thread)
{
    char w[60];
    mpwCtor(w, m_pin);
    mpwStart(thread, w);
    mpwDtor(w);
}
