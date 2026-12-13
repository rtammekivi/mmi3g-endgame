/* asmtree-syms: _ZTV13CBinaryParser=0x08092e34 _ZN13CBinaryParserC1Eii=0x0806b30c _ZN13CBinaryParserD1Ev=0x0806b348 _ZN13CBinaryParserD0Ev=0x0806b390 _ZN7CParserC2Ev=0x0806ced8 _ZN7CParserD2Ev=0x0806cef0 */
#include <stdlib.h>

class CParser {
public:
    CParser();
    virtual ~CParser();
    virtual int init() = 0;
    virtual int next(void *token) = 0;
};

class CBinaryParser : public CParser {
public:
    CBinaryParser(int fd, int size);
    virtual ~CBinaryParser();
    virtual int init() __asm__("FUN_0806b3e4");
    virtual int next(void *token) __asm__("FUN_0806b624");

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
