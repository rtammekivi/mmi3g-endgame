/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CSGMmeDVDStubC1Ev=0x08457790 _ZTV13CSGMmeDVDStub=0x0951c55c _ZN11CHBStubBaseC2EPKci=0x0806f134 _ZN12CDvdLanguageC1Ev=0x083f2cd0 _ZN12CDvdPositionC1Ev=0x084572a8 _ZN15CDvdAudioStreamC1Ev=0x08457418 _ZN18CDvdSubtitleStreamC1Ev=0x08457438 */
#pragma interface

class CHBStubBase {
public:
    CHBStubBase(const char *interface, int major);
    virtual ~CHBStubBase();

private:
    char m_4[108];
};

class CDvdLanguage {
public:
    CDvdLanguage();

private:
    unsigned short m_code;
};

class CDvdPosition {
public:
    CDvdPosition();

private:
    int m_0[6];
};

class CDvdAudioStream {
public:
    CDvdAudioStream();

private:
    int m_0[4];
};

class CDvdSubtitleStream {
public:
    CDvdSubtitleStream();

private:
    int m_0[4];
};

struct CDvdSubtitleSetting {
    int m_mode;
    CDvdLanguage m_language;
    int m_8[3];
};

class CSGMmeDVDStub : public CHBStubBase {
public:
    CSGMmeDVDStub();
    virtual ~CSGMmeDVDStub();

private:
    CDvdPosition m_position;
    char m_136[12];
    CDvdLanguage m_menuLanguage;
    char m_150[10];
    CDvdAudioStream m_audioStream;
    char m_176[20];
    CDvdLanguage m_audioLanguage;
    char m_198[10];
    CDvdSubtitleStream m_subtitleStream;
    char m_224[8];
    CDvdLanguage m_subtitleLanguage;
    char m_234[10];
    CDvdLanguage m_defaultAudioLanguage;
    CDvdSubtitleSetting m_defaultSubtitle;
    int m_attributeState[14];
};

extern const char interfaceMmeDVD[] __asm__("s_0951c624");

CSGMmeDVDStub::CSGMmeDVDStub()
    : CHBStubBase(interfaceMmeDVD, 25)
{
    m_attributeState[0] = 0;
    m_attributeState[1] = 0;
    m_attributeState[2] = 0;
    m_attributeState[3] = 0;
    m_attributeState[4] = 0;
    m_attributeState[5] = 0;
    m_attributeState[6] = 0;
    m_attributeState[7] = 0;
    m_attributeState[8] = 0;
    m_attributeState[9] = 0;
    m_attributeState[10] = 0;
    m_attributeState[11] = 0;
    m_attributeState[12] = 0;
    m_attributeState[13] = 0;
}
