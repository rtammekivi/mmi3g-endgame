#ifndef CGIRC_FILE_IO_STREAM_H
#define CGIRC_FILE_IO_STREAM_H

#pragma interface "CGIrcFileIOStream.h"

#include "../hb/CHBString.h"

struct IrcFileCacheData {
    int m_refCount;
    int m_size;
    const char *m_data;
};

class CHBErrorData {
public:
    explicit CHBErrorData(int size);
    ~CHBErrorData();
    int set(const void *data, int size, int offset) __asm__("FUN_08c7ab14");

    IrcFileCacheData *m_rep;
};

class CGIrcFileContents {
public:
    explicit CGIrcFileContents(const char *path);
    ~CGIrcFileContents();
    int read(void *data, int size) __asm__("FUN_09028f58");
    bool isValid() const { return m_data != 0; }

private:
    char *m_data;
    char *m_position;
    char *m_end;
};

class IIrcOutput {
public:
    virtual int write(const void *data, int size) = 0;
    virtual ~IIrcOutput() {}
};

class IIrcInput {
public:
    virtual int read(void *data, int size) = 0;
};

enum IrcOpenMode { IRC_OPEN_READ, IRC_OPEN_WRITE, IRC_OPEN_READ_WRITE };

class CGIrcFileIOStream : public IIrcOutput, public IIrcInput {
public:
    CGIrcFileIOStream();
    virtual int write(const void *data, int size) __asm__("FUN_09029564");
    virtual ~CGIrcFileIOStream();
    virtual int read(void *data, int size) __asm__("FUN_090294c0");
    int open(const char *path, int mode, bool cached) __asm__("FUN_0902909c");
    void close() __asm__("FUN_09029434");

private:
    int m_fd;
    CGIrcFileContents *m_contents;
    CHBErrorData *m_cache;
    int m_cacheSize;
};

extern "C" int pthread_mutex_lock(void *mutex) __asm__("FUN_0804c770");
extern "C" int pthread_mutex_unlock(void *mutex) __asm__("FUN_0804bd28");

class CHBMutexPair {
public:
    CHBMutexPair(int a, int b);
    ~CHBMutexPair();

    int m_0[2];
};

class CGIrcMessage;

class CGIrcDevice {
public:
    explicit CGIrcDevice(const char *path);
    ~CGIrcDevice();
    int open() __asm__("FUN_09029658");
    void close() __asm__("FUN_09029674");
    int request(CGIrcMessage &message) __asm__("FUN_090296b0");

private:
    IIrcOutput *output() __asm__("FUN_0902968c");
    IIrcInput *input() __asm__("FUN_0902969e");

    CHBString m_path;
    CGIrcFileIOStream m_stream;
    CHBMutexPair m_lock;
};

struct IrcMessageHeader {
    unsigned short length;
    unsigned short status;
    unsigned char version;
    unsigned char pad[3];
};

class CGIrcMessage {
public:
    CGIrcMessage();
    virtual ~CGIrcMessage();
    virtual int send(IIrcOutput *output) = 0;
    virtual int receive(IIrcInput *input) __asm__("FUN_090297c8");

    void setValue(unsigned short id, unsigned short value)
    {
        m_id = id;
        m_values[0] = value;
    }

    unsigned short m_length;
    unsigned short m_4;
    unsigned char m_version;
    unsigned char m_7;
    unsigned short m_id;
    short m_values[1024];
    IrcMessageHeader m_reply;
    short m_error;
};

class CGIrcLock {
public:
    explicit CGIrcLock(CHBMutexPair *mutex) : m_mutex(mutex) { pthread_mutex_lock(m_mutex); }
    ~CGIrcLock() { pthread_mutex_unlock(m_mutex); }

private:
    CHBMutexPair *m_mutex;
};

extern int ircTraceLevel __asm__("d_09a5cc10");
extern int ircCacheSize __asm__("d_09a5cc0c");

void ircError(const char *format, ...) __asm__("FUN_09029914");
void ircTrace(const char *format, ...) __asm__("FUN_090299a8");

#endif
