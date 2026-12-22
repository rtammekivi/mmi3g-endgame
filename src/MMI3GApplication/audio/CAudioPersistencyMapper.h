#ifndef CAUDIOPERSISTENCYMAPPER_H
#define CAUDIOPERSISTENCYMAPPER_H

#pragma interface

struct CProfileItemTime {
    ~CProfileItemTime();

    int m_0[2];
};

class CHBByteStream {
public:
    CHBByteStream();
    ~CHBByteStream();
    void clear() __asm__("FUN_0807a1cc");
    int size() const { return m_data[3]; }

    int m_type;
    int m_data[5];
};

struct SPersistencyError {
    short m_module;
    short m_code;
};

class CAudioPersistencyMapper;

struct SProfileItem {
    CProfileItemTime time() const __asm__("FUN_08368b20");
    int accepts(const unsigned char &setId, const SPersistencyError &error) __asm__("FUN_0836a740");
    int setId() const { return m_setId; }

    int m_settings[4];
    union {
        unsigned short m_setId;
        unsigned char m_storeId;
    };
    char m_18[6];
    CHBByteStream m_stream;
};

struct SProfileVolume : public SProfileItem {
    SProfileVolume(CAudioPersistencyMapper *mapper);
    ~SProfileVolume();
    SProfileVolume &operator=(const SProfileVolume &item) __asm__("FUN_0836bf5c");
};

struct SProfileBass : public SProfileItem {
    SProfileBass(CAudioPersistencyMapper *mapper);
    ~SProfileBass();
    SProfileBass &operator=(const SProfileBass &item) __asm__("FUN_0836bfac");
};

struct SProfileTreble : public SProfileItem {
    SProfileTreble(CAudioPersistencyMapper *mapper);
    ~SProfileTreble();
    SProfileTreble &operator=(const SProfileTreble &item) __asm__("FUN_0836bffc");
};

struct SProfileBalance : public SProfileItem {
    SProfileBalance(CAudioPersistencyMapper *mapper);
    ~SProfileBalance();
    SProfileBalance &operator=(const SProfileBalance &item) __asm__("FUN_0836c04c");
};

struct SProfileFader : public SProfileItem {
    SProfileFader(CAudioPersistencyMapper *mapper);
    ~SProfileFader();
    SProfileFader &operator=(const SProfileFader &item) __asm__("FUN_0836c09c");
};

struct SProfileInputGain : public SProfileItem {
    SProfileInputGain(CAudioPersistencyMapper *mapper);
    ~SProfileInputGain();
    SProfileInputGain &operator=(const SProfileInputGain &item) __asm__("FUN_0836c0ec");
};

struct SProfileVolEntNav : public SProfileItem {
    SProfileVolEntNav(CAudioPersistencyMapper *mapper);
    ~SProfileVolEntNav();
    SProfileVolEntNav &operator=(const SProfileVolEntNav &item) __asm__("FUN_0836c13c");
};

struct SProfileVolEntAps : public SProfileItem {
    SProfileVolEntAps(CAudioPersistencyMapper *mapper);
    ~SProfileVolEntAps();
    SProfileVolEntAps &operator=(const SProfileVolEntAps &item) __asm__("FUN_0836c18c");
};

struct SProfileSubwoofer : public SProfileItem {
    SProfileSubwoofer(CAudioPersistencyMapper *mapper);
    ~SProfileSubwoofer();
    SProfileSubwoofer &operator=(const SProfileSubwoofer &item) __asm__("FUN_0836c1dc");
};

struct SProfileSurrLevel : public SProfileItem {
    SProfileSurrLevel(CAudioPersistencyMapper *mapper);
    ~SProfileSurrLevel();
    SProfileSurrLevel &operator=(const SProfileSurrLevel &item) __asm__("FUN_0836c22c");
};

struct SProfileSoundSet : public SProfileItem {
    SProfileSoundSet(CAudioPersistencyMapper *mapper);
    ~SProfileSoundSet();
    SProfileSoundSet &operator=(const SProfileSoundSet &item) __asm__("FUN_0836c27c");
};

struct SProfileDynSndCtrl : public SProfileItem {
    SProfileDynSndCtrl(CAudioPersistencyMapper *mapper);
    ~SProfileDynSndCtrl();
    SProfileDynSndCtrl &operator=(const SProfileDynSndCtrl &item) __asm__("FUN_0836c2cc");
};

struct SProfileOnVolPlayMin : public SProfileItem {
    SProfileOnVolPlayMin(CAudioPersistencyMapper *mapper);
    ~SProfileOnVolPlayMin();
    SProfileOnVolPlayMin &operator=(const SProfileOnVolPlayMin &item) __asm__("FUN_0836c31c");
};

struct SProfileOnVolPlayMax : public SProfileItem {
    SProfileOnVolPlayMax(CAudioPersistencyMapper *mapper);
    ~SProfileOnVolPlayMax();
    SProfileOnVolPlayMax &operator=(const SProfileOnVolPlayMax &item) __asm__("FUN_0836c36c");
};

struct SProfileVolLevel : public SProfileItem {
    SProfileVolLevel(CAudioPersistencyMapper *mapper);
    ~SProfileVolLevel();
    SProfileVolLevel &operator=(const SProfileVolLevel &item) __asm__("FUN_0836c3bc");
};

struct SProfileSubActivity : public SProfileItem {
    SProfileSubActivity(CAudioPersistencyMapper *mapper);
    ~SProfileSubActivity();
    SProfileSubActivity &operator=(const SProfileSubActivity &item) __asm__("FUN_0836c40c");
};

struct SProfileSurroundMode : public SProfileItem {
    SProfileSurroundMode(CAudioPersistencyMapper *mapper);
    ~SProfileSurroundMode();
    SProfileSurroundMode &operator=(const SProfileSurroundMode &item) __asm__("FUN_0836c45c");
};

int pack(int *data, const SProfileVolume &item) __asm__("FUN_0836cefc");
int pack(int *data, const SProfileBass &item) __asm__("FUN_0836cf18");
int pack(int *data, const SProfileTreble &item) __asm__("FUN_0836cf34");
int pack(int *data, const SProfileBalance &item) __asm__("FUN_0836cf50");
int pack(int *data, const SProfileFader &item) __asm__("FUN_0836cf6c");
int pack(int *data, const SProfileInputGain &item) __asm__("FUN_0836cf88");
int pack(int *data, const SProfileVolEntNav &item) __asm__("FUN_0836cfa4");
int pack(int *data, const SProfileVolEntAps &item) __asm__("FUN_0836cfc0");
int pack(int *data, const SProfileSubwoofer &item) __asm__("FUN_0836cfdc");
int pack(int *data, const SProfileSurrLevel &item) __asm__("FUN_0836cff8");
int pack(int *data, const SProfileSoundSet &item) __asm__("FUN_0836d014");
int pack(int *data, const SProfileDynSndCtrl &item) __asm__("FUN_0836d030");
int pack(int *data, const SProfileOnVolPlayMin &item) __asm__("FUN_0836d04c");
int pack(int *data, const SProfileOnVolPlayMax &item) __asm__("FUN_0836d068");
int pack(int *data, const SProfileVolLevel &item) __asm__("FUN_0836d084");
int pack(int *data, const SProfileSubActivity &item) __asm__("FUN_0836d0a0");
int pack(int *data, const SProfileSurroundMode &item) __asm__("FUN_0836d0bc");

int operator>>(const CHBByteStream &stream, SProfileVolume &item) __asm__("FUN_0836bf04");
int operator>>(const CHBByteStream &stream, SProfileBass &item) __asm__("FUN_0836bf90");
int operator>>(const CHBByteStream &stream, SProfileTreble &item) __asm__("FUN_0836bfe0");
int operator>>(const CHBByteStream &stream, SProfileBalance &item) __asm__("FUN_0836c030");
int operator>>(const CHBByteStream &stream, SProfileFader &item) __asm__("FUN_0836c080");
int operator>>(const CHBByteStream &stream, SProfileInputGain &item) __asm__("FUN_0836c0d0");
int operator>>(const CHBByteStream &stream, SProfileVolEntNav &item) __asm__("FUN_0836c120");
int operator>>(const CHBByteStream &stream, SProfileVolEntAps &item) __asm__("FUN_0836c170");
int operator>>(const CHBByteStream &stream, SProfileSubwoofer &item) __asm__("FUN_0836c1c0");
int operator>>(const CHBByteStream &stream, SProfileSurrLevel &item) __asm__("FUN_0836c210");
int operator>>(const CHBByteStream &stream, SProfileSoundSet &item) __asm__("FUN_0836c260");
int operator>>(const CHBByteStream &stream, SProfileDynSndCtrl &item) __asm__("FUN_0836c2b0");
int operator>>(const CHBByteStream &stream, SProfileOnVolPlayMin &item) __asm__("FUN_0836c300");
int operator>>(const CHBByteStream &stream, SProfileOnVolPlayMax &item) __asm__("FUN_0836c350");
int operator>>(const CHBByteStream &stream, SProfileVolLevel &item) __asm__("FUN_0836c3a0");
int operator>>(const CHBByteStream &stream, SProfileSubActivity &item) __asm__("FUN_0836c3f0");
int operator>>(const CHBByteStream &stream, SProfileSurroundMode &item) __asm__("FUN_0836c440");

enum { ACCESS_PROFILE = 1, PRIORITY_NORMAL = 3 };

class CAudioPersistencyListener;

class CAudioPersistencyMapper {
public:
    void onRead(const unsigned char &setId, const SPersistencyError &error, const CHBByteStream &stream)
        __asm__("FUN_0836c490");

protected:
    CAudioPersistencyMapper();
    void storeDefaults() __asm__("FUN_0836d0d8");

protected:
    int send(int setId, const CProfileItemTime &time, const CHBByteStream &data, const int &access, const int &priority)
        __asm__("FUN_08523b5c");
    template <class Item> void store(CHBByteStream &stream, const Item &item)
    {
        pack(stream.m_data, item);
        send(item.m_storeId, item.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
        stream.clear();
    }

    int m_0[6];
    CAudioPersistencyListener *m_client;
    SProfileVolume m_volume;
    SProfileBass m_bass;
    SProfileTreble m_treble;
    SProfileBalance m_balance;
    SProfileFader m_fader;
    SProfileInputGain m_inputGain;
    SProfileVolEntNav m_volEntNav;
    SProfileVolEntAps m_volEntAps;
    SProfileSubwoofer m_subwoofer;
    SProfileSurrLevel m_surrLevel;
    SProfileSoundSet m_soundSet;
    SProfileDynSndCtrl m_dynSndCtrl;
    SProfileOnVolPlayMin m_onVolPlayMin;
    SProfileOnVolPlayMax m_onVolPlayMax;
    SProfileVolLevel m_volLevel;
    SProfileSubActivity m_subActivity;
    SProfileSurroundMode m_surroundMode;
};

#endif
