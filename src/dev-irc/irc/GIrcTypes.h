#ifndef GIRCTYPES_H
#define GIRCTYPES_H

#pragma interface

#include "CHBBuffer.h"

class CGIrcOutputStream {
public:
    virtual int write(const void *data, int size) = 0;
    int writeShort(unsigned short value) { return write(&value, sizeof(value)); }
    int writeBuffer(const CHBBuffer &buffer, unsigned int size) __asm__("FUN_0804634c");
};

class CGIrcInputStream {
public:
    virtual int read(void *data, int size) = 0;
    int readBuffer(CHBBuffer &buffer, unsigned int size) __asm__("FUN_08046510");
};

class CGIrcMemoryStream : public CGIrcOutputStream {
public:
    CGIrcMemoryStream() __asm__("FUN_08046594");
    virtual int write(const void *data, int size);
    virtual ~CGIrcMemoryStream();
    void reset() { m_size = 0; }
    const char *data() const { return m_data; }
    int size() const { return m_size; }

private:
    char *m_data;
    unsigned int m_size;
    unsigned int m_capacity;
};

class CGIrcTextFile {
public:
    explicit CGIrcTextFile(const char *name);
    ~CGIrcTextFile();
    int nextEntry(char *key, char *value) __asm__("FUN_08046180");
    int read(void *data, unsigned int size) __asm__("FUN_080461e0");
    const char *data() const { return m_begin; }

private:
    char *m_begin;
    char *m_position;
    char *m_end;
};

class CGIrcFileIOStream : public CGIrcOutputStream, public CGIrcInputStream {
public:
    enum Mode { Read, Write, ReadWrite };

    CGIrcFileIOStream();
    virtual int write(const void *data, int size);
    virtual ~CGIrcFileIOStream();
    virtual int read(void *data, int size);
    bool open(const char *name, int mode, int buffered) __asm__("FUN_080467ac");
    void close() __asm__("FUN_08046c30");
    int exists(const char *name) __asm__("FUN_08046a7c");
    void remove(const char *name) __asm__("FUN_08046adc");

private:
    int m_fd;
    CGIrcTextFile *m_reader;
    CHBBuffer *m_cache;
    int m_cached;
};

#endif
