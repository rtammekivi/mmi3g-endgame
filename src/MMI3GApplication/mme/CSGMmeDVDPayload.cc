/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CDvdPlayPositionC1Ev=0x084572a8 _ZN12CDvdLanguageC1Ev=0x083f2cd0 _ZN14CDvdStreamListC1Ev=0x08457418 _ZN16CDvdSubtitleListC1Ev=0x08457438 _ZN16CSGMmeDVDPayloadC1ERKS_=0x0845a14c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
struct CDvdPlayPosition {
    CDvdPlayPosition();
    CDvdPlayPosition &operator=(const CDvdPlayPosition &position) __asm__("FUN_084572c4");

    int m_0[6];
};

struct CDvdLanguage {
    CDvdLanguage();

    short m_code;
};

struct CDvdAudioStream {
    int m_format;
    int m_channels;
    int m_sampleRate;
    CDvdLanguage m_language;
    int m_extension;
    int m_index;
};

struct CDvdSubtitle {
    CDvdLanguage m_language;
    int m_extension;
    int m_index;
};

struct CDvdStreamList {
    CDvdStreamList();
    CDvdStreamList &operator=(const CDvdStreamList &list) __asm__("FUN_08457a74");

    char m_0[36];
};

struct CDvdSubtitleList {
    CDvdSubtitleList();
    CDvdSubtitleList &operator=(const CDvdSubtitleList &list) __asm__("FUN_08457b7c");

    char m_0[24];
};

struct CDvdDefaultLanguage {
    int m_kind;
    CDvdLanguage m_language;
};

class CSGMmeDVDPayload {
public:
    CSGMmeDVDPayload(const CSGMmeDVDPayload &payload);

private:
    int m_state;
    CDvdPlayPosition m_position;
    CDvdAudioStream m_audioStream;
    CDvdStreamList m_audioStreams;
    CDvdSubtitle m_subtitle;
    CDvdSubtitleList m_subtitles;
    CDvdLanguage m_menuLanguage;
    int m_angle;
    int m_angles;
    CDvdLanguage m_audioLanguage;
    CDvdDefaultLanguage m_defaultLanguage;
    int m_response0;
    int m_response1;
    int m_response2;
    int m_response3;
    int m_response4;
    long long m_response5;
    int m_response6;
    long long m_response7;
    int m_response8;
};

CSGMmeDVDPayload::CSGMmeDVDPayload(const CSGMmeDVDPayload &payload)
{
    m_state = payload.m_state;
    m_position = payload.m_position;
    m_audioStream = payload.m_audioStream;
    m_audioStreams = payload.m_audioStreams;
    m_subtitle = payload.m_subtitle;
    m_subtitles = payload.m_subtitles;
    m_menuLanguage = payload.m_menuLanguage;
    m_angle = payload.m_angle;
    m_angles = payload.m_angles;
    m_audioLanguage = payload.m_audioLanguage;
    m_defaultLanguage = payload.m_defaultLanguage;
    m_response0 = payload.m_response0;
    m_response1 = payload.m_response1;
    m_response2 = payload.m_response2;
    m_response3 = payload.m_response3;
    m_response4 = payload.m_response4;
    m_response5 = payload.m_response5;
    m_response6 = payload.m_response6;
    m_response7 = payload.m_response7;
    m_response8 = payload.m_response8;
}
