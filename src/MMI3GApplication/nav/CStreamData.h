#ifndef CSTREAMDATA_H
#define CSTREAMDATA_H

#pragma interface

#include "../navcore/acbs/debprot.h"

class CStreamData {
public:
    CStreamData();
    CStreamData(const CStreamData &other);
    CStreamData &operator=(const CStreamData &other) __asm__("FUN_09391236");
    const char *getStart() const __asm__("FUN_09391250");
    const char *getEnd() const __asm__("FUN_09391260");
    const char *getPosition() const __asm__("FUN_09391270");
    int setPosition(const char *position) __asm__("FUN_093912ac");
    int init(const char *start, const char *end) __asm__("FUN_093912d0");
    void open(const char *start, const char *end) __asm__("FUN_0939131c");
    unsigned getAvailable() const __asm__("FUN_09391330");
    int readInteger(unsigned *value) __asm__("FUN_09391360");
    int readShort(unsigned short *value) __asm__("FUN_093913ac");
    int readByte(char *value) __asm__("FUN_093913f8");

private:
    const char *m_position;
    const char *m_start;
    const char *m_end;
};

class CTaggedBlock {
public:
    CTaggedBlock();
    int read(CStreamData *stream, int tagSize) __asm__("FUN_0938e690");
    const CStreamData &getStream() const __asm__("FUN_0938e77c");

protected:
    const char *m_tag;
    CStreamData m_stream;
};

class CDirectoryBlock : public CTaggedBlock {
public:
    enum { Unknown, Route, Twids, Positions, Comment, Vias };
    enum { TagSize = 8 };

    CDirectoryBlock();
    int read(CStreamData *stream) __asm__("FUN_0938e928");
    int open(CStreamData *data) const __asm__("FUN_0938ea00");
    int getKind() const __asm__("FUN_0938e9f0");

private:
    int m_kind;
};

class CFileBlock : public CTaggedBlock {
public:
    enum { Unknown, Directory, Route, Third };
    enum { TagSize = 16, ChecksumSize = 4 };

    CFileBlock();
    int read(CStreamData *stream) __asm__("FUN_0938e7b0");
    int getKind() const __asm__("FUN_0938e8a4");
    int open(CStreamData *data) const __asm__("FUN_0938e8b4");

private:
    int m_kind;
};

extern const SDebprot g_streamWarning __asm__("d_09d2aa58");
void warnStream(const SDebprot *config, const char *format, ...) __asm__("FUN_08e832b0");

#endif
