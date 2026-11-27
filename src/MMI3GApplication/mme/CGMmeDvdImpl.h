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
    void set(char a, char b) __asm__("FUN_083f2ce2");
    CDvdLanguage &operator=(const CDvdLanguage &other)
    {
        m_code = other.m_code;
        return *this;
    }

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
    void dvdAvailable(int available) __asm__("FUN_083f4778");
    void forbiddenUOpMask(int mask) __asm__("FUN_083f4ad4");
    void videoDomain(const int &domain) __asm__("FUN_083f4b30");
    void dvdEvent(const int &event, const unsigned long long &data) __asm__("FUN_083f4e58");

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
    int audioStreamState() const { return m_114; }
    int subtitleState() const { return m_11c; }

    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CDvdStubMsg *msg) __asm__("FUN_0806f2a0");

    char m_pad4[16 - 4];
    CDvdStubClientList m_clients;
    char m_pad20[108 - 16 - sizeof(CDvdStubClientList)];
    int m_108;
    char m_pad112[0x10c - 112];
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

struct CGMmeDvdImpl {
    char m_pad0[12];
    CGMmeDvdStub m_stub;
    char m_pad158[0x164 - 0x158];
    unsigned long long m_title;
    void setTitle(const unsigned long long &title) { m_title = title; }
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
