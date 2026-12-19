/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAttach __asm__("d_09cff4e0");
extern const CHBTraceInfo traceToggle __asm__("d_09cff3c0");
extern const char sAttach[] __asm__("s_09680b90");
extern const char sToggle[] __asm__("s_096812f8");
extern const CHBTraceInfo traceFlag __asm__("d_09cfe1d0");
extern const char sFlag[] __asm__("s_09670580");
extern const CHBTraceInfo tracePost __asm__("d_09cff594");
extern const char sPost[] __asm__("s_09680ac8");
extern const char sPostOn[] __asm__("s_096809a8");
extern const char sPostOff[] __asm__("s_096809ac");
extern const CHBTraceInfo tracePost2 __asm__("d_09cff354");
extern const char sPost2[] __asm__("s_09680eb4");

extern const CHBTraceInfo traceReset __asm__("d_09cfe038");
extern const char sReset[] __asm__("s_0966d974");
extern const CHBTraceInfo traceIdDispatch __asm__("d_09cfe2e4");

extern const CHBTraceInfo traceSetup __asm__("d_09cff3a8");
extern const char sSetup[] __asm__("s_09681088");
extern const CHBTraceInfo traceWake __asm__("d_09cfde70");
extern const char sWake[] __asm__("s_0966c1b0");
extern const CHBTraceInfo traceWake2 __asm__("d_09cfde64");
extern const char sWake2[] __asm__("s_0966c1c4");
extern const CHBTraceInfo traceConnect __asm__("d_09cff384");
extern const char sConnect[] __asm__("s_09681584");
extern const CHBTraceInfo traceLevel __asm__("d_09cff144");
extern const char sLevel[] __asm__("s_0967cbd0");
extern const CHBTraceInfo traceCodeLookup __asm__("d_09cfdf0c");
extern const unsigned char tracedCodeTable[] __asm__("d_0966f0cc");
extern const CHBTraceInfo traceCodeLookup8 __asm__("d_09cfdf18");
extern const unsigned char tracedCodeTable8[] __asm__("d_0966f0d4");
extern const CHBTraceInfo traceSelect __asm__("d_09cff318");
extern const char sSelectFmt[] __asm__("s_09680fc8");
extern const char sSelectOn[] __asm__("s_09680a34");
extern const char sSelectOff[] __asm__("s_09680a3c");

struct SAttachOwner {
    char pad[20];
    char client[460];
    char source[912];
    char timer[4];
};

struct SFlagOwner {
    int pad[6];
    int handle;
};

struct SResetOwner {
    int pad[9];
    int enabled;
    int pad2;
    int handle;
    int connected;
};

struct SIdMsg {
    char pad[26];
    unsigned short id;
};

struct SIdOwner;

struct SWakeOwner {
    int pad[9];
    int enabled;
    int pad2[5];
    int handle;
    int ready;
    int connected;
};

struct SLevelTarget {
    char pad[0x1fc];
    int pad2[4];
    int handle;
};

struct SToggleOwner {
    char pad[0x224];
    int pending;
};

void attachClient(void *client, void *source) __asm__("FUN_091241a8");
void startTimer(void *timer) __asm__("FUN_08883070");
void attach(SAttachOwner *self) __asm__("FUN_0887afec");
char *resolveFlagA(int handle) __asm__("FUN_091e4770");
char *resolveFlagB(int handle) __asm__("FUN_091e4788");
char *resolveFlagC(int handle) __asm__("FUN_091e4698");
int propByte(char *p) __asm__("FUN_0809d03c");
int setFlagByte(char *target, unsigned char v) __asm__("FUN_088589f8");
void commitFlag(char *target, int a, int b) __asm__("FUN_08c5c738");
void postValue(void *client, const int &v) __asm__("FUN_09124888");
void postValue2(void *client, const int &v) __asm__("FUN_09124610");

void setBit4(SFlagOwner *self, const int &on) __asm__("FUN_08859550");
unsigned char readFlagByte(SFlagOwner *self) __asm__("FUN_0885a3a8");
void post(SAttachOwner *self, const int &v) __asm__("FUN_0887acfc");
void post2(SAttachOwner *self, const int &v) __asm__("FUN_0887bd2c");

void logReset(SResetOwner *self, int a, const char *msg, int v) __asm__("FUN_0885777c");
int resolveReset(int handle) __asm__("FUN_091e443e");
int setReset(int target, int v) __asm__("FUN_0885329c");
void reset(SResetOwner *self) __asm__("FUN_08853f28");
void handleId430(SIdOwner *self, int v) __asm__("FUN_0885b9ac");
void handleId431(SIdOwner *self, int v) __asm__("FUN_0885baa8");
void dispatchId(SIdOwner *self, const SIdMsg &m, int v) __asm__("FUN_0885bd5c");
extern const CHBTraceInfo traceRemap8 __asm__("d_09cfd948");
extern const char sRemap8Unknown[] __asm__("s_09668564");
int remap8(void *self, unsigned int v) __asm__("FUN_08846094");

void setupClient(void *client, int a, const int &b) __asm__("FUN_091242fc");
void setup(SAttachOwner *self, int a, const int &b) __asm__("FUN_0887c350");
void logWake(SWakeOwner *self, int a, const char *msg, int v) __asm__("FUN_0885777c");
int resolveWake(int handle) __asm__("FUN_091f3782");
int setWake(int target, int v) __asm__("FUN_0884f434");
int setWakeState(int target, int v) __asm__("FUN_08c5b6ac");
void wake(SWakeOwner *self) __asm__("FUN_08850544");
void wake2(SWakeOwner *self) __asm__("FUN_088505c4");
void connectClient(void *client, int a, int b) __asm__("FUN_09125190");
void notifyConnected(int b) __asm__("FUN_0887e484");
void connect(SAttachOwner *self, int a, int b) __asm__("FUN_0887e67c");
int resolveLevel(int handle) __asm__("FUN_091f39c6");
int setLevelValue(int target, int v) __asm__("FUN_088725dc");
int setLevelState(int target, int v) __asm__("FUN_08c65774");
void applyLevelValue(SLevelTarget *self, const int &v) __asm__("FUN_08873760");
unsigned char lookupTracedCode(void *self, unsigned char *out, unsigned char v) __asm__("FUN_08854994");
unsigned char lookupTracedCode8(void *self, unsigned char *out, unsigned char v) __asm__("FUN_08855084");
void sendToggle(SToggleOwner *self, const int &v) __asm__("FUN_0887c980");
void toggle(SToggleOwner *self) __asm__("FUN_0887ca28");
void sendToggleFor(SToggleOwner *self, int a, int b, int c) __asm__("FUN_0887cb00");
void applySelect(void *self, int v) __asm__("FUN_0887c0d4");
void select(void *self, int v) __asm__("FUN_0887c0f8");

void attach(SAttachOwner *self)
{
    CHBTrace trace(&traceAttach);
    attachClient(self->client, self->source);
    trace.info(sAttach);
    startTimer(self->timer);
}

void toggle(SToggleOwner *self)
{
    CHBTrace trace(&traceToggle);
    if (self->pending) {
        self->pending = 0;
    } else {
        trace.info(sToggle);
        sendToggle(self, 0);
    }
}

void sendToggleFor(SToggleOwner *self, int a, int b, int c)
{
    if (!a && !b) {
        if (c)
            sendToggle(self, 4);
        else
            sendToggle(self, 3);
    } else {
        sendToggle(self, 1);
    }
}

void select(void *self, int v)
{
    CHBTrace trace(&traceSelect);
    trace.info(sSelectFmt, v == 1 ? sSelectOn : sSelectOff);
    applySelect(self, v);
}

void connect(SAttachOwner *self, int a, int b)
{
    CHBTrace trace(&traceConnect);
    connectClient(self->client, a, b);
    trace.info(sConnect);
    notifyConnected(b);
    startTimer(self->timer);
}

void applyLevelValue(SLevelTarget *self, const int &v)
{
    CHBTrace trace(&traceLevel);
    trace.info(sLevel, v);
    setLevelValue(resolveLevel(self->handle), v);
    setLevelState(resolveLevel(self->handle), 2);
}

unsigned char lookupTracedCode(void *self, unsigned char *out, unsigned char v)
{
    CHBTrace trace(&traceCodeLookup);
    for (unsigned char i = 0; i < 7; i++) {
        if (tracedCodeTable[i] == v) {
            *out = tracedCodeTable[i];
            return *out;
        }
    }
    return *out;
}

unsigned char lookupTracedCode8(void *self, unsigned char *out, unsigned char v)
{
    CHBTrace trace(&traceCodeLookup8);
    for (unsigned char i = 0; i < 8; i++) {
        if (tracedCodeTable8[i] == v) {
            *out = tracedCodeTable8[i];
            return *out;
        }
    }
    return *out;
}

void setBit4(SFlagOwner *self, const int &on)
{
    unsigned char b = propByte(resolveFlagA(self->handle) + 0x208);
    if (on)
        b |= 16;
    else
        b &= 0xef;
    setFlagByte(resolveFlagB(self->handle), b);
    commitFlag(resolveFlagB(self->handle), 0, 1);
}

unsigned char readFlagByte(SFlagOwner *self)
{
    CHBTrace trace(&traceFlag);
    trace.info(sFlag, (unsigned char)propByte(resolveFlagC(self->handle) + 0x2e0));
    unsigned char v = propByte(resolveFlagC(self->handle) + 0x2e0);
    return v;
}

void post(SAttachOwner *self, const int &v)
{
    CHBTrace trace(&tracePost);
    int value = v;
    postValue(self->client, value);
    trace.info(sPost, !v ? sPostOn : sPostOff);
    startTimer(self->timer);
}

void post2(SAttachOwner *self, const int &v)
{
    CHBTrace trace(&tracePost2);
    int value = v;
    postValue2(self->client, value);
    trace.info(sPost2, !v ? sPostOn : sPostOff);
    startTimer(self->timer);
}

void reset(SResetOwner *self)
{
    CHBTrace trace(&traceReset);
    logReset(self, 0, sReset, self->connected);
    if (self->enabled == 1 && self->connected == 1) {
        setReset(resolveReset(self->handle), 0);
        setLevelState(resolveReset(self->handle), 2);
    }
}

void dispatchId(SIdOwner *self, const SIdMsg &m, int v)
{
    CHBTrace trace(&traceIdDispatch);
    switch (m.id) {
    case 0x430:
        handleId430(self, v);
        break;
    case 0x431:
        handleId431(self, v);
        break;
    }
}

void setup(SAttachOwner *self, int a, const int &b)
{
    CHBTrace trace(&traceSetup);
    trace.info(sSetup, b ? sPostOn : sPostOff);
    setupClient(self->client, a, b);
    startTimer(self->timer);
}

void wake(SWakeOwner *self)
{
    CHBTrace trace(&traceWake);
    logWake(self, 1, sWake, self->connected);
    if (self->enabled == 1 && self->connected == 1) {
        setWake(resolveWake(self->handle), 1);
        setWakeState(resolveWake(self->handle), 0);
    }
}

void wake2(SWakeOwner *self)
{
    CHBTrace trace(&traceWake2);
    logWake(self, 1, sWake2, self->connected);
    if (self->enabled == 1 && self->ready == 1) {
        setWake(resolveWake(self->handle), 2);
        setWakeState(resolveWake(self->handle), 0);
    }
}

int remap8(void *self, unsigned int v)
{
    CHBTrace trace(&traceRemap8);
    switch (v) {
    case 0:
        return 0;
    case 1:
        return 2;
    case 2:
        return 4;
    case 3:
        return 3;
    case 4:
        return 6;
    case 5:
        return 1;
    case 6:
        return 5;
    case 7:
        return 7;
    }
    trace.warning(sRemap8Unknown);
    return 0;
}

struct SNameList {
    int count;
    int size() const { return count; }
};

extern const CHBTraceInfo traceNameList __asm__("d_09cff4c8");
extern const char sNameList[] __asm__("s_096815a0");
extern const char sNameListItem[] __asm__("s_096814e0");
void postNameList(void *client, SNameList *list, const int &arg) __asm__("FUN_09125314");
char *nameListAt(SNameList *list, int i) __asm__("FUN_0883c2e0");
long long nameListId(char *item) __asm__("FUN_0907311a");
char **nameListName(char *item) __asm__("FUN_09073158");
void sendNameList(SAttachOwner *self, SNameList *list, const int &arg) __asm__("FUN_0887e788");

void sendNameList(SAttachOwner *self, SNameList *list, const int &arg)
{
    CHBTrace trace(&traceNameList);
    postNameList(self->client, list, arg);
    trace.info(sNameList);
    for (int i = 0; i < list->count; i++) {
        if (trace.isEnabled(64)) {
            long long id = nameListId(nameListAt(list, i));
            char *name = *nameListName(nameListAt(list, i));
            trace.debug(sNameListItem, id, name + 17);
        }
    }
    startTimer(self->timer);
}

struct SKeyListOwner {
    char pad[20];
    char client[0x37c - 20];
    SNameList list;
    char pad2[0x570 - 0x37c - sizeof(SNameList)];
    char timer[4];
};

extern const CHBTraceInfo traceKeyList __asm__("d_09cff390");
extern const char sKeyList[] __asm__("s_096815c8");
void postKeyList(void *client, SNameList *list) __asm__("FUN_09124108");
char *keyListAt(SNameList *list, int i) __asm__("FUN_0887e870");
long long keyListId(char *item) __asm__("FUN_085bd450");
char **keyListName(char *item) __asm__("FUN_085bd3c4");
void sendKeyList(SKeyListOwner *self) __asm__("FUN_0887e8ac");

void sendKeyList(SKeyListOwner *self)
{
    CHBTrace trace(&traceKeyList);
    postKeyList(self->client, &self->list);
    trace.info(sKeyList);
    for (int i = 0; i < self->list.size(); i++) {
        if (trace.isEnabled(64)) {
            long long id = keyListId(keyListAt(&self->list, i));
            char *name = *keyListName(keyListAt(&self->list, i));
            trace.debug(sNameListItem, id, name + 17);
        }
    }
    startTimer(self->timer);
}

struct SAddrList {
    int count;
};

extern const CHBTraceInfo traceAddrListInfo __asm__("d_09cff360");
extern const char sAddrList[] __asm__("s_096814a0");
extern const char sAddrListYes[] __asm__("s_09681498");
extern const char sAddrListNo[] __asm__("s_0968149c");
char *addrListAt(SAddrList *list, int i) __asm__("FUN_0883bbec");
long long addrListId(char *item) __asm__("FUN_09073316");
char **addrListName(char *item) __asm__("FUN_09073384");
void traceAddrList(SAddrList *list, const int &kind, char *const &from, char *const &to, const int &flag)
    __asm__("FUN_0887df54");

void traceAddrList(SAddrList *list, const int &kind, char *const &from, char *const &to, const int &flag)
{
    CHBTrace trace(&traceAddrListInfo);
    if (trace.isEnabled(64))
        trace.debug(sAddrList, kind, from + 17, to + 17, flag ? sAddrListYes : sAddrListNo);
    for (int i = 0; i < list->count; i++) {
        if (trace.isEnabled(64)) {
            long long id = addrListId(addrListAt(list, i));
            char *name = *addrListName(addrListAt(list, i));
            trace.debug(sNameListItem, id, name + 17);
        }
    }
}

extern const CHBTraceInfo traceAddrFlagsInfo __asm__("d_09cff36c");
extern const char sAddrFlags[] __asm__("s_09681544");
extern const char sAddrFlagA[] __asm__("s_09681534");
extern const char sAddrFlagNo[] __asm__("s_09681538");
extern const char sAddrFlagB[] __asm__("s_0968153c");
extern const char sAddrFlagC[] __asm__("s_09681540");
int addrListKind(char *item) __asm__("FUN_0907333a");
int addrListFlagA(char *item) __asm__("FUN_090733ba");
int addrListFlagB(char *item) __asm__("FUN_090733dc");
int addrListFlagC(char *item) __asm__("FUN_090733fe");
void traceAddrFlags(SAddrList *list) __asm__("FUN_0887e484");

void traceAddrFlags(SAddrList *list)
{
    CHBTrace trace(&traceAddrFlagsInfo);
    for (int i = 0; i < list->count; i++) {
        if (trace.isEnabled(64)) {
            int kind = addrListKind(addrListAt(list, i));
            long long id = addrListId(addrListAt(list, i));
            char *name = *addrListName(addrListAt(list, i)) + 17;
            const char *a = addrListFlagA(addrListAt(list, i)) > 0 ? sAddrFlagA : sAddrFlagNo;
            const char *b = addrListFlagB(addrListAt(list, i)) > 0 ? sAddrFlagB : sAddrFlagNo;
            const char *c = addrListFlagC(addrListAt(list, i)) > 0 ? sAddrFlagC : sAddrFlagNo;
            trace.debug(sAddrFlags, kind, name, id, a, b, c);
        }
    }
}
