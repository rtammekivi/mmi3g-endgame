/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBAddressD1Ev=0x0806b194 _ZN14CPlayerRequestC1ERK10CHBAddressi=0x084645f0 _Znwj=0x0807e738 memcpy=0x08049910 */
#include "CPMMETracksessionManager.h"

CPlayerRequest *CPMMEPlayer::newRequest(int code)
{
    CHBAddress sender = address();
    return new CPlayerRequest(sender, code);
}

void CPMMEPlayer::changeTrack(long long *track, int *position, int seamless)
{
    CPlayerRequest *request = newRequest(5);
    CPlayerParams &params = request->m_params;
    params.setTrack(*track);
    params.setPosition(*position);
    params.set28(seamless);
    post(request);
}

void CPMMEPlayer::resume(const long long &medium, CHBString *name, int *track, int position)
{
    CPlayerRequest *request = newRequest(33);
    CPlayerParams &params = request->m_params;
    params.setMedium(medium);
    params.setName(*name);
    params.setPosition(*track);
    params.set28(position);
    post(request);
}

int CPMMEPlayer::startTracksession(CPMMETracksessionManager *owner, const CHBString &query, int seamless)
{
    attach(0x80000002, ++m_tracksession, owner);
    CPlayerRequest *request = newRequest(12);
    CPlayerParams &params = request->m_params;
    params.setQuery(query);
    params.setSeamless(seamless);
    request->m_tracksession = m_tracksession;
    post(request);
    return m_tracksession;
}

void CPMMEPlayer::restoreTracksession(const unsigned long long &id)
{
    CPlayerRequest *request = newRequest(17);
    CPlayerParams &params = request->m_params;
    params.setTracksessionId(id);
    post(request);
}

void CPMMEPlayer::fastPlay(const int &direction, int interval)
{
    CPlayerRequest *request = newRequest(3);
    CPlayerParams &params = request->m_params;
    params.setDirection(direction);
    params.setInterval(interval);
    post(request);
}

void CPMMEPlayer::slowPlay(const int &direction, int interval)
{
    CPlayerRequest *request = newRequest(26);
    CPlayerParams &params = request->m_params;
    params.setDirection(direction);
    params.setInterval(interval);
    post(request);
}

void CPMMEPlayer::skip(const int &direction, int count)
{
    CPlayerRequest *request = newRequest(2);
    CPlayerParams &params = request->m_params;
    params.setDirection(direction);
    params.setCount(count);
    post(request);
}

void CPMMEPlayer::setRandom(const int &mode)
{
    CPlayerRequest *request = newRequest(6);
    CPlayerParams &params = request->m_params;
    params.setRandom(mode);
    post(request);
}

void CPMMEPlayer::setRepeat(const int &mode)
{
    CPlayerRequest *request = newRequest(7);
    CPlayerParams &params = request->m_params;
    params.setRepeat(mode);
    post(request);
}

void CPMMEPlayer::setVideoFormat(const int &mode, const CVideoLayout &layout)
{
    CPlayerRequest *request = newRequest(27);
    CPlayerParams &params = request->m_params;
    params.setVideoMode(mode);
    params.setLayout(layout);
    post(request);
}

void CPMMEPlayer::setTrackPosition(int track, const int &position, int seamless)
{
    CPlayerRequest *request = newRequest(28);
    CPlayerParams &params = request->m_params;
    params.setTrackNumber(track);
    params.setPosition(position);
    params.set28(seamless);
    post(request);
}

void CPMMEPlayer::setWindow(long long id, const CVideoWindow &window)
{
    CPlayerRequest *request = newRequest(21);
    CPlayerParams &params = request->m_params;
    params.setWindowId(id);
    params.setWindow(window);
    post(request);
}

void CPMMEPlayer::selectFile(const unsigned long long &id)
{
    CPlayerRequest *request = newRequest(24);
    CPlayerParams &params = request->m_params;
    params.setFile(id);
    post(request);
}

int CPMMEPlayer::range(const void *owner, int start, int length)
{
    attach(0x80000006, ++m_tracksession, owner);
    CPlayerRequest *request = newRequest(35);
    CPlayerParams &params = request->m_params;
    params.setTrackNumber(start);
    params.setLength(length);
    request->m_tracksession = m_tracksession;
    post(request);
    return m_tracksession;
}

int CPMMEPlayer::listPath(const void *owner, const long long &medium, const CHBString &path, const unsigned &meta)
{
    attach(0x80000005, ++m_tracksession, owner);
    CPlayerRequest *request = newRequest(32);
    CPlayerParams &params = request->m_params;
    params.setMedium(medium);
    params.setName(path);
    params.setMeta(meta);
    request->m_tracksession = m_tracksession;
    post(request);
    return m_tracksession;
}

int CPMMEPlayer::listTrack(const void *owner, int start, const unsigned &meta)
{
    attach(0x80000005, ++m_tracksession, owner);
    CPlayerRequest *request = newRequest(30);
    CPlayerParams &params = request->m_params;
    params.setTrackNumber(start);
    params.setMeta(meta);
    request->m_tracksession = m_tracksession;
    post(request);
    return m_tracksession;
}

int CPMMEPlayer::list(const void *owner, int start, int length, const unsigned &meta)
{
    attach(0x80000005, ++m_tracksession, owner);
    CPlayerRequest *request = newRequest(31);
    CPlayerParams &params = request->m_params;
    params.setTrackNumber(start);
    params.setLength(length);
    params.setMeta(meta);
    request->m_tracksession = m_tracksession;
    post(request);
    return m_tracksession;
}
