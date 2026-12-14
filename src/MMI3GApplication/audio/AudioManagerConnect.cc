/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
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

void amRouteActive(AMgr *self) __asm__("FUN_083813a8");
void amRouteActive(AMgr *self)
{
    int id = self->owner->provider->current();
    if (id == -2)
        id = amResolve(self, 0x3ff);
    amRouteCurrent(self->router, id);
}

int amConnect(AMgr *self, const int &src, const int &dst) __asm__("FUN_08381088");
int amConnect(AMgr *self, const int &src, const int &dst)
{
    CHBTrace trace(&traceAudioManagerReq);
    int id = src;
    int res = 0;
    if (id == -2)
        id = amResolve(self, dst);
    if (g_amConnCount > (unsigned)id && !amTableBusy(self->table, id))
        res = amRouteConnect(self->router, id, dst);
    else
        trace.error(msgBadConnection);
    return res;
}

void amDisconnect(AMgr *self, const int &src, const int &dst) __asm__("FUN_08381120");
void amDisconnect(AMgr *self, const int &src, const int &dst)
{
    int id = src;
    if (id == -2)
        id = amResolve(self, dst);
    if (g_amConnCount > (unsigned)id && !amTableBusy(self->table, id)) {
        amRouteDisconnect(self->router, id, dst);
    } else {
        amRouteReject(self, src, dst, 7, 2);
    }
}
