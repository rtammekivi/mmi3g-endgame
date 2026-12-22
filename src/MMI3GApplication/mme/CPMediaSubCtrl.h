#ifndef CPMEDIASUBCTRL_H
#define CPMEDIASUBCTRL_H

#pragma interface

#include "CHBString.h"
#include "CMediumInfo.h"

struct CPlaylistEntry {
    CPlaylistEntry();
    ~CPlaylistEntry();
    CPlaylistEntry &operator=(const CPlaylistEntry &entry) __asm__("FUN_087740e0");
    long long &id() { return m_id; }
    const long long &id() const { return m_id; }

    long long m_id;
    CHBString m_title;
    CHBString m_artist;
    int m_type;
    int m_20;
    int m_24;
};

class CPlaylist {
public:
    CPlaylist();
    CPlaylist(const CPlaylist &p);
    ~CPlaylist();
    CPlaylist &operator=(const CPlaylist &p) __asm__("FUN_08780c34");
    CPlaylistEntry &last() __asm__("FUN_087851a8");
    const CPlaylistEntry &last() const __asm__("FUN_08784ff8");
    const CPlaylistEntry &parentFolder() const __asm__("FUN_087851a8");
    CPlaylistEntry &operator[](int i) __asm__("FUN_08777c78");
    const CPlaylistEntry &operator[](int i) const __asm__("FUN_0877793c");
    int count() const { return m_count; }
    void clear() __asm__("FUN_087781e0");
    void append(const CPlaylistEntry &entry) __asm__("FUN_08778968");
    void resize(int n, const CPlaylistEntry &fill) __asm__("FUN_08778160");
    void insert(int index, int n, const CPlaylistEntry *values) __asm__("FUN_087787fc");

private:
    int m_count;
    int m_capacity;
    CPlaylistEntry *m_data;
    CPlaylistEntry m_default;
};

class CLastMode {
public:
    ~CLastMode();
    void makeEmpty(const CMediumInfo &medium, const long long &id, const CHBString &name) __asm__("FUN_087b3af0");

    long long mediumID() const { return m_8; }

    long long m_0;
    long long m_8;
    long long m_16;
    long long m_24;
    unsigned long long m_position;
    int m_dbl;
    int m_44;
    int m_48;
    int m_noPosition;
    CHBString m_56;
    CHBString m_60;
    CPlaylist m_playlist;
};

class CPMediaBrowseState {
public:
    CPMediaBrowseState();
    ~CPMediaBrowseState();

private:
    int m_data[7];
};

class CPMediaSourceKey {
public:
    CPMediaSourceKey();
    ~CPMediaSourceKey();

    int m_0;
    int m_4;
    int m_8;
};

class CPMediaTrackInfo {
public:
    CPMediaTrackInfo(const long long &id)
    {
        m_id = id;
        m_12 = 0;
        m_20 = 0;
        m_28 = 0;
        m_64 = 0;
        m_72 = 0;
        m_80 = 0;
        m_88 = 0;
    }

    long long m_id;
    CHBString m_title;
    int m_12;
    CHBString m_artist;
    long long m_20;
    long long m_28;
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    CHBString m_48;
    CHBString m_52;
    CHBString m_56;
    CHBString m_60;
    long long m_64;
    long long m_72;
    long long m_80;
    int m_88;
};

class CPMediaPlayerResponses {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void responseSource(const CPMediaSourceKey &key);
    virtual void responseFolderPath(const CPlaylist &path);
    virtual void responseEntriesCount(int count);
    virtual void responseSlotType(int slotType);
    virtual void responseBrowseState(const CPMediaBrowseState &state);
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void responsePlaylist(const CPlaylist &playlist, const int &position);
    virtual void responseTrackInfo(const CPMediaTrackInfo &info);
    virtual void vf16();
    virtual void vf17();
    virtual void responseError(int error);
};

class CPFolderPath;
class CPlayPosition;

class CPMediaSubCtrl {
public:
    CPMediaSubCtrl();
    virtual ~CPMediaSubCtrl();
    virtual void setActive(const int &active);
    virtual void setFolderForPlayMode(int &mode, const long long &folderID, const unsigned long long &entryID, int b, int c,
                                      const long long &contentType, const CHBString &query);
    virtual void restartAt(const long long &fid);
    virtual void requestSetEntry(const long long &entryID);
    virtual void adjustScope(const long long &stamp);
    virtual void requestChangeFolder(const void *folder);
    virtual void setMedium(const CMediumInfo &medium);
    virtual void setActiveMedia(const CLastMode &lastMode, int autoPlay) __asm__("FUN_0879d0f0");
    virtual void requestPlaylist(int a, int b, int c, int d);
    virtual void requestSetRating(const long long &entryID, const unsigned &rating);
    virtual void requestFullyQualifiedName(const void *entry);
    virtual void requestTrackInfo(const long long &id);
    virtual void skipFolder(const CPFolderPath &path, const CPlayPosition &position, int direction);
    virtual int getCachedFolder(const CPlayPosition &position, CPFolderPath &path, CHBString &folder, CHBString &file,
                                int &flags) __asm__("FUN_0878a420");
    virtual void playNextFolder(const CPFolderPath &path, const CPlayPosition &position) __asm__("FUN_0878a430");
    virtual void vf17_095ffc00() __asm__("FUN_0878a43e");

protected:
    CPMediaPlayerResponses *m_responses;
};

class CPMediaPlayerDefaultCtrl : public CPMediaSubCtrl {
public:
    CPMediaPlayerDefaultCtrl(void *context);
    virtual ~CPMediaPlayerDefaultCtrl();
    virtual void setActive(const int &active) __asm__("FUN_0879cae4");
    virtual void setFolderForPlayMode(int &mode, const long long &folderID, const unsigned long long &entryID, int b, int c,
                                      const long long &contentType, const CHBString &query) __asm__("FUN_0879caf6");
    virtual void restartAt(const long long &fid) __asm__("FUN_0879cb04");
    virtual void requestSetEntry(const long long &entryID) __asm__("FUN_0879cb12");
    virtual void adjustScope(const long long &stamp) __asm__("FUN_0879cb20");
    virtual void requestChangeFolder(const void *folder) __asm__("FUN_0879cb2e");
    virtual void setMedium(const CMediumInfo &medium) __asm__("FUN_0879cc84");
    virtual void requestPlaylist(int a, int b, int c, int d) __asm__("FUN_0879ccfc");
    virtual void requestSetRating(const long long &entryID, const unsigned &rating) __asm__("FUN_0879cb3c");
    virtual void requestFullyQualifiedName(const void *entry) __asm__("FUN_0879cb4a");
    virtual void requestTrackInfo(const long long &id) __asm__("FUN_0879cbe4");
    virtual void skipFolder(const CPFolderPath &path, const CPlayPosition &position, int direction) __asm__("FUN_0879cb58");
    void streamTrackInfo(CPMediaTrackInfo &info);

private:
    int m_8;
};

#endif
