/* asmtree-syms: _ZTV13CBinaryParser=0x08092e34 _ZN13CBinaryParserC1Eii=0x0806b30c _ZN13CBinaryParserD1Ev=0x0806b348 _ZN13CBinaryParserD0Ev=0x0806b390 _ZN7CParserC2Ev=0x0806ced8 _ZN7CParserD2Ev=0x0806cef0 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "CTrace.h"

class CConfigLogger {
public:
    static void print(const char *fmt, ...) __asm__("FUN_0806b034");
};

class CParser {
public:
    CParser();
    virtual ~CParser();
    virtual int init() = 0;
    virtual int next(void *token) = 0;
};

struct TokList {
    int type;
    int a;
    int n;
    int b;
    int items[64];
};

struct TokList2 {
    int type;
    int a;
    int b;
    int n;
    int items[64];
};

struct TokStr2 {
    int type;
    int a;
    int b;
    int len1;
    char buf1[0x100];
    int len2;
    char buf2[0x100];
    int c;
};

static inline int rd(int *&p)
{
    return *p++;
}

static inline int rdl(char *&p)
{
    int v = *(int *)p;
    p += 4;
    return v;
}

static inline int rds(char *&p)
{
    int v = *(short *)p;
    p += 2;
    return v;
}

static inline void rds(char *&p, short &v)
{
    v = *(short *)p;
    p += 2;
}

struct TokStr4 {
    int type;
    int a;
    int b;
    int c;
    short s[4];
    short len1;
    short len2;
    char buf1[0x100];
    char buf2[0x100];
};

class CBinaryParser : public CParser {
public:
    CBinaryParser(int fd, int size);
    virtual ~CBinaryParser();
    virtual int init() __asm__("FUN_0806b3e4");
    virtual int next(void *token) __asm__("FUN_0806b624");

    int readList(TokList *t, int *d) __asm__("FUN_0806b488");
    int readSeven(int *t, int *d) __asm__("FUN_0806b4c2");
    int readList2(TokList2 *t, int *d) __asm__("FUN_0806b4f6");
    int readStr2(TokStr2 *t, char *d) __asm__("FUN_0806b530");
    int readStr4(TokStr4 *t, char *d) __asm__("FUN_0806b59c");

    int readPair(int *t, int *d)
    {
        if (d == 0)
            return -1;
        t[1] = d[0];
        t[2] = d[1];
        return 0;
    }

    int readPair3(int *t, int *d)
    {
        if (d == 0)
            return -1;
        t[1] = d[0];
        t[3] = d[1];
        return 0;
    }

    int mFd;
    int mSize;
    char *mData;
    char *mPos;
    char *mEnd;
};

CBinaryParser::CBinaryParser(int fd, int size)
{
    mFd = fd;
    mSize = size;
    mData = 0;
    mPos = 0;
    mEnd = 0;
}

CBinaryParser::~CBinaryParser()
{
    if (mData != 0)
        free(mData);
}

int CBinaryParser::readList(TokList *t, int *d)
{
    if (d == 0)
        return -1;
    t->a = rd(d);
    t->n = rd(d);
    t->b = d[0];
    d++;
    for (int i = 0; i < t->n; i++)
        t->items[i] = rd(d);
    return 0;
}

int CBinaryParser::readSeven(int *t, int *d)
{
    if (d == 0)
        return -1;
    t[1] = rd(d);
    t[2] = rd(d);
    t[3] = rd(d);
    t[4] = rd(d);
    t[5] = rd(d);
    t[6] = rd(d);
    t[7] = *d;
    return 0;
}

int CBinaryParser::readList2(TokList2 *t, int *d)
{
    if (d == 0)
        return -1;
    t->a = rd(d);
    t->b = rd(d);
    t->n = d[0];
    d++;
    for (int i = 0; i < t->n; i++)
        t->items[i] = rd(d);
    return 0;
}

int CBinaryParser::readStr2(TokStr2 *t, char *d)
{
    if (d == 0)
        return -1;
    t->a = rdl(d);
    t->b = rdl(d);
    t->c = rdl(d);
    t->len1 = rds(d);
    t->len2 = rds(d);
    memcpy(t->buf1, d, t->len1);
    int n = t->len1;
    memcpy(t->buf2, d + n, t->len2);
    return 0;
}

int CBinaryParser::init()
{
    int n;
    int r = -1;
    if (mSize > 2) {
        mSize -= 2;
        mData = (char *)malloc(mSize + 1);
        if (mData != 0)
            goto loaded;
        debugErr("CBinaryParser::init: could not read the required amount of bytes\n");
    }
    close(mFd);
    return -1;

loaded:
    mPos = mData;
    read(mFd, mData, 2);
    n = read(mFd, mData, mSize);
    close(mFd);
    if (mSize != n) {
        debugErr("CBinaryParser::init: could not read the required amount of bytes\n");
    } else {
        mEnd = mData + mSize;
        r = 0;
    }
    return r;
}

int CBinaryParser::readStr4(TokStr4 *t, char *d)
{
    if (d == 0)
        return -1;
    t->a = rdl(d);
    t->b = rdl(d);
    rds(d, t->s[0]);
    rds(d, t->s[1]);
    rds(d, t->s[2]);
    rds(d, t->s[3]);
    t->c = rdl(d);
    rds(d, t->len1);
    int n = t->len1;
    rds(d, t->len2);
    memcpy(t->buf1, d, n);
    int m = t->len1;
    memcpy(t->buf2, d + m, t->len2);
    return 0;
}

int CBinaryParser::next(void *token)
{
    int *t = (int *)token;
    int r = -1;
    if (mPos == 0 || mEnd == 0)
        return r;
    if (mPos >= mEnd)
        return r;
    int len = *(short *)mPos;
    mPos += 2;
    memset(t, 0, 0x411c);
    t[0] = r;
    char *p = mPos;
    if (len > 0 && p + len <= mEnd) {
        int type = *(short *)p;
        t[0] = type;
        char *d = p + 2;
        switch (type) {
        case 16:
            *(float *)&t[1] = *(float *)d;
            break;
        case 17:
            *(float *)&t[1] = *(float *)d;
            break;
        case 29:
            *(float *)&t[1] = *(float *)d;
            break;
        case 22:
            strncpy((char *)&t[1], d, 0x4000);
            break;
        case 23:
            strncpy((char *)&t[1], d, 0x4000);
            break;
        case 28:
            strncpy((char *)&t[1], d, 0x4000);
            break;
        case 48:
            readStr4((TokStr4 *)t, d);
            break;
        case 49:
            readPair(t, (int *)d);
            break;
        case 51:
            readPair(t, (int *)d);
            break;
        case 50:
            readList((TokList *)t, (int *)d);
            break;
        case 52:
            readStr2((TokStr2 *)t, d);
            break;
        case 53:
            readList2((TokList2 *)t, (int *)d);
            break;
        case 55:
            readSeven(t, (int *)d);
            break;
        case 80:
            t[1] = *(int *)d;
            break;
        case 82:
            readPair3(t, (int *)d);
            break;
        case 83:
            t[1] = *(signed char *)d;
            break;
        default:
            CConfigLogger::print("ERROR: Invalid command: 0x%02x", t[0]);
            break;
        }
        mPos += len;
        r = 0;
    }
    return r;
}
