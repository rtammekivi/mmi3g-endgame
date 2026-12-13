/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CPlaylistC1Ev=0x08774414 _ZN9CPlaylistD1Ev=0x08776d68 _ZN18CPMediaBrowseStateC1Ev=0x08774138 _ZN18CPMediaBrowseStateD1Ev=0x08776de8 _ZN16CPMediaSourceKeyC1Ev=0x091825b2 _ZN16CPMediaSourceKeyD1Ev=0x091825ec */
#include "CPMediaPlayerPresCtrlDefaultImpl.h"
#include "CDMSFacade.h"

enum { DEVICE_TYPE_BLUETOOTH = 9 };

extern "C" void *memset(void *p, int c, unsigned n);

extern "C" {
void FUN_08793a10();
void FUN_087ccf80();
void FUN_08793700();
void FUN_0879370e();
void FUN_0876d478();
void FUN_083e2392();
void FUN_083e23a0();
void FUN_083e23ae();
void FUN_083e23bc();
void FUN_083e23ca();
void FUN_083e23d8();
void FUN_083e23e6();
void FUN_083e23f4();
void FUN_087ce488();
void FUN_087937b0();
void FUN_087937c8();
void FUN_087cd010();
void FUN_087cd058();
void FUN_087cd068();
void FUN_087cd07a();
void FUN_087cd0ae();
void FUN_087cd414();
void FUN_087cd0da();
void FUN_087cd0ec();
void FUN_08793a40();
}

void detailTrCtor(char *tr, char *owner, void *context) __asm__("FUN_087939a8");
void detailTrStart(char *tr, CDMSFacade *facade) __asm__("FUN_087ce488");
void detailTrResult(char *tr, void *status, void *view) __asm__("FUN_087cd438");
void detailTrSetEntry(char *tr, const long long &id) __asm__("FUN_08793a40");
void detailTrStop(char *cookie) __asm__("FUN_087cce88");

enum {
    TR_COOKIE = 16,
    TR_INFO = 32,
    TR_OWNER = 0x80,
    TR_CTRL = TR_OWNER + 0x74,
    TR_SIZE = 0x100
};

static void streamDetailResult(char *tr, void *status, void *view);

static void (*const streamDetailVtable[])() = {
    0,
    0,
    FUN_08793a10,
    FUN_087ccf80,
    FUN_08793700,
    FUN_0879370e,
    FUN_0876d478,
    (void (*)())streamDetailResult,
    FUN_083e2392,
    FUN_083e23a0,
    FUN_083e23ae,
    FUN_083e23bc,
    FUN_083e23ca,
    FUN_083e23d8,
    FUN_083e23e6,
    FUN_083e23f4,
    FUN_087ce488,
    FUN_087937b0,
    FUN_087937c8,
    FUN_087cd010,
    FUN_087cd058,
    FUN_087cd068,
    FUN_087cd07a,
    FUN_087cd0ae,
    FUN_087cd414,
    FUN_087cd0da,
    FUN_087cd0ec,
    FUN_08793a40,
};

static void streamDetailResult(char *tr, void *status, void *view)
{
    detailTrResult(tr, status, view);
    if (*(long long *)(tr + TR_INFO) != -1)
        (*(CPMediaPlayerDefaultCtrl **)(tr + TR_CTRL))->streamTrackInfo(*(CPMediaTrackInfo *)(tr + TR_INFO));
}

extern char presCtrlVtable[] __asm__("d_095fb50c");
extern const char sqlStreamSession[] __asm__("s_095f44e0");
extern const char emptyName[] __asm__("s_095fb5d0");

void CPMediaPlayerPresCtrlDefaultImpl::streamMediumReady()
{
    if (m_lastMedium.m_deviceType != DEVICE_TYPE_BLUETOOTH)
        return;
    CHBString query;
    query.format(sqlStreamSession, (long long)m_lastMedium.m_id);
    long long track = 0;
    m_tracksessions->setDeviceIsReadyForPlayback(track, 0, query, CHBString(emptyName));
}

void CPMediaPlayerDefaultCtrl::setMedium(const CMediumInfo &medium)
{
    m_responses->responseSlotType(medium.m_slotType);
    CPMediaBrowseState state;
    m_responses->responseBrowseState(state);
    CPMediaSourceKey key;
    key.m_8 = medium.m_id;
    int source = medium.m_4;
    key.m_0 = medium.m_0;
    key.m_4 = source;
    m_responses->responseSource(key);
    CPMediaPlayerPresCtrlDefaultImpl *owner = (CPMediaPlayerPresCtrlDefaultImpl *)((char *)this - 0x948);
    if (*(char **)owner == presCtrlVtable)
        owner->streamMediumReady();
}

void CPMediaPlayerDefaultCtrl::requestPlaylist(int, int, int, int)
{
    CPlaylist playlist;
    m_responses->responsePlaylist(playlist, 0);
}

int CPMediaPlayerPresCtrlDefaultImpl::isStream(const CPMediaSubCtrl *ctrl) const
{
    return *(char **)this == presCtrlVtable && m_activeCtrl == ctrl && m_lastMedium.m_deviceType == DEVICE_TYPE_BLUETOOTH;
}

CDMSFacade *dmsFacade(const CHBString &name) __asm__("FUN_08f5b488");

static CDMSFacade *streamFacade;

CDMSFacade *CPMediaPlayerPresCtrlDefaultImpl::streamDmsFacade() const
{
    if (streamFacade == 0)
        streamFacade = dmsFacade(CHBString("mme"));
    return streamFacade;
}

void CPMediaPlayerDefaultCtrl::setActive(const int &)
{
}

void CPMediaPlayerDefaultCtrl::streamTrackInfo(CPMediaTrackInfo &info)
{
    CPMediaPlayerPresCtrlDefaultImpl *owner = (CPMediaPlayerPresCtrlDefaultImpl *)((char *)this - 0x948);
    if (owner->isStream(this)) {
        info.m_64 = owner->streamDuration();
        m_responses->responseTrackInfo(info);
    }
}

int CPMediaPlayerPresCtrlDefaultImpl::streamDuration() const
{
    int duration = m_player->m_trackPosition.m_12;
    return duration > 0 ? duration : 0;
}

void CPMediaPlayerDefaultCtrl::requestTrackInfo(const long long &id)
{
    CPMediaPlayerPresCtrlDefaultImpl *owner = (CPMediaPlayerPresCtrlDefaultImpl *)((char *)this - 0x948);
    CDMSFacade *facade = 0;
    if (owner->isStream(this))
        facade = owner->streamDmsFacade();
    if (facade == 0) {
        CPMediaTrackInfo info(id);
        m_responses->responseTrackInfo(info);
        return;
    }
    char *tr = (char *)m_8;
    if (tr == 0) {
        tr = new char[TR_SIZE];
        memset(tr, 0, TR_SIZE);
        detailTrCtor(tr, tr + TR_OWNER, 0);
        *(const void **)tr = (const void *)(streamDetailVtable + 2);
        *(CPMediaPlayerDefaultCtrl **)(tr + TR_CTRL) = this;
        m_8 = (int)tr;
    }
    if (*(int *)(tr + TR_COOKIE) != 0 && *(long long *)(tr + TR_INFO) != -1) {
        CPMediaTrackInfo &info = *(CPMediaTrackInfo *)(tr + TR_INFO);
        info.m_64 = owner->streamDuration();
        m_responses->responseTrackInfo(info);
    }
    detailTrStop(tr + TR_COOKIE);
    detailTrSetEntry(tr, id);
    detailTrStart(tr, facade);
}
