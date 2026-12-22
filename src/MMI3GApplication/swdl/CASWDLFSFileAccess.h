#ifndef CASWDLFSFILEACCESS_H
#define CASWDLFSFILEACCESS_H

#pragma interface

#include "CSWString.h"

class CSWFileRequest {
public:
    CSWFileRequest(int id, const CHBString &path, int client, int mode);
    CSWFileRequest(int id, int client, int handle, int offset, int size, int buffer);
    CSWFileRequest(const CSWFileRequest &other);
    virtual ~CSWFileRequest();

    int m_kind;
    int m_client;
    CHBString m_path;
    int m_handle;
    int m_offset;
    int m_size;
    int m_buffer;
    int m_id;
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    CHBString m_48;
    CHBString m_52;
    CHBString m_56;
};

class CSWFileThread {
public:
    int state() const __asm__("FUN_086a99f8");
    void start(int thread, const CSWFileRequest &request) __asm__("FUN_086a97ec");
    bool stop(int id) __asm__("FUN_086a9a40");
};

class CSWFileRequestQueue {
public:
    int count() const { return m_count; }
    CSWFileRequest &at(int index) __asm__("FUN_0869b1e8");
    void append(const CSWFileRequest &request) __asm__("FUN_0869b568");
    void removeLast() __asm__("FUN_0869b09c");
    void remove(int first, int last) __asm__("FUN_0869b2cc");

private:
    int m_count;
};

class CASWDLFSFileAccess {
public:
    virtual ~CASWDLFSFileAccess();
    void setDirectory(const CSWString &directory) __asm__("FUN_0869ae20");
    int open(int client, const char *name, int reserved, int mode) __asm__("FUN_0869b894");
    int read(int handle, int offset, int size, int client, int buffer) __asm__("FUN_0869b824");
    void cancel(int id) __asm__("FUN_0869b754");
    static int nextId() __asm__("FUN_0869adac");
    static int fileSize(int handle) __asm__("FUN_0869aebc");

private:
    void start(const CSWFileRequest &request) __asm__("FUN_0869b584");
    void startNext() __asm__("FUN_0869b6b0");

    CSWString m_directory;
    int m_16;
    CSWFileThread *m_thread;
    CSWFileRequestQueue m_queue;
};

#endif
