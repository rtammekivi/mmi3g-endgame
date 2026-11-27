/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c d_09a31390=0x09a31390 _ZNK7CHBListI15CDvdAudioStreamEixEi=0x083f39c0 _ZNK7CHBListI12CDvdSubtitleEixEi=0x083f3858 _ZN11CDvdStubMsgnwEj=0x0807e738 _ZN11CDvdStubMsgC1ERKiij=0x08459ecc */
#include "CHBTrace.h"
#include "CGMmeDvdImpl.h"

extern const CHBTraceInfo traceDvdStub __asm__("d_09cdadc4");
extern const CHBTraceInfo traceDvdEvent __asm__("d_09cdadac");
extern const char msgDvdAvailable[] __asm__("s_09502620");
extern const char msgForbiddenUOpMask[] __asm__("s_095027b4");
extern const char msgVideoDomain[] __asm__("s_095027d4");
extern const char msgDvdEvent[] __asm__("s_095028ec");

extern const CHBTraceInfo traceDvdPosition __asm__("d_09cdadd0");
extern const char msgDvdPlayPosition[] __asm__("s_0950263c");
extern const char msgAudioStream[] __asm__("s_09502690");
extern const char msgSubtitle[] __asm__("s_095026dc");
extern const char msgAngle[] __asm__("s_09502724");
extern const char msgAvailableAngles[] __asm__("s_0950273c");
extern const char msgMediumRegionCode[] __asm__("s_095027f0");
extern const char msgDvdPlayPositionInvalid[] __asm__("s_09502814");
extern const char msgAudioStreamInvalid[] __asm__("s_09502838");
extern const char msgSubtitleInvalid[] __asm__("s_09502858");
extern const char msgAngleInvalid[] __asm__("s_09502878");
extern const char msgMediumRegionCodeInvalid[] __asm__("s_09502894");
extern const char msgSubtitleList[] __asm__("s_0950294c");
extern const char msgSubtitleItem[] __asm__("s_09502968");
extern const char msgAudioStreamList[] __asm__("s_09502984");
extern const char msgAudioStreamItem[] __asm__("s_095029a0");

const char *boolName(int value) __asm__("FUN_08f75d98");
const char *dvdEventName(int event) __asm__("FUN_08f740bc");

void CGMmeDvdStub::dvdAvailable(int available)
{
    CHBTrace trace(&traceDvdStub);
    trace.info(msgDvdAvailable, m_name.c_str(), boolName(available));
    onDvdAvailable(available);
}

void CGMmeDvdStub::forbiddenUOpMask(int mask)
{
    CHBTrace trace(&traceDvdStub);
    trace.info(msgForbiddenUOpMask, m_name.c_str(), mask);
    onForbiddenUOpMask(mask);
}

void CGMmeDvdStub::videoDomain(const int &domain)
{
    CHBTrace trace(&traceDvdStub);
    trace.info(msgVideoDomain, m_name.c_str(), domain);
    onVideoDomain(domain);
}

void CGMmeDvdStub::dvdEvent(const int &event, const unsigned long long &data)
{
    CHBTrace trace(&traceDvdEvent);
    trace.info(msgDvdEvent, m_name.c_str(), dvdEventName(event), data);
    onDvdEvent(event, data);
}

void CGMmeDvdStub::dvdPlayPosition(const CDvdPlayPosition &position)
{
    CHBTrace trace(&traceDvdPosition);
    trace.info(msgDvdPlayPosition, m_name.c_str(), position.m_title, position.m_titles, position.m_chapter,
               position.m_chapters, position.m_titleTime, position.m_chapterTime);
    onDvdPlayPosition(position);
}

void CGMmeDvdStub::audioStream(const CDvdAudioStream &stream)
{
    CHBTrace trace(&traceDvdStub);
    trace.info(msgAudioStream, m_name.c_str(), stream.m_index, stream.m_lang.m_chars[0], stream.m_lang.m_chars[1],
               stream.m_ext, stream.m_coding, stream.m_channelFormat);
    onAudioStream(stream);
}

void CGMmeDvdStub::subtitle(const CDvdSubtitle &subtitle)
{
    CHBTrace trace(&traceDvdStub);
    trace.info(msgSubtitle, m_name.c_str(), subtitle.m_index, subtitle.m_lang.m_chars[0], subtitle.m_lang.m_chars[1],
               subtitle.m_ext);
    onSubtitle(subtitle);
}

void CGMmeDvdStub::angle(int angle)
{
    CHBTrace trace(&traceDvdStub);
    trace.info(msgAngle, m_name.c_str(), angle);
    onAngle(angle);
}

void CGMmeDvdStub::availableAngles(int count)
{
    CHBTrace trace(&traceDvdStub);
    trace.info(msgAvailableAngles, m_name.c_str(), count);
    onAvailableAngles(count);
}

void CGMmeDvdStub::mediumRegionCode(int code)
{
    CHBTrace trace(&traceDvdStub);
    trace.info(msgMediumRegionCode, m_name.c_str(), code);
    onMediumRegionCode(code);
}

void CGMmeDvdStub::dvdPlayPositionInvalid()
{
    CHBTrace trace(&traceDvdPosition);
    trace.info(msgDvdPlayPositionInvalid, m_name.c_str());
    setInvalid(0xc000000d);
}

void CGMmeDvdStub::audioStreamInvalid()
{
    CHBTrace trace(&traceDvdStub);
    trace.info(msgAudioStreamInvalid, m_name.c_str());
    setInvalid(0xc0000002);
}

void CGMmeDvdStub::subtitleInvalid()
{
    CHBTrace trace(&traceDvdStub);
    trace.info(msgSubtitleInvalid, m_name.c_str());
    setInvalid(0xc0000000);
}

void CGMmeDvdStub::angleInvalid()
{
    CHBTrace trace(&traceDvdStub);
    trace.info(msgAngleInvalid, m_name.c_str());
    setInvalid(0xc0000001);
}

void CGMmeDvdStub::mediumRegionCodeInvalid()
{
    CHBTrace trace(&traceDvdStub);
    trace.info(msgMediumRegionCodeInvalid, m_name.c_str());
    setInvalid(0xc000000c);
}

void CGMmeDvdStub::subtitleList(const CHBList<CDvdSubtitle> &list)
{
    CHBTrace trace(&traceDvdStub);
    trace.info(msgSubtitleList, m_name.c_str());
    if (trace.isEnabled(8)) {
        for (int i = 0; i < list.count(); i++) {
            const CDvdSubtitle &subtitle = list[i];
            trace.info(msgSubtitleItem, subtitle.m_index, subtitle.m_lang.m_chars[0], subtitle.m_lang.m_chars[1],
                       subtitle.m_ext);
        }
    }
    onSubtitleList(list);
}

void CGMmeDvdStub::audioStreamList(const CHBList<CDvdAudioStream> &list)
{
    CHBTrace trace(&traceDvdStub);
    trace.info(msgAudioStreamList, m_name.c_str());
    if (trace.isEnabled(8)) {
        for (int i = 0; i < list.count(); i++) {
            const CDvdAudioStream &stream = list[i];
            trace.info(msgAudioStreamItem, stream.m_index, stream.m_lang.m_chars[0], stream.m_lang.m_chars[1],
                       stream.m_ext, stream.m_coding, stream.m_channelFormat);
        }
    }
    onAudioStreamList(list);
}

void CGMmeDvdStub::setInvalid(unsigned id)
{
    int kind = 0;
    unsigned request = id;
    switch (id) {
    case 0xc0000003:
        m_10c = 1;
        kind = 0x203;
        break;
    case 0xc000000d:
        m_110 = 1;
        kind = 0x203;
        break;
    case 0xc0000002:
        m_114 = 1;
        kind = 0x203;
        break;
    case 0xc0000004:
        m_118 = 1;
        kind = 0x203;
        break;
    case 0xc0000000:
        m_11c = 1;
        kind = 0x203;
        break;
    case 0xc0000005:
        m_120 = 1;
        kind = 0x203;
        break;
    case 0xc0000009:
        m_124 = 1;
        kind = 0x203;
        break;
    case 0xc0000001:
        m_128 = 1;
        kind = 0x203;
        break;
    case 0xc0000006:
        m_12c = 1;
        kind = 0x203;
        break;
    case 0xc000000b:
        m_130 = 1;
        kind = 0x203;
        break;
    case 0xc0000008:
        m_134 = 1;
        kind = 0x203;
        break;
    case 0xc0000007:
        m_138 = 1;
        kind = 0x203;
        break;
    case 0xc000000a:
        m_13c = 1;
        kind = 0x203;
        break;
    case 0xc000000c:
        m_140 = 1;
        kind = 0x203;
        break;
    case 0x80000000:
        kind = 0x201;
        break;
    case 0x80000001:
        kind = 0x201;
        break;
    case 0x80000002:
        kind = 0x201;
        break;
    case 3:
        request = 0x80000002;
        kind = 0x204;
        break;
    }
    int client = findClient(request);
    if (client >= 0) {
        send(client, new CDvdStubMsg(m_clients.at(client).m_address, kind, id));
    }
}
