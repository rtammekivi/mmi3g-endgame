/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CPlaylistC1Ev=0x08774414 _ZN9CPlaylistD1Ev=0x08776d68 _ZN18CPMediaBrowseStateC1Ev=0x08774138 _ZN18CPMediaBrowseStateD1Ev=0x08776de8 _ZN16CPMediaSourceKeyC1Ev=0x091825b2 _ZN16CPMediaSourceKeyD1Ev=0x091825ec */
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

enum { DEVICE_TYPE_BLUETOOTH = 9 };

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

void CPMediaPlayerDefaultCtrl::requestTrackInfo(const long long &id)
{
    CPMediaTrackInfo info(id);
    m_responses->responseTrackInfo(info);
}
