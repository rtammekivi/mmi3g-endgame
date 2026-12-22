#ifndef CGAUDIOMANAGEMENTFILES_H
#define CGAUDIOMANAGEMENTFILES_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

struct CMediaFile {
    int m_0;
    int m_id;
    int m_8;
    CHBString m_name;
    int m_16[7];
};

class CMediaFileList {
public:
    int count() const { return m_count; }
    CMediaFile &operator[](int index) __asm__("FUN_085d58c0");

private:
    int m_count;
};

class CMediaFileMap {
public:
    int indexOf(const int &folderID) const __asm__("FUN_085d7ddc");
    CMediaFileList &value(int index) __asm__("FUN_085d6158");

private:
    int m_0[20];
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

private:
    int m_count;
};

class CMediaFolderMap {
public:
    int count() const { return m_count; }
    const int &key(int index) __asm__("FUN_085d5d60");
    CMediaFolderList &value(int index) __asm__("FUN_085d5d74");

private:
    int m_count;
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

class CMediaFileSystem {
public:
    CHBString getPath(int id) __asm__("FUN_085d5d8c");
    void handlePOSIXGetPath(const int &id) __asm__("FUN_085d903c");

private:
    int m_0[2];
    CMediaFileReplies *m_replies;
    int m_12[36];
    CMediaFileMap m_files;
    CMediaFolderMap m_folders;
};

#endif
