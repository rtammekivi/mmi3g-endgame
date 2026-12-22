#ifndef CGMMEDVDIMPL_H
#define CGMMEDVDIMPL_H

#include "CHBString.h"
#include "CHBList.h"
#include "CGMmeZoneNotifyEvent.h"

class CDvdPlayPosition {
public:
    CDvdPlayPosition();
    ~CDvdPlayPosition();

    int m_title;
    int m_chapter;
    int m_titleTime;
    int m_chapterTime;
    int m_titles;
    int m_chapters;
};

class CDvdLanguage {
public:
    CDvdLanguage() __asm__("FUN_083f2cd0");
    CDvdLanguage(char a, char b) { set(a, b); }
    CDvdLanguage(const CDvdLanguage &o) { m_code = o.m_code; }
    void set(char a, char b) __asm__("FUN_083f2ce2");

    union {
        unsigned short m_code;
        char m_chars[2];
    };
};

struct CDvdAudioStream {
    int m_coding;
    int m_channelFormat;
    int m_8;
    CDvdLanguage m_lang;
    int m_ext;
    int m_index;
};

struct CDvdSubtitle {
    CDvdLanguage m_lang;
    int m_ext;
    int m_index;
};

template <> CHBList<CDvdAudioStream>::CHBList(int capacity);
template <> CHBList<CDvdAudioStream>::~CHBList();
template <> CDvdAudioStream &CHBList<CDvdAudioStream>::operator[](int i);
template <> const CDvdAudioStream &CHBList<CDvdAudioStream>::operator[](int i) const;
template <> void CHBList<CDvdAudioStream>::append(const CDvdAudioStream &value);
template <> CHBList<CDvdSubtitle>::CHBList(int capacity);
template <> CHBList<CDvdSubtitle>::~CHBList();
template <> CDvdSubtitle &CHBList<CDvdSubtitle>::operator[](int i);
template <> const CDvdSubtitle &CHBList<CDvdSubtitle>::operator[](int i) const;
template <> void CHBList<CDvdSubtitle>::append(const CDvdSubtitle &value);

struct CDvdStubClient {
    int m_0[2];
    int m_address;
};

struct CDvdStubClientList {
    CDvdStubClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CDvdStubMsg {
    CDvdStubMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_data[0xf8];
};

struct CGMmeDvdStub {
    virtual ~CGMmeDvdStub();
    virtual void v2();
    virtual void v3();
    virtual void onDvdAvailable(int available);
    virtual void onDvdPlayPosition(const CDvdPlayPosition &position);
    virtual void onAudioStream(const CDvdAudioStream &stream);
    virtual void onAudioStreamList(const CHBList<CDvdAudioStream> &list);
    virtual void onSubtitle(const CDvdSubtitle &subtitle);
    virtual void onSubtitleList(const CHBList<CDvdSubtitle> &list);
    virtual void v10();
    virtual void onAngle(int angle);
    virtual void onAvailableAngles(int count);
    virtual void v13();
    virtual void v14();
    virtual void onForbiddenUOpMask(int mask);
    virtual void onVideoDomain(const int &domain);
    virtual void onMediumRegionCode(int code);
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void onDvdEvent(const int &event, const unsigned long long &data);

    void setInvalid(unsigned id) __asm__("FUN_08457bbc");
    void setAllInvalid() __asm__("FUN_08457dc4");
    void updateDefaultLanguage(const CDvdLanguage &lang) __asm__("FUN_083f49fc");
    void dvdAvailable(int available) __asm__("FUN_083f4778");
    void forbiddenUOpMask(int mask) __asm__("FUN_083f4ad4");
    void videoDomain(const int &domain) __asm__("FUN_083f4b30");
    void dvdEvent(const int &event, const unsigned long long &data) __asm__("FUN_083f4e58");
    void notifyError(const int &type, const int &reason, const unsigned long long &data) __asm__("FUN_083f4dbc");
    void updateParentalMode(const int &level) __asm__("FUN_083f4a64");
    void discRegion(int region) __asm__("FUN_083f4edc");

    void dvdPlayPosition(const CDvdPlayPosition &position) __asm__("FUN_083f47e4");
    void availableAngles(int count) __asm__("FUN_083f49a0");
    void angle(int angle) __asm__("FUN_083f4944");
    void mediumRegionCode(int code) __asm__("FUN_083f4b90");
    void dvdPlayPositionInvalid() __asm__("FUN_083f4bf0");
    void angleInvalid() __asm__("FUN_083f4d04");
    void mediumRegionCodeInvalid() __asm__("FUN_083f4d60");

    void audioStream(const CDvdAudioStream &stream) __asm__("FUN_083f4858");
    void subtitle(const CDvdSubtitle &subtitle) __asm__("FUN_083f48d4");
    void audioStreamList(const CHBList<CDvdAudioStream> &list) __asm__("FUN_083f51f4");
    void subtitleList(const CHBList<CDvdSubtitle> &list) __asm__("FUN_083f5148");
    void audioStreamInvalid() __asm__("FUN_083f4c4c");
    void subtitleInvalid() __asm__("FUN_083f4ca8");
    const CHBList<CDvdAudioStream> &audioStreams() const { return m_audioStreams; }
    const CHBList<CDvdSubtitle> &subtitles() const { return m_subtitles; }
    int audioStreamState() const { return m_114; }
    int subtitleState() const { return m_11c; }

    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CDvdStubMsg *msg) __asm__("FUN_0806f2a0");

    char m_pad4[16 - 4];
    CDvdStubClientList m_clients;
    char m_pad20[108 - 16 - sizeof(CDvdStubClientList)];
    int m_108;
    char m_pad112[160 - 112];
    CHBList<CDvdAudioStream> m_audioStreams;
    char m_pad196[208 - 196];
    CHBList<CDvdSubtitle> m_subtitles;
    char m_pad232[0x10c - 232];
    int m_10c;
    int m_110;
    int m_114;
    int m_118;
    int m_11c;
    int m_120;
    int m_124;
    int m_128;
    int m_12c;
    int m_130;
    int m_134;
    int m_138;
    int m_13c;
    int m_140;
    char m_pad144[0x148 - 0x144];
    CHBString m_name;
};

struct CMmeDvdApiState {
    int m_pad0[4];
    int m_connected;
};

int mmeDvdSetChapterInTitle(int handle, unsigned long long title, unsigned long long chapter) __asm__("FUN_08f98030");
int mmeDvdGetDiscRegion(int handle, unsigned long long msid, unsigned *region) __asm__("FUN_08f98544");
int mmeDvdSetAudioLanguage(int handle, const char *lang) __asm__("FUN_08f98e78");
int mmeDvdGetAudioLanguage(int handle, char *lang) __asm__("FUN_08f98d80");
int mmeDvdSetSubtitleLanguage(int handle, const char *lang, unsigned char show) __asm__("FUN_08f98270");
int mmeDvdSetAngle(int handle, unsigned long long title, int index) __asm__("FUN_08f98b4c");
int mmeDvdSetSubtitle(int handle, unsigned long long title, int index) __asm__("FUN_08f98724");
int mmeDvdSetAudio(int handle, unsigned long long title, int index) __asm__("FUN_08f98938");
int mmeDvdButton(int handle, int button) __asm__("FUN_08f9ae90");

struct CGMmeDvdImpl {
    char m_pad0[8];
    int mHandle;
    CGMmeDvdStub m_stub;
    CDvdLanguage m_audioLang;
    int m_15c;
    CDvdLanguage m_subtitleLang;
    unsigned long long m_title;
    void setAvailable(int available) __asm__("FUN_083f2dc8");
    void setTitle(const unsigned long long &title) { m_title = title; }
    int isConnected() const { return ((const CMmeDvdApiState *)mHandle)->m_connected; }
    void checkError(int err) __asm__("FUN_083ff8e8");
    void setChapterInTitle(const int &title, const int &chapter) __asm__("FUN_083f3340");
    void getRegionCode(const unsigned long long &msid) __asm__("FUN_083f33d8");
    void setDefaultLanguage(const CDvdLanguage &lang) __asm__("FUN_083f2f54");
    void setAngle(const int &angle) __asm__("FUN_083f302c");
    void setParentalLevel(const int &level, const CDvdLanguage &country) __asm__("FUN_083f3118");
    void pressButton(const int &button) __asm__("FUN_083f31e0");
    void setSubtitle(const int &index) __asm__("FUN_083f3890");
    void setAudioStream(const int &index) __asm__("FUN_083f39f8");
    void fn_35d0() __asm__("FUN_083f35d0");
    void onEvent2(const CEventPayload &p) __asm__("FUN_083f3654");
    void onEvent22(const CEventPayload &p) __asm__("FUN_083f2eb4");
    void onEvent1002(const CEventPayload &p) __asm__("FUN_083f3494");
    void onEvent1007(const CEventPayload &p) __asm__("FUN_083f3d14");
    void onEvent1008(const CEventPayload &p) __asm__("FUN_083f40c4");
    void onEvent1009(const CEventPayload &p) __asm__("FUN_083f3530");
    void onEvent1010(const CEventPayload &p) __asm__("FUN_083f35a4");
    void notifyEvent(const CGMmeZoneNotifyEvent *ev) __asm__("FUN_083f41d8");
};

#endif
