#ifndef CPMMEFOLDERSELECTS_H
#define CPMMEFOLDERSELECTS_H

#include "CHBTrace.h"
#include "CHBString.h"

class CHBVariantList;

class CHBVariant64 {
public:
    CHBVariant64();
    CHBVariant64(int value);
    CHBVariant64(unsigned value);
    CHBVariant64(long long value);
    CHBVariant64(const CHBVariantList &list);
    CHBVariant64(unsigned value, int type);
    ~CHBVariant64();
    CHBVariant64 &operator=(const CHBVariant64 &value) __asm__("FUN_0832900c");
    CHBString toString() const __asm__("FUN_08329238");
    long long toInt64() const __asm__("FUN_0832914c");

private:
    int m_0[2];
};

class CHBVariantList {
public:
    ~CHBVariantList();

private:
    int m_0[2];
};

class CHBVariantListBuilder {
public:
    CHBVariantListBuilder(int a, int b);
    ~CHBVariantListBuilder();
    CHBVariantListBuilder &append(const CHBVariant64 &value) __asm__("FUN_0833243c");
    CHBVariantList list() const __asm__("FUN_08334150");

private:
    int m_0[4];
};

class CMediaDMSListener;

class CMediaDMSFacade {
public:
    virtual void facadeSlot0();
    virtual void facadeSlot1();
    virtual int selectQuery(CMediaDMSListener *listener, const CHBString &sql, int start, int count, int a, int b,
                            const CHBVariant64 *arguments, int c);
};

struct CMediaSourceKey {
    CMediaSourceKey();
    int m_0[2];
    int mediaId;
};

struct CFolderPath {
    CFolderPath();
    int size() const { return count; }
    const long long &last() const __asm__("FUN_087851a8");
    int count;
    int m_4[7];
};

class CPMMEFolderSelects {
public:
    CPMMEFolderSelects(int a, unsigned window) __asm__("FUN_087d6740");
    virtual ~CPMMEFolderSelects();
    virtual void setMedia(int mediaId);
    virtual void selectsSlot3();
    virtual void selectsSlot4();
    virtual void selectsSlot5();
    virtual void selectsSlot6();
    virtual void selectsSlot7();
    virtual int setContentType(const int &type);
    virtual int selectCountTracks();
    virtual int selectCountFolders();
    virtual int selectFoldersInFolder(const int &start, const int &count);
    virtual int executeCreateTrackTemp();
    virtual int onTableChanged(const CHBString &table);
    virtual void syncState(const long long &state);
    virtual void selectsSlot15();

protected:
    long long m_4;
    int m_12;
    unsigned m_window;
    CMediaSourceKey m_source;
    CFolderPath m_folderPath;
};

class CPMMEFolderSelectsDMS : public CPMMEFolderSelects {
public:
    CPMMEFolderSelectsDMS();
    virtual ~CPMMEFolderSelectsDMS();

protected:
    int m_64[2];
    CMediaDMSListener *m_listener;
    CMediaDMSFacade *m_dms;
};

class CPMMEFolderSelectsPlaylistData : public CPMMEFolderSelectsDMS {
public:
    CPMMEFolderSelectsPlaylistData();
    virtual ~CPMMEFolderSelectsPlaylistData();
    virtual int selectCountTracks() __asm__("FUN_087d6b64");
    virtual int selectCountFolders() __asm__("FUN_087d68b4");
};

class CPMMEFolderSelectsPlaylistList : public CPMMEFolderSelectsDMS {
public:
    CPMMEFolderSelectsPlaylistList();
    virtual ~CPMMEFolderSelectsPlaylistList();
    virtual int selectCountTracks() __asm__("FUN_087d7174");
    virtual int selectCountFolders() __asm__("FUN_087d7220");
    virtual int selectFoldersInFolder(const int &start, const int &count) __asm__("FUN_087d733c");
};

class CPMMEFolderSelectsContent : public CPMMEFolderSelectsDMS {
public:
    CPMMEFolderSelectsContent();
    virtual ~CPMMEFolderSelectsContent();
    virtual int selectCountTracks() __asm__("FUN_087dafe4");
    virtual int selectCountFolders() __asm__("FUN_087dae4c");
    virtual int selectFoldersInFolder(const int &start, const int &count) __asm__("FUN_087da8c8");

private:
    unsigned m_contentType;
};

class CPMMEFolderSelectsNormal : public CPMMEFolderSelectsDMS {
public:
    CPMMEFolderSelectsNormal();
    virtual ~CPMMEFolderSelectsNormal();
    virtual int selectCountTracks() __asm__("FUN_087db5d8");
    virtual int selectCountFolders() __asm__("FUN_087dba0c");
    virtual int selectFoldersInFolder(const int &start, const int &count) __asm__("FUN_087db374");
};

#endif
