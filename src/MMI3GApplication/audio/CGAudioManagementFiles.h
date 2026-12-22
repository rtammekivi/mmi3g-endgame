#ifndef CGAUDIOMANAGEMENTFILES_H
#define CGAUDIOMANAGEMENTFILES_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

struct CMediaFile {
    int m_length;
    int m_id;
    CHBString m_title;
    CHBString m_name;
    int m_16[7];
};

class CMediaFileList {
public:
    ~CMediaFileList();
    int count() const { return m_count; }
    CMediaFile &operator[](int index) __asm__("FUN_085d58c0");
    CMediaFile &at(int index) __asm__("FUN_085d4a0c");

private:
    int m_count;
    int m_4[13];
};

struct CMediaFileGroup {
    CMediaFileGroup(const CMediaFileGroup &other);
    ~CMediaFileGroup();

    int m_folderId;
    CMediaFileList m_files;
};

class CMediaFileMap {
public:
    int count() const { return m_count; }
    CMediaFileGroup &operator[](int index) __asm__("FUN_085d6120");
    int indexOf(const int &folderID) const __asm__("FUN_085d7ddc");
    CMediaFileList &value(int index) __asm__("FUN_085d6158");

private:
    int m_count;
    int m_4[19];
};

struct CMediaFolder {
    CHBString m_name;
    int m_id;
    int m_8;
};

class CMediaFolderList {
public:
    int count() const { return m_count; }
    CMediaFolder &operator[](int index) __asm__("FUN_085d5888");
    CMediaFolder &at(int index) __asm__("FUN_085d49d4");

private:
    int m_count;
    int m_4[5];
};

struct CMediaFolderGroup {
    CMediaFolderGroup(const CMediaFolderGroup &other);
    ~CMediaFolderGroup();

    int m_folderId;
    CMediaFolderList m_folders;
};

class CMediaFolderMap {
public:
    int count() const { return m_count; }
    const int &key(int index) __asm__("FUN_085d5d60");
    CMediaFolderGroup &operator[](int index) __asm__("FUN_085d5d60");
    CMediaFolderList &value(int index) __asm__("FUN_085d5d74");

private:
    int m_count;
    int m_4[11];
};

struct CMediaPathReply {
    int m_id;
    int m_length;
    unsigned m_size;
    char m_path[604];
};

class CMediaFileReplies {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void posixPath(const CMediaPathReply &reply, int status);
};

enum { ROOT_FOLDER = 0x10000, REPLY_OK = 0, REPLY_NOT_FOUND = 2 };

enum { DISCONNECTED = 0x7fff };

struct CMediaPlayerInfo {
    int isConnected() const { return m_connection != DISCONNECTED; }

    int m_0;
    unsigned short m_4;
    unsigned short m_connection;
};

class CMediaFileSystem {
public:
    void dumpStatus() __asm__("FUN_085d7638");
    CHBString getPath(int id) __asm__("FUN_085d5d8c");
    void handlePOSIXGetPath(const int &id) __asm__("FUN_085d903c");

private:
    int m_0[2];
    CMediaFileReplies *m_replies;
    int m_12[8];
    CMediaPlayerInfo *m_player;
    int m_48[18];
    unsigned m_playedId;
    unsigned m_timePosition;
    int m_128[5];
    int m_countFiles;
    int m_countReceivedFiles;
    CMediaFileMap m_files;
    CMediaFolderMap m_folders;
    int m_oldStyleFBlock;
    CHBString m_sourceName;
    int m_status;
    int m_error;
};

#endif
