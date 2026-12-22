#ifndef CPMMEFOLDERSELECTSFAKE_H
#define CPMMEFOLDERSELECTSFAKE_H

#include "CPMMEFolderSelects.h"

struct CPlaylistEntry {
    CPlaylistEntry();
    ~CPlaylistEntry();
    void setPlaylists() __asm__("FUN_087d7a60");
    long long id;
    CHBString name;
    CHBString displayName;
    int type;
    int m_20;
    int flags;
};

class CPlaylistEntryList {
public:
    CPlaylistEntryList(int capacity);
    CPlaylistEntry &operator[](int i) __asm__("FUN_08777c78");
    void clear() __asm__("FUN_087781e0");
    void append(const CPlaylistEntry &entry) __asm__("FUN_08778968");
    int size() const { return count; }

    int count;
    int m_4[9];
};

class CMediaRow {
public:
    CMediaRow();
    ~CMediaRow();
    CHBVariant64 get(int column) const __asm__("FUN_08f5b5a8");

private:
    int m_0[3];
};

struct SMediaResult {
    SMediaResult(const SMediaResult &result);
    int m_0;
};

class CMediaResultSet {
public:
    virtual void resultSlot0();
    virtual void resultSlot1();
    virtual void resultSlot2();
    virtual void resultSlot3();
    virtual void release();
    virtual void resultSlot5();
    virtual void resultSlot6();
    virtual void resultSlot7();
    virtual int rowCount();
    virtual void resultSlot9();
    virtual void resultSlot10();
    virtual void resultSlot11();
    virtual SMediaResult row(int i, CMediaRow &row);
};

typedef CMediaResultSet *ResultSetPointer;
typedef long long int64;

class CMediaQueryFacade {
public:
    virtual void queryFacadeSlot0();
    virtual void queryFacadeSlot1();
    virtual void queryFacadeSlot2();
    virtual void queryFacadeSlot3();
    virtual void queryFacadeSlot4();
    virtual void queryFacadeSlot5();
    virtual void queryFacadeSlot6();
    virtual void queryFacadeSlot7();
    virtual void queryFacadeSlot8();
    virtual void queryFacadeSlot9();
    virtual void queryFacadeSlot10();
    virtual void removeListener(int a, int b);
};

class CMediaFolderListener {
public:
    virtual void folderSlot0();
    virtual void folderSlot1();
    virtual void folderSlot2();
    virtual void folderSlot3();
    virtual void folderSlot4();
    virtual void folderSlot5();
    virtual void folderSlot6();
    virtual void folderSlot7();
    virtual void folderSlot8();
    virtual void folderSlot9();
    virtual void folderSlot10();
    virtual void folderSlot11();
    virtual void folderSlot12();
    virtual void folderSlot13();
    virtual void folderSlot14();
    virtual void folderSlot15();
    virtual void folderSlot16();
    virtual void folderSlot17();
    virtual void folderSlot18();
    virtual void folderSlot19();
    virtual void folderSlot20();
    virtual void folderSlot21();
    virtual void folderSlot22();
    virtual void folderSlot23();
    virtual void onFolderCount(const int &mediaId, const long long &count);
};

class CPMMEFolderSelectsPlaylistFake;
class CPMMEFolderSelectsFake;

typedef void (CPMMEFolderSelectsPlaylistFake::*PlaylistFakeHandler)(int key, CMediaResultSet *result);
typedef void (CPMMEFolderSelectsFake::*FakeHandler)(int key, CMediaResultSet *result);

struct SQueryValue {
    int m_0[4];
};

struct SPlaylistFakeQuery {
    SPlaylistFakeQuery(CMediaResultSet *const &query, const SQueryValue &value);
    ~SPlaylistFakeQuery();
    int m_0[5];
};

class CPlaylistFakeQueryMap {
public:
    int find(CMediaResultSet *const &query) const __asm__("FUN_087d8038");
    int find(const SPlaylistFakeQuery &query) const __asm__("FUN_087d7fe0");
    CMediaResultSet *&at(int i) __asm__("FUN_087d7d64");
    void removeAt(int i) __asm__("FUN_087d810c");
    void clear() __asm__("FUN_087d8834");
    int size() const { return count; }

    int count;
    int m_4[9];
};

class CPlaylistFakeQueries {
public:
    CPlaylistFakeQueries(CPMMEFolderSelectsPlaylistFake *owner, CMediaQueryFacade *facade);
    CMediaResultSet *select(PlaylistFakeHandler handler, int priority, int group, const CHBString &sql, int start,
                            int count, int a, int b, const CHBVariant64 *arguments, int c) __asm__("FUN_087d8450");
    void release(CMediaResultSet *query) __asm__("FUN_087d8124");
    void releaseAll() __asm__("FUN_087d8870");

private:
    int m_0;
    CPMMEFolderSelectsPlaylistFake *m_owner;
    CPlaylistFakeQueryMap m_queries;
    CMediaQueryFacade *m_facade;
    int m_mediaPresent;
};

struct SFakeQuery {
    SFakeQuery(CMediaResultSet *const &query, const SQueryValue &value);
    ~SFakeQuery();
    int m_0[5];
};

class CFakeQueryMap {
public:
    int find(CMediaResultSet *const &query) const __asm__("FUN_087da62c");
    int find(const SFakeQuery &query) const __asm__("FUN_087da5d4");
    CMediaResultSet *&at(int i) __asm__("FUN_087d9364");
    void clear() __asm__("FUN_087d9f78");
    int size() const { return count; }

    int count;
    int m_4[9];
};

class CFakeQueries {
public:
    CFakeQueries(CPMMEFolderSelectsFake *owner, CMediaQueryFacade *facade);
    CMediaResultSet *select(FakeHandler handler, int priority, int group, const CHBString &sql, int start, int count,
                            int a, int b, const CHBVariant64 *arguments, int c) __asm__("FUN_087d9860");
    void releaseAll() __asm__("FUN_087d9fb4");
    void setMediaPresent(int present) { m_mediaPresent = present; }

private:
    int m_0;
    CPMMEFolderSelectsFake *m_owner;
    CFakeQueryMap m_queries;
    CMediaQueryFacade *m_facade;
    int m_mediaPresent;
};

class CPMMEFolderSelectsPlaylistFake : public CPMMEFolderSelects {
public:
    CPMMEFolderSelectsPlaylistFake(CMediaFolderListener *listener, const CHBString &trackTable, const CHBString &folderTable);
    virtual ~CPMMEFolderSelectsPlaylistFake();
    virtual int setMediaId(const int &mediaId) __asm__("FUN_087d864c");
    virtual int onTableChanged(const CHBString &table) __asm__("FUN_087d7a1c");
    virtual void syncState(const unsigned long long &state) __asm__("FUN_087d869c");
    CPMMEFolderSelectsPlaylistFake *self() __asm__("FUN_087d78f4");
    void selectIsPlaylist() __asm__("FUN_087d858c");
    void vcSelectIsPlaylist(int key, CMediaResultSet *result) __asm__("FUN_087d7c5c");
    void setPlaylistFolder(int isPlaylist) __asm__("FUN_087d7bec");
    void notifyFolderCount() __asm__("FUN_087d7aac");

private:
    CMediaSourceKey m_source;
    CFolderPath m_folderPath;
    int m_64[2];
    int m_mediaId;
    unsigned long long m_state;
    CMediaFolderListener *m_listener;
    int m_hasFacade;
    CPlaylistFakeQueries m_queries;
    CMediaResultSet *m_playlistQuery;
    CPlaylistEntryList m_folders;
};

class CPMMEFolderSelectsFake : public CPMMEFolderSelects {
public:
    CPMMEFolderSelectsFake(CMediaFolderListener *listener, int b, const CHBString &trackTable, const CHBString &folderTable);
    virtual ~CPMMEFolderSelectsFake();
    virtual void setMedia(int mediaId) __asm__("FUN_087da048");
    virtual int onTableChanged(const CHBString &table) __asm__("FUN_087d9a48");
    virtual void syncState(const unsigned long long &state) __asm__("FUN_087d9ae0");
    CPMMEFolderSelectsFake *self() __asm__("FUN_087d8efc");
    void selectGetAllFtypes() __asm__("FUN_087d999c");
    void vcGetAllFtypes(int key, CMediaResultSet *result) __asm__("FUN_087d9be8");
    void selectRootFolderForFake() __asm__("FUN_087d9b3c");
    void vcRootFolderForFake(int key, CMediaResultSet *result) __asm__("FUN_087d910c");
    void notifyFolderCount() __asm__("FUN_087d900c");

private:
    CMediaSourceKey m_source;
    CFolderPath m_folderPath;
    int m_64[2];
    int m_mediaId;
    unsigned long long m_state;
    CMediaFolderListener *m_listener;
    int m_88;
    int m_facade;
    CFakeQueries m_queries;
    CMediaResultSet *m_ftypesQuery;
    CMediaResultSet *m_rootFolderQuery;
    CPlaylistEntryList m_folders;
    int m_folderCount;
};

#endif
