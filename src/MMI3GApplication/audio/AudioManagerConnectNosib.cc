/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioManagerReq __asm__("d_09cd9550");
extern const char msgBadConnection[] __asm__("s_094e182c");
extern const unsigned g_amConnCount __asm__("d_094990e4");

class AMSourceProvider {
public:
    virtual int current();
};

struct AMOwner {
    char pad[36];
    AMSourceProvider *provider;
};

struct AMRouter;
struct AMTable;
struct AMChannelMgr;

struct AMgr {
    char pad[12];
    AMTable *table;
    int m_16;
    AMRouter *router;
    int m_24;
    AMOwner *owner;
};

int amResolve(AMgr *self, int dst) __asm__("FUN_08380e70");
void amRouteCurrent(AMRouter *r, const int &id) __asm__("FUN_0837b018");
AMChannelMgr *amChannels(AMgr *self) __asm__("FUN_08380620");
int amChannelReq(AMChannelMgr *c, int a) __asm__("FUN_083837b4");
int amTableBusy(AMTable *t, int id) __asm__("FUN_0837d37c");
int amRouteConnect(AMRouter *r, const int &id, const int &dst) __asm__("FUN_0837af1c");
void amRouteDisconnect(AMRouter *r, const int &id, const int &dst) __asm__("FUN_0837af08");
void amRouteReject(AMgr *self, const int &src, const int &dst, const unsigned char &a, const unsigned char &b) __asm__("FUN_08380cb0");

int amChannelRequest(AMgr *self, int a) __asm__("FUN_083813ec");
int amChannelRequest(AMgr *self, int a)
{
    AMChannelMgr *c = amChannels(self);
    if (!c)
        return 0;
    return amChannelReq(c, a);
}
