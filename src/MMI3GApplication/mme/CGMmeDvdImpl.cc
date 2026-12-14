/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CDvdPlayPositionC1Ev=0x084572a8 _ZN16CDvdPlayPositionD1Ev=0x084572f0 _ZN12CDvdLanguageC1Ev=0x083f2cd0 _ZN7CHBListI15CDvdAudioStreamEC1Ei=0x083f377c _ZN7CHBListI15CDvdAudioStreamED1Ev=0x083f36e8 _ZN7CHBListI15CDvdAudioStreamEixEi=0x083f3820 _ZN7CHBListI15CDvdAudioStreamE6appendERKS0_=0x083f3cf8 _ZN7CHBListI12CDvdSubtitleEC1Ei=0x083f3710 _ZN7CHBListI12CDvdSubtitleED1Ev=0x083f36c0 _ZN7CHBListI12CDvdSubtitleEixEi=0x083f37e8 _ZN7CHBListI12CDvdSubtitleE6appendERKS0_=0x083f40a8 _ZNK7CHBListI15CDvdAudioStreamEixEi=0x083f39c0 _ZNK7CHBListI12CDvdSubtitleEixEi=0x083f3858 _Znaj=0x0807e760 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGMmeDvdImpl.h"

template <> CHBList<CDvdSubtitle>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new CDvdSubtitle[m_capacity])), m_default()
{
}

template <> CDvdSubtitle &CHBList<CDvdSubtitle>::operator[](int i)
{
    if (hbListCheckIndex(this, i, 851))
        return m_data[i];
    return m_default;
}

template <> const CDvdSubtitle &CHBList<CDvdSubtitle>::operator[](int i) const
{
    if (hbListCheckIndex(this, i, 872))
        return m_data[i];
    return m_default;
}

template <> CHBList<CDvdAudioStream>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new CDvdAudioStream[m_capacity])), m_default()
{
}

template <> CDvdAudioStream &CHBList<CDvdAudioStream>::operator[](int i)
{
    if (hbListCheckIndex(this, i, 851))
        return m_data[i];
    return m_default;
}

template <> const CDvdAudioStream &CHBList<CDvdAudioStream>::operator[](int i) const
{
    if (hbListCheckIndex(this, i, 872))
        return m_data[i];
    return m_default;
}

extern const long long noTitle __asm__("d_095023fc");

struct CDvdTitleEvent {
    int m_title;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
};

struct CDvdAngleEvent {
    int m_angle;
    int m_count;
};

void CGMmeDvdImpl::onEvent22(const CEventPayload &p)
{
    const CEventWords &d = p.words();
    switch ((int)p.m_data) {
    case 12:
        m_stub.dvdEvent(2, 0);
        break;
    case 13:
        m_stub.dvdEvent(3, 0);
        break;
    case 18:
        m_stub.dvdEvent(1, *(const unsigned long long *)&d.m_high);
        break;
    case 19:
        m_stub.dvdEvent(1, 0);
        break;
    }
}

void CGMmeDvdImpl::onEvent1002(const CEventPayload &p)
{
    const CDvdTitleEvent &d = *(const CDvdTitleEvent *)&p.m_data;
    if (p.words().m_low != -1) {
        CDvdPlayPosition info;
        info.m_title = p.words().m_low;
        info.m_chapter = d.m_4;
        info.m_titleTime = d.m_8;
        info.m_chapterTime = d.m_12;
        info.m_titles = d.m_16;
        info.m_chapters = d.m_20;
        m_stub.dvdPlayPosition(info);
        setTitle((unsigned)p.words().m_low);
    } else {
        m_stub.dvdPlayPositionInvalid();
        setTitle(noTitle);
    }
}

void CGMmeDvdImpl::onEvent1009(const CEventPayload &p)
{
    const CDvdAngleEvent &d = *(const CDvdAngleEvent *)&p.m_data;
    m_stub.availableAngles(d.m_count);
    int angle = p.words().m_low;
    if (angle >= 0 && angle < d.m_count)
        m_stub.angle(angle + 1);
    else if (m_stub.subtitleState() == 2)
        m_stub.angleInvalid();
}

void CGMmeDvdImpl::onEvent1010(const CEventPayload &p)
{
    unsigned long long data = p.data();
    if ((int)data != -1)
        m_stub.mediumRegionCode((int)data);
    else
        m_stub.mediumRegionCodeInvalid();
}

void CGMmeDvdImpl::onEvent2(const CEventPayload &p)
{
    CGMmeDvdStub &stub = m_stub;
    const int &available = m_stub.m_108;
    if (((const int *)&p)[10] & 1) {
        stub.dvdAvailable(1);
    } else if (available != 0) {
        stub.dvdAvailable(0);
        stub.dvdPlayPositionInvalid();
        fn_35d0();
    }
}

struct CDvdAudioEvent {
    int m_current;
    int m_count;
    struct {
        char m_lang[2];
        unsigned char m_ext;
        unsigned char m_coding;
        unsigned char m_channels;
    } m_streams[1];
};

struct CDvdSubtitleEvent {
    int m_current;
    int m_count;
    struct {
        char m_lang[2];
        unsigned char m_ext;
    } m_subtitles[1];
};

void CGMmeDvdImpl::onEvent1007(const CEventPayload &p)
{
    const CDvdAudioEvent &d = *(const CDvdAudioEvent *)&p.m_data;
    CHBList<CDvdAudioStream> list(d.m_count);
    for (int i = 0; i < d.m_count; i++) {
        CDvdAudioStream stream;
        stream.m_lang = CDvdLanguage(d.m_streams[i].m_lang[0], d.m_streams[i].m_lang[1]);
        stream.m_ext = d.m_streams[i].m_ext;
        switch (d.m_streams[i].m_coding) {
        case 0:
            stream.m_coding = 0;
            break;
        case 1:
            stream.m_coding = 4;
            break;
        case 2:
            stream.m_coding = 2;
            break;
        case 3:
            stream.m_coding = 3;
            break;
        case 6:
            stream.m_coding = 6;
            break;
        case 7:
            stream.m_coding = 7;
            break;
        default:
            stream.m_coding = -1;
            break;
        }
        switch (d.m_streams[i].m_channels) {
        case 1:
            stream.m_channelFormat = 0;
            stream.m_8 = 0;
            break;
        case 2:
            stream.m_channelFormat = 2;
            stream.m_8 = 0;
            break;
        case 3:
            stream.m_channelFormat = 2;
            stream.m_8 = 1;
            break;
        case 4:
            stream.m_channelFormat = 6;
            stream.m_8 = 0;
            break;
        case 5:
            stream.m_channelFormat = 5;
            stream.m_8 = 0;
            break;
        case 6:
            stream.m_channelFormat = 7;
            stream.m_8 = 1;
            break;
        case 8:
            stream.m_channelFormat = 8;
            stream.m_8 = 1;
            break;
        default:
            stream.m_channelFormat = -1;
            stream.m_8 = 0;
            break;
        }
        stream.m_index = i + 1;
        list.append(stream);
    }
    m_stub.audioStreamList(list);
    int current = d.m_current;
    if (current >= 0 && current < list.count()) {
        m_stub.audioStream(list[current]);
    } else if (current == -1) {
        CDvdAudioStream stream;
        stream.m_lang.m_code = 0;
        stream.m_ext = 0;
        stream.m_coding = 0;
        stream.m_channelFormat = 0;
        stream.m_8 = 0;
        stream.m_index = 0;
        m_stub.audioStream(stream);
    } else if (m_stub.audioStreamState() == 2) {
        m_stub.audioStreamInvalid();
    }
}

void CGMmeDvdImpl::onEvent1008(const CEventPayload &p)
{
    const CDvdSubtitleEvent &d = *(const CDvdSubtitleEvent *)&p.m_data;
    CHBList<CDvdSubtitle> list(d.m_count);
    for (int i = 0; i < d.m_count; i++) {
        CDvdSubtitle subtitle;
        subtitle.m_lang = CDvdLanguage(d.m_subtitles[i].m_lang[0], d.m_subtitles[i].m_lang[1]);
        subtitle.m_ext = d.m_subtitles[i].m_ext;
        subtitle.m_index = i + 1;
        list.append(subtitle);
    }
    m_stub.subtitleList(list);
    int current = d.m_current;
    if (current >= 0 && current < list.count()) {
        m_stub.subtitle(list[current]);
    } else if (current == -1) {
        CDvdSubtitle subtitle;
        subtitle.m_lang.m_code = 0;
        subtitle.m_ext = 0;
        subtitle.m_index = 0;
        m_stub.subtitle(subtitle);
    } else if (m_stub.subtitleState() == 2) {
        m_stub.subtitleInvalid();
    }
}

void CGMmeDvdImpl::notifyEvent(const CGMmeZoneNotifyEvent *ev)
{
    const CEventPayload &p = ev->payload();
    switch (p.type()) {
    case 2:
        onEvent2(p);
        break;
    case 1002:
        onEvent1002(p);
        break;
    case 1006: {
        const CEventWords &d = ev->payload().words();
        m_stub.forbiddenUOpMask(d.m_low);
        m_stub.videoDomain(d.m_high);
        break;
    }
    case 1007:
        onEvent1007(p);
        break;
    case 1008:
        onEvent1008(p);
        break;
    case 1009:
        onEvent1009(p);
        break;
    case 1010:
        onEvent1010(p);
        break;
    case 1011:
        m_stub.dvdEvent(4, 0);
        break;
    case 1012:
        m_stub.dvdEvent(5, p.data());
        break;
    case 22:
        onEvent22(p);
        break;
    case 1003:
        if (((const CEventWords *)&p.m_data)->m_low & 1)
            m_stub.dvdAvailable(1);
        break;
    }
}

void CGMmeDvdImpl::setChapterInTitle(const int &title, const int &chapter)
{
    if (isConnected() != 0) {
        int err = mmeDvdSetChapterInTitle(mHandle, (unsigned)title, (unsigned)chapter);
        if (err != 0) {
            checkError(err);
            m_stub.notifyError(3, 0, 0ULL);
        }
    } else {
        m_stub.notifyError(3, 1, 0ULL);
    }
}

void CGMmeDvdImpl::getRegionCode(const unsigned long long &msid)
{
    if (isConnected() != 0) {
        unsigned region = 0;
        int err = mmeDvdGetDiscRegion(mHandle, msid, &region);
        if (err == 0) {
            m_stub.discRegion(region);
        } else {
            checkError(err);
            m_stub.notifyError(3, 0, 0ULL);
            m_stub.discRegion(-1);
        }
    } else {
        m_stub.notifyError(3, 1, 0ULL);
        m_stub.discRegion(-1);
    }
}

extern const unsigned long long invalidTitle __asm__("d_095023ec");

void CGMmeDvdImpl::setAvailable(int available)
{
    if (available != 0) {
        char lang[3];
        if (m_audioLang.m_code != 0) {
            lang[0] = m_audioLang.m_chars[0];
            lang[1] = m_audioLang.m_chars[1];
            lang[2] = 0;
            mmeDvdSetAudioLanguage(mHandle, lang);
        }
        if (mmeDvdGetAudioLanguage(mHandle, lang) == 0) {
            CDvdLanguage current(lang[0], lang[1]);
            m_audioLang.m_code = current.m_code;
            m_stub.updateDefaultLanguage(m_audioLang);
        }
        if (m_subtitleLang.m_code != 0) {
            char sub[3];
            sub[0] = m_subtitleLang.m_chars[0];
            sub[1] = m_subtitleLang.m_chars[1];
            sub[2] = 0;
            mmeDvdSetSubtitleLanguage(mHandle, sub, m_15c);
        }
        m_stub.dvdAvailable(0);
    } else {
        m_stub.setAllInvalid();
        setTitle(invalidTitle);
    }
}
