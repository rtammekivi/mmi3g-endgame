#ifndef CPMMEPRESCTRLPARTS_H
#define CPMMEPRESCTRLPARTS_H

#pragma interface

#include "CMediaQuery.h"

struct STimerEvent;

struct SMediaEntry {
    SMediaEntry();
    ~SMediaEntry();
    SMediaEntry &operator=(const SMediaEntry &entry) __asm__("FUN_0918c490");

    const unsigned long long &device() const { return deviceID; }
    const unsigned long long &medium() const { return mediaID; }

    unsigned long long deviceID;
    unsigned long long mediaID;
    int type;
    CHBString name;
    CHBString path;
    int m_28;
    unsigned flags;
    int m_36[2];
    int slotType;
    int controller;
    int m_52;
};

class CMediaEntryList {
public:
    const SMediaEntry &operator[](int i) const __asm__("FUN_0876eeec");
    const SMediaEntry &entry(int i) const __asm__("FUN_08778058");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[10];
};

class CSyncRequest;

class CSyncRequestList {
public:
    const CSyncRequest &operator[](int i) const __asm__("FUN_0876f000");
    int size() const { return m_count; }

private:
    int m_count;
};

class CPMMEMediaBaseModel {
public:
    void setEnabled(int enabled) __asm__("FUN_0918d734");
    void setActiveMedia(unsigned long long deviceID, int enabled, unsigned long long mediaID, int a, const int &b) __asm__("FUN_0918d768");
    const CMediaEntryList &media() const { return m_media; }
    int mediaState() const { return m_mediaState; }
    const int &dmsState() const { return m_dmsState; }
    const int &startupState() const { return m_startupState; }
    const CSyncRequestList &syncs() const { return m_syncs; }

private:
    char m_0[100];
    CMediaEntryList m_media;
    char m_144[212 - 144];
    int m_dmsState;
    CSyncRequestList m_syncs;
    char m_220[248 - 220];
    int m_mediaState;
    int m_252[2];
    int m_startupState;
};

class CPMMEMediaBaseCtrl {
public:
    virtual ~CPMMEMediaBaseCtrl();
    virtual void mediaBaseSlot0();
    virtual void mediaBaseSlot1();
    virtual void mediaBaseSlot2();
    virtual void mediaBaseSlot3();
    virtual void mediaBaseSlot4();
    virtual void mediaBaseSlot5();
    virtual void mediaBaseSlot6();
    virtual void mediaBaseSlot7();
    virtual void mediaBaseSlot8();
    virtual void mediaBaseSlot9();
    virtual void mediaBaseSlot10();
    virtual void mediaBaseSlot11();
    virtual void mediaBaseSlot12();
    virtual void mediaBaseSlot13();
    virtual void mediaBaseSlot14();
    virtual void mediaBaseSlot15();
    virtual void mediaBaseSlot16();
    virtual void mediaBaseSlot17();
    virtual void mediaBaseSlot18();
    virtual void mediaBaseSlot19();
    virtual void mediaBaseSlot20();
    virtual void mediaBaseSlot21();
    virtual void mediaBaseSlot22();
    virtual void mediaBaseSlot23();
    virtual void mediaBaseSlot24();
    virtual void mediaBaseSlot25();
    virtual void mediaBaseSlot26();
    virtual const SMediaEntry &findMedium(const unsigned long long &mediaID);
    virtual void mediaBaseSlot28();
    virtual void mediaBaseSlot29();
    virtual void mediaBaseSlot30();
    virtual void mediaBaseSlot31();
    virtual void mediaBaseSlot32();
    virtual void mediaBaseSlot33();
    virtual void mediaBaseSlot34();
    virtual void mediaBaseSlot35();
    virtual void mediaBaseSlot36();
    virtual void getFolderName(const CMediaEntryList &media, const int &mediaID, CHBString &name);
    virtual void mediaBaseSlot38();

private:
    char m_4[12];
};

class CMediaBaseClient {
public:
    virtual void mediaBaseClientSlot0();
    virtual void mediaBaseClientSlot1();
    virtual void mediaBaseClientSlot2();

private:
    char m_4[12];
};

class CMediaBaseObserver {
public:
    virtual void mediaBaseObserverSlot0();
    virtual void mediaBaseObserverSlot1();
    virtual void mediaBaseObserverSlot2();
};

class CEncodingList {
public:
    CEncodingList();
    ~CEncodingList();
    void append(const CHBString &encoding) __asm__("FUN_08064d54");

private:
    int m_0[4];
};

class CMediaStore {
public:
    void setEncodings(const CEncodingList &encodings, const CHBString &fallback) __asm__("FUN_084661ac");
    void addListener(unsigned event, CMediaBaseClient *listener) __asm__("FUN_08465b40");

    void restart(int enableDrive) __asm__("FUN_08465ec4");

    const int &currentReadyState() const { return readyState; }
    bool isReadyStateValid() const { return readyStateValid == 2; }
    const int &currentRegionCode() const { return regionCode; }

    char m_0[0x64];
    int readyState;
    char m_104[0x94 - 0x68];
    int regionCode;
    int m_152;
    int readyStateValid;
    int m_160;
    int regionCodeState;
    char m_168[0xb4 - 0xa8];
    int eventState;
    char m_184[0xcc - 0xb8];
    int mediaState;
    char m_208[0xe8 - 0xd0];
    unsigned event;
    unsigned long long mediaID;
};

class CPresCtrlTimer {
public:
    void start(int interval, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    char m_0[16];
};

class CPMMEMediaBase : public CPMMEMediaBaseCtrl, public CMediaBaseClient, public CMediaBaseObserver {
public:
    CPMMEMediaBase(int type);
    virtual ~CPMMEMediaBase();
    void onTimer(const STimerEvent &event) __asm__("FUN_0879d344");
    void onMediaStoreEvent(const struct SMediaStoreEvent &event) __asm__("FUN_0879d42c");

protected:
    char m_36[56 - 36];
    CMediaStore *m_mediaStore;
    CPMMEMediaBaseModel *m_mediaModel;
    char m_64[84 - 64];
    CPresCtrlTimer m_startupTimer;
    char m_100[120 - 100];
};

class CPersistenceClientBase {
public:
    virtual ~CPersistenceClientBase();
    virtual void persistenceSlot0();
    virtual void persistenceSlot1();
    virtual void persistenceSlot2();
    virtual void persistenceSlot3();
    virtual void persistenceSlot4();
    virtual void persistenceSlot5();
    virtual void persistenceSlot6();
    virtual void persistenceSlot7();
    virtual void persistenceSlot8();
    virtual void persistenceSlot9();
    virtual void persistenceSlot10();
    virtual void persistenceSlot11();
    virtual void persistenceSlot12();
    virtual void persistenceSlot13();
    virtual void persistenceSlot14();
    virtual void persistenceSlot15();
    virtual void persistenceSlot16();
    virtual void persistenceSlot17();
    virtual void persistenceSlot18();
    virtual void persistenceSlot19();
    virtual void persistenceSlot20();
    virtual void persistenceSlot21();
    virtual void persistenceSlot22();
    virtual void persistenceSlot23();
    virtual void persistenceSlot24();
    virtual void persistenceSlot25();
    virtual void persistenceSlot26();
    virtual void persistenceSlot27();
    virtual void persistenceSlot28();
    virtual void persistenceSlot29();
    virtual void persistenceSlot30();
    virtual void persistenceSlot31();
    virtual void persistenceSlot32();
    virtual void persistenceSlot33();
    virtual void persistenceSlot34();
    virtual void persistenceSlot35();

private:
    char m_4[12];
};

class CPersistenceObserver {
public:
    virtual void persistenceObserverSlot0();
    virtual void persistenceObserverSlot1();
    virtual void persistenceObserverSlot2();
    virtual void persistenceObserverSlot3();
};

class CSPHPersistenceClientBase : public CPersistenceClientBase, public CPersistenceObserver {
public:
    CSPHPersistenceClientBase(const char *name);
    virtual ~CSPHPersistenceClientBase();
    void requestReadInt(int nameSpace, long long key) __asm__("FUN_08589018");
    void request(unsigned id, int start) __asm__("FUN_08718b30");

private:
    char m_20[8];
};

class CDriveControlListener {
public:
    CDriveControlListener();
    virtual ~CDriveControlListener();
    virtual void driveControlSlot0();

private:
    char m_4[12];
};

#endif
