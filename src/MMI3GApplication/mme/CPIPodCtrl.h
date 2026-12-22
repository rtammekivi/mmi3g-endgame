#ifndef CPIPODCTRL_H
#define CPIPODCTRL_H

#pragma interface

#include "CHBString.h"
#include "CPMediaSubCtrl.h"
#include "CPIPodData.h"

class CPIPodResponses {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void responseFullyQualifiedName(const long long &entry, const CHBString &name);
    virtual void responseRating(const long long &entry, const unsigned &rating);
    virtual void responseError(unsigned error);
};

class CPIPodAutoplayListener;

class CPIPodAutoplay {
public:
    int start(CPIPodAutoplayListener *listener, int playbackMode) __asm__("FUN_0878db00");
    void reset() __asm__("FUN_0878d318");

private:
    int m_0[116];
};

class CPIPodFolderIDMapper {
public:
    void reset() __asm__("FUN_0878775c");
};

class CPIPodMapper {
public:
    void detach(void *owner, void *entry) __asm__("FUN_084542ac");
};

class CPIPodHub {
public:
    void addListener(unsigned id, void *listener) __asm__("FUN_08465b40");
    void removeListener(void *listener) __asm__("FUN_08465b68");
    const unsigned &event() const { return m_event; }
    const long long &eventMedium() const { return m_eventMedium; }

private:
    char m_0[0xe8];
    unsigned m_event;
    long long m_eventMedium;
};

struct SIPodMediastoreEvent {
    char m_0[28];
    unsigned m_id;
};

extern const CHBString ipodEmptyName __asm__("d_09a6b4c0");

class CPIPodListHandling {
public:
    void reset() __asm__("FUN_08787f10");
    void setActive(int active) __asm__("FUN_08787fa8");
    void requestPlaylist(int a, int b, int c, int d) __asm__("FUN_087883a4");
    void requestChangeFolder(const void *folder) __asm__("FUN_08788ae4");
};

class CPIPodCtrl {
public:
    virtual ~CPIPodCtrl();
    virtual void setActive(const int &active) __asm__("FUN_0878aa1c");
    virtual void setFolderForPlayMode(int &mode, const long long &folderID, const unsigned long long &entryID, int b, int c,
                                      const long long &contentType, const CHBString &query) __asm__("FUN_0878a704");
    virtual void restartAt(const long long &fid) __asm__("FUN_0878adac");
    virtual void requestSetEntry(const long long &entryID) __asm__("FUN_0878ad34");
    virtual void adjustScope(const long long &stamp) __asm__("FUN_0878ad70");
    virtual void requestChangeFolder(const void *folder) __asm__("FUN_0878a61c");
    virtual void requestSetActiveMedia(const CLastMode &lastMode) __asm__("FUN_0878b76c");
    virtual void setActiveMedia(const CLastMode &lastMode, int autoPlay) __asm__("FUN_0879d0f0");
    virtual void requestPlaylist(int a, int b, int c, int d) __asm__("FUN_0878a668");
    virtual void requestSetRating(const long long &entryID, const unsigned &rating) __asm__("FUN_0878a7b0");
    virtual void requestFullyQualifiedName(const long long &entry) __asm__("FUN_0878a81c");
    virtual void requestTrackInfo(const long long &id) __asm__("FUN_0878b0c8");
    virtual void skipFolder(const CPFolderPath &path, const CPlayPosition &position, int direction) __asm__("FUN_0878acec");
    virtual int getCachedFolder(const CPlayPosition &position, CPFolderPath &path, CHBString &folder, CHBString &file,
                                int &flags) __asm__("FUN_0878a420");
    virtual void playNextFolder(const CPFolderPath &path, const CPlayPosition &position) __asm__("FUN_0878a430");
    virtual void vf17() __asm__("FUN_0878a43e");

    void processMediastoreEvent(const SIPodMediastoreEvent &event) __asm__("FUN_0878a8ac");
    void listen() __asm__("FUN_0878a9f4");
    void unlisten() __asm__("FUN_0878aad4");
    void reset() __asm__("FUN_0878a578");
    void getBrowseState(CPMediaBrowseState &state) const __asm__("FUN_0878b6e0");
    int playbackMode() const __asm__("FUN_0878a480");

    CPIPodListHandling &list() { return *(CPIPodListHandling *)((char *)this + 0x29c); }
    CPIPodAutoplay &autoplay() { return *(CPIPodAutoplay *)((char *)this + 0xcc); }
    CPIPodFolderIDMapper &mapper() { return *(CPIPodFolderIDMapper *)((char *)this + 0x394); }
    CPIPodData &data() { return *(CPIPodData *)((char *)this + 52); }
    CHBString &name() { return *(CHBString *)((char *)this + 0x42c); }

    char m_pad4[36];
    CPIPodResponses *m_responses;
    CPIPodHub *m_hub;
    CPIPodMapper *m_mapper;
    CPIPodData m_data;
    CPIPodAutoplay m_autoplay;
    char m_29c[0x428 - 0x29c];
    int m_isMediumRemoved;
};

#endif
