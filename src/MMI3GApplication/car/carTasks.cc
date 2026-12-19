/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN12CCarIntTaskAC1EP10STaskOwneri=0x08879ff4 _ZN12CCarRefTaskAC1EP10STaskOwnerRKi=0x08879ee0 _ZN12CCarIntTaskBC1EP10STaskOwneri=0x0887a598 _ZN9CHBStringD1Ev=0x08077774 _ZN13CCarValueTaskC1EP10STaskOwnerRKi=0x0887d888 _ZN12CCarPairListC1EP10STaskOwnerPKv=0x0887d96c _ZN14CCarStringListC1EP10STaskOwnerPKv=0x0887d7d8 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CHBList.h"

void *operator new(unsigned int size) throw();

struct STaskQueue {
    int pad;
};

struct SNamed {
    int pad;
};

struct STaskOwner {
    char pad[0x198];
    int timer;
    char pad2[0x22c - 0x19c];
    SNamed named;
    char pad3[0x570 - 0x230];
    STaskQueue queue;
};

class CCarTask {
public:
    char data[12];
};

class CCarIntTaskA : public CCarTask {
public:
    CCarIntTaskA(STaskOwner *owner, int v);
    char more[4];
};

class CCarIntTaskB : public CCarTask {
public:
    CCarIntTaskB(STaskOwner *owner, int v);
    char more[4];
};

class CCarRefTaskA : public CCarTask {
public:
    CCarRefTaskA(STaskOwner *owner, const int &v);
    char more[0x15c - 12];
};

class CCarValueTask : public CCarTask {
public:
    CCarValueTask(STaskOwner *owner, const int &v);
    char more[20];
};

class CCarPairList : public CCarTask {
public:
    CCarPairList(STaskOwner *owner, const void *list);
    char more[20];
};

class CCarStringList : public CCarTask {
public:
    CCarStringList(STaskOwner *owner, const void *list);
    char more[16];
};

struct SIntPair {
    int a;
    int b;
};

extern const CHBTraceInfo traceIntTaskA __asm__("d_09cff3fc");
extern const char sIntTaskA[] __asm__("s_09680b5c");
extern const CHBTraceInfo traceRefTaskA __asm__("d_09cff5e8");
extern const char sRefTaskA[] __asm__("s_09680984");
extern const CHBTraceInfo traceIntTaskB __asm__("d_09cff468");
extern const char sIntTaskB[] __asm__("s_09680ee4");
extern const char sIntTaskBOn[] __asm__("s_09680edc");
extern const char sIntTaskBOff[] __asm__("s_09680ee0");

extern const CHBTraceInfo traceValueTask __asm__("d_09cff3f0");
extern const char sValueTask[] __asm__("s_096813bc");
extern const CHBTraceInfo tracePairList __asm__("d_09cff4bc");
extern const char sPairList[] __asm__("s_0968144c");
extern const CHBTraceInfo traceStringList __asm__("d_09cff4d4");
extern const char sStringList[] __asm__("s_09681470");

void postTask(STaskQueue *queue, CCarTask *task) __asm__("FUN_08883278");
void joinPairs(const CHBList<SIntPair> &list, CHBString &out) __asm__("FUN_0887dcf4");
void joinStrings(const CHBList<CHBString> &list, CHBString &out) __asm__("FUN_0887de30");
void postValueTask(STaskOwner *self, const int &v) __asm__("FUN_0887d8d8");
void postPairList(STaskOwner *self, const CHBList<SIntPair> &list) __asm__("FUN_0887dd74");
void postStringList(STaskOwner *self, const CHBList<CHBString> &list) __asm__("FUN_0887de98");
const CHBString &namedText(const SNamed *named) __asm__("FUN_085bd3c4");
void stopTimer(int timer) __asm__("FUN_08094a38");
void postIntTaskA(STaskOwner *self, const int &v) __asm__("FUN_0887af68");
void postRefTaskA(STaskOwner *self, const int &v) __asm__("FUN_0887a798");
void postIntTaskB(STaskOwner *self, const int &v) __asm__("FUN_0887bdb8");

void postIntTaskA(STaskOwner *self, const int &v)
{
    CHBTrace trace(&traceIntTaskA);
    trace.info(sIntTaskA, v);
    postTask(&self->queue, new CCarIntTaskA(self, v));
}

void postRefTaskA(STaskOwner *self, const int &v)
{
    CHBTrace trace(&traceRefTaskA);
    if (trace.isEnabled(64))
        trace.debug(sRefTaskA, namedText(&self->named).c_str());
    postTask(&self->queue, new CCarRefTaskA(self, v));
}

void postIntTaskB(STaskOwner *self, const int &v)
{
    CHBTrace trace(&traceIntTaskB);
    trace.info(sIntTaskB, v ? sIntTaskBOn : sIntTaskBOff);
    if (!v)
        stopTimer(self->timer);
    postTask(&self->queue, new CCarIntTaskB(self, v));
}

void postValueTask(STaskOwner *self, const int &v)
{
    CHBTrace trace(&traceValueTask);
    if (trace.isEnabled(64))
        trace.debug(sValueTask, v);
    postTask(&self->queue, new CCarValueTask(self, v));
}

void postPairList(STaskOwner *self, const CHBList<SIntPair> &list)
{
    CHBTrace trace(&tracePairList);
    CHBString text;
    joinPairs(list, text);
    if (trace.isEnabled(64))
        trace.debug(sPairList, text.c_str());
    postTask(&self->queue, new CCarPairList(self, &list));
}

void postStringList(STaskOwner *self, const CHBList<CHBString> &list)
{
    CHBTrace trace(&traceStringList);
    CHBString text;
    joinStrings(list, text);
    if (trace.isEnabled(64))
        trace.debug(sStringList, text.c_str());
    postTask(&self->queue, new CCarStringList(self, &list));
}
