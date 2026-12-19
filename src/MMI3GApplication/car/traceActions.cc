/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAttach __asm__("d_09cff4e0");
extern const CHBTraceInfo traceToggle __asm__("d_09cff3c0");
extern const char sAttach[] __asm__("s_09680b90");
extern const char sToggle[] __asm__("s_096812f8");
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

struct SToggleOwner {
    char pad[0x224];
    int pending;
};

void attachClient(void *client, void *source) __asm__("FUN_091241a8");
void startTimer(void *timer) __asm__("FUN_08883070");
void attach(SAttachOwner *self) __asm__("FUN_0887afec");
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
