/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioMngWrapper __asm__("d_09cd9180");
extern const char msgUnregister[] __asm__("s_09496508");
extern const char msgMuteOff[] __asm__("s_09496524");
extern const char msgMuteOn[] __asm__("s_0949653c");
extern const char msgRequestAll[] __asm__("s_09496558");

struct AMClients;
struct AMQueue;
struct AMWrapper;
extern AMWrapper *g_amWrapper __asm__("s_09a33530");
AMClients *amLockClients(AMWrapper *) __asm__("FUN_08395324");
void amUnlockClients(AMClients *) __asm__("FUN_08395368");
void amRemoveClient(AMClients *, void *const &) __asm__("FUN_08395814");
void amSetMute(AMClients *, const int &) __asm__("FUN_08395894");
AMQueue *amLockQueue(AMWrapper *) __asm__("FUN_0839075c");
void amUnlockQueue(AMQueue *) __asm__("FUN_083907fc");
void amRequest(AMQueue *, const int &, const int &, int, const int &) __asm__("FUN_08390c3c");

int amUnregister(char *self) __asm__("FUN_083687a4");
int amUnregister(char *self)
{
    CHBTrace trace(&traceAudioMngWrapper);
    trace.info(msgUnregister);
    void *client = self;
    AMClients *c = amLockClients(g_amWrapper);
    amRemoveClient(c, client);
    amUnlockClients(c);
    return 0;
}

int amMute(int on) __asm__("FUN_08368814");
int amMute(int on)
{
    CHBTrace trace(&traceAudioMngWrapper);
    AMClients *c = amLockClients(g_amWrapper);
    if (!on) {
        trace.info(msgMuteOff);
        amSetMute(c, 1);
    } else {
        trace.info(msgMuteOn);
        amSetMute(c, 2);
    }
    amUnlockClients(c);
    return 0;
}

int amRequestAll() __asm__("FUN_083688a8");
int amRequestAll()
{
    CHBTrace trace(&traceAudioMngWrapper);
    AMQueue *q = amLockQueue(g_amWrapper);
    trace.info(msgRequestAll);
    amRequest(q, -3, 0, 1, 2);
    amUnlockQueue(q);
    return 0;
}
