/* asmtree-syms: _ZTV13CBinaryParser=0x08092e34 _ZN13CBinaryParserC1Eii=0x0806b30c _ZN13CBinaryParserD1Ev=0x0806b348 _ZN13CBinaryParserD0Ev=0x0806b390 _ZN7CParserC2Ev=0x0806ced8 _ZN7CParserD2Ev=0x0806cef0 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <stdlib.h>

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

static inline int rd(int *&p)
{
    return *p++;
}

class CBinaryParser : public CParser {
public:
    CBinaryParser(int fd, int size);
    virtual ~CBinaryParser();
    virtual int init() __asm__("FUN_0806b3e4");
    virtual int next(void *token) __asm__("FUN_0806b624");

    int readList(TokList *t, int *d) __asm__("FUN_0806b488");
    int readSeven(int *t, int *d) __asm__("FUN_0806b4c2");
    int readList2(TokList2 *t, int *d) __asm__("FUN_0806b4f6");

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
