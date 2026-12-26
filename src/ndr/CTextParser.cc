/* asmtree-syms: _ZTV7CParser=0x080934dc _ZN7CParserC2Ev=0x0806ced8 _ZN7CParserD2Ev=0x0806cef0 _ZN7CParserD1Ev=0x0806cf08 _ZN7CParserD0Ev=0x0806cf20 _ZTV10CPreParser=0x080934f4 _ZN10CPreParserC1Ev=0x0806cf3c _ZN10CPreParserD1Ev=0x0806cf5c _ZN10CPreParserD0Ev=0x0806cf74 _ZTV11CTextParser=0x08092eb0 _ZN11CTextParserC1EiiPKcS1_=0x0806b814 _ZN11CTextParserD1Ev=0x0806b8b4 _ZN11CTextParserD0Ev=0x0806b92c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include "CTrace.h"

class CConfigLogger {
public:
    static int print(const char *fmt, ...) __asm__("FUN_0806b034");
};

struct CTokenName {
    const char *name;
    int type;
};

extern const CTokenName tokenNames[18] __asm__("d_08093444");

class CParser {
public:
    CParser();
    virtual ~CParser();
    virtual int init() = 0;
    virtual int next(int *t) = 0;
};

class CPreParser {
public:
    CPreParser();
    virtual ~CPreParser();
    int process(char *dst, char *src) __asm__("FUN_0806cf90");
    char *token(char *s, const char *delim, int flags) __asm__("FUN_0806d010");
    char *quoted(char *s, const char *delim) __asm__("FUN_0806d2c4");
    int escape(char *dst, char *src) __asm__("FUN_0806d108");
    int hash(const char *s, int n) __asm__("FUN_0806d390");

    int m4;
    int m8;
    int mC;
};

class CTextParser : public CParser {
public:
    CTextParser(int fd, int size, const char *file, const char *bin);
    virtual ~CTextParser();
    virtual int init() __asm__("FUN_0806b9b0");
    virtual int next(int *t) __asm__("FUN_0806cd88");

    int readParams(int *t, char *s) __asm__("FUN_0806c48c");
    int processToken(int *t, char *s) __asm__("FUN_0806c81c");
    int insertIncludedConfig(int len, const char *text) __asm__("FUN_0806c3b4");
    int includeConfig(const char *file, char **out) __asm__("FUN_0806c24c");

    int parse2(int *t, char *s) __asm__("FUN_0806baac");
    int parseList(int *t, char *s) __asm__("FUN_0806bb28");
    int parse7(int *t, char *s) __asm__("FUN_0806bbf4");
    int parsePair(int *t, char *s) __asm__("FUN_0806bcf4");
    int parseIdList(int *t, char *s) __asm__("FUN_0806bd70");
    int parsePair2(int *t, char *s) __asm__("FUN_0806be34");
    int parseMonitor(int *t, char *s) __asm__("FUN_0806beb0");
    int parseCreate(int *t, char *s) __asm__("FUN_0806c04c");

    FILE *mOut;
    int mFd;
    int mSize;
    char *mBuf;
    char *mCur;
    char *mEnd;
    const char *mFile;
    int mLine;
    CPreParser mPre;
};

extern const int binMagic __asm__("d_08092fd0");

CParser::CParser()
{
}

CParser::~CParser()
{
}

CPreParser::CPreParser()
{
    m4 = 0;
    m8 = 0;
    mC = 0;
}

CPreParser::~CPreParser()
{
}

CTextParser::CTextParser(int fd, int size, const char *file, const char *bin)
    : mOut(0), mFd(fd), mSize(size), mBuf(0), mCur(0), mEnd(0), mFile(file), mLine(1)
{
    if (bin != 0) {
        mOut = fopen(bin, "wb");
        if (mOut != 0)
            fwrite(&binMagic, 4, 1, mOut);
    }
}

CTextParser::~CTextParser()
{
    if (mBuf != 0) {
        free(mBuf);
        mBuf = 0;
        mCur = 0;
        mEnd = 0;
    }
    if (mOut != 0)
        fclose(mOut);
}

int CTextParser::parse2(int *t, char *s)
{
    char *end;
    int r = -1;
    if (s == 0)
        return r;
    char *p = mPre.token(s, " ,{", 0);
    if (p == 0)
        return r;
    t[1] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return r;
    t[2] = strtol(p, &end, 0);
    return 0;
}

int CTextParser::parse7(int *t, char *s)
{
    char *end;
    if (s == 0)
        return -1;
    char *p = mPre.token(s, " ,{", 0);
    if (p == 0)
        return -1;
    t[1] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return -1;
    t[2] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return -1;
    t[3] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return -1;
    t[4] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return -1;
    t[5] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return -1;
    t[6] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return -1;
    t[7] = strtol(p, &end, 0);
    return -1;
}

int CTextParser::parsePair(int *t, char *s)
{
    char *end;
    int r = -1;
    if (s == 0)
        return r;
    char *p = mPre.token(s, " ,{", 0);
    if (p == 0)
        return r;
    t[1] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return r;
    t[2] = strtol(p, &end, 0);
    return r;
}

int CTextParser::parsePair2(int *t, char *s)
{
    char *end;
    int r = -1;
    if (s == 0)
        return r;
    char *p = mPre.token(s, " ,{", 0);
    if (p == 0)
        return r;
    t[1] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return r;
    t[2] = strtol(p, &end, 0);
    return r;
}

int CTextParser::insertIncludedConfig(int len, const char *text)
{
    if (mCur == 0 || mBuf == 0 || (mEnd == 0 || text == 0) != 0)
        return -1;
    int used = mCur - mBuf;
    int rest = mEnd - mCur + 1;
    int size = rest + len;
    if (len > used) {
        char *p = (char *)realloc(mBuf, size);
        if (p == 0) {
            debugErr("CTextParser::insertIncludedConfig: could not allocate the required amount of %ld bytes\n", size);
            return -1;
        }
        mBuf = p;
        __asm__ ("" : : "r" (len));
    }
    if (rest < 1)
        debugErr("CTextParser::insertIncludedConfig: wrong size of lRemainingBytes %ld bytes\n", rest);
    else
        memcpy(mBuf + len, mBuf + used, rest);
    memcpy(mBuf, text, len);
    mEnd = mBuf + size - 1;
    mCur = mBuf;
    return 0;
}

int CTextParser::init()
{
    int n;
    unsigned start;
    int r = -1;
    mBuf = (char *)malloc(mSize + 1);
    mCur = mBuf;
    if (mBuf != 0)
        goto allocated;
    debugErr("CTextParser::init: required memory(%ld bytes) not available\n", mSize);
    close(mFd);
    return r;

allocated:
    start = getTimeMs();
    n = read(mFd, mBuf, mSize);
    close(mFd);
    if (mSize != n) {
        debugErr("CTextParser::init: could not read the required amount of bytes\n");
    } else {
        mBuf[mSize] = 0;
        r = mPre.process(mBuf, mBuf);
        mEnd = mBuf + r;
        unsigned t = getTimeMs() - start;
        debugErr("CConfig::read and preprocess ConfigFile: required time %ld ms.\n", t);
        CTrace::instance()->point(0x578, 14);
        CTrace::log(5, "CTextParser::init: required time %ld ms\n", t);
    }
    return r;
}
