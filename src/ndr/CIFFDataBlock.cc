/* asmtree-syms: _ZTV13CIFFDataBlock=0x080951f8 _ZN13CIFFDataBlockC1Ev=0x08079ecc _ZN13CIFFDataBlockD2Ev=0x0807a03c _ZN13CIFFDataBlockD1Ev=0x0807a084 _ZN13CIFFDataBlockD0Ev=0x0807a09c */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include <string.h>
#include "navutil.h"
#include "CIFFDataBlock.h"
#include "SenTrace.h"

CIFFDataBlock::CIFFDataBlock()
{
    mDecHdr = 0;
    mCodeHdr = 0;
    mDecBuf = 0;
    mCodeBuf = 0;
    mSize = 0;
    mReadPos = 0;
    mWritePos = 0;
    mCodeValid = 0;
    mDecValid = 0;
    mIndex = 0;
    mCur = 0;
}

CIFFDataBlock::~CIFFDataBlock()
{
}

int CIFFDataBlock::CreateForCoding(void *buf, unsigned long size)
{
    if (size < 20)
        return 0;
    if (buf == 0)
        return 0;
    mCodeHdr = (IFFHeader *)buf;
    mCodeBuf = (char *)buf;
    mSize = size;
    mDecBuf = 0;
    mReadPos = 0;
    mWritePos = 20;
    mCodeHdr->version = 100;
    mCodeHdr->hdrSize = 20;
    mCodeHdr->count = 0;
    mDecHdr = 0;
    mDecValid = 0;
    mCur = 0;
    mCodeValid = 1;
    return 1;
}

int CIFFDataBlock::GetId()
{
    unsigned short r = 0;
    if (mDecValid != 0 && mCur != 0)
        r = mCur->id;
    return r;
}

int CIFFDataBlock::GetLen()
{
    unsigned short r = 0;
    if (mDecValid != 0 && mCur != 0)
        r = mCur->len;
    return r;
}

void *CIFFDataBlock::GetData()
{
    void *r = 0;
    if (mDecValid != 0 && mCur != 0)
        r = mCur + 1;
    return r;
}

int CIFFDataBlock::IsValid()
{
    int r = 0;
    if (mDecBuf != 0)
        r = mDecValid;
    return r;
}

static inline void *getData(CIFFDataBlock *b)
{
    register void *r __asm__("r1");
    if (b->mDecValid != 0) {
        r = 0;
        if (b->mCur != 0)
            r = b->mCur + 1;
    } else {
        r = 0;
    }
    return r;
}

static inline unsigned short getLen(CIFFDataBlock *b)
{
    unsigned short r = 0;
    if (b->mDecValid != 0 && b->mCur != 0)
        r = b->mCur->len;
    return r;
}

unsigned long CIFFDataBlock::GetULong()
{
    unsigned char *p = (unsigned char *)getData(this);
    switch (getLen(this)) {
    case 1:
        return *p;
    case 2:
        return get16(p);
    case 4:
        return get32(p);
    }
    return 0;
}

float CIFFDataBlock::GetFloat()
{
    float f;
    unsigned long v = GetULong();
    memcpy(&f, &v, 4);
    return f;
}

unsigned long iffChecksum(const void *p, unsigned long size, int swap)
{
    unsigned long sum = 0;
    const unsigned long *b = (const unsigned long *)p;
    unsigned long n = size;
    unsigned long w;
    while (n > 3) {
        if ((long)sum < 0)
            sum = (sum << 1) ^ 0x4c11db7;
        else
            sum <<= 1;
        sum += 0xc7;
        w = get32(b++);
        if (swap)
            swap32(&w);
        sum += w;
        n -= 4;
    }
    if (n > 0) {
        const unsigned char *q = (const unsigned char *)b;
        do {
            sum += *q++;
        } while (--n != 0);
    }
    return sum;
}

int CIFFDataBlock::FinishCoding(void **buf, unsigned long *size, unsigned long *sum)
{
    if (mCodeValid == 0 || mCodeBuf == 0 || mCodeHdr == 0)
        return 0;
    mCodeHdr->checksum = iffChecksum(mCodeBuf + 4, mWritePos - 4, 0);
    *buf = mCodeBuf;
    *size = mWritePos;
    *sum = mCodeHdr->checksum;
    return 1;
}

int CIFFDataBlock::CreateForDecoding(void *buf, unsigned long size)
{
    mDecValid = 0;
    if (size < 20) {
        senTrace(senTracer(), 3, "CIFFDataBlock::CreateForDecoding: illegal buffer size");
        return 0;
    }
    if (buf == 0)
        return 0;
    mDecBuf = (char *)buf;
    mCodeBuf = 0;
    mSize = size;
    mWritePos = size;
    mDecHdr = (IFFHeader *)buf;
    mReadPos = ((IFFHeader *)buf)->hdrSize;
    mCodeHdr = 0;
    mCodeValid = 0;
    mDecValid = 1;
    mIndex = 0;
    mCur = 0;
    if (((IFFHeader *)buf)->size < 20 || ((IFFHeader *)buf)->size > size) {
        mDecValid = 0;
        senTrace(senTracer(), 3, "CIFFDataBlock::CreateForDecoding: illegal Header");
        return 0;
    }
    if (iffChecksum((char *)buf + 4, ((IFFHeader *)buf)->size - 4, 0) != mDecHdr->checksum) {
        mDecValid = 0;
        senTrace(senTracer(), 3, "CIFFDataBlock::CreateForDecoding: illegal Checksum");
        return 0;
    }
    senTrace(senTracer(), 2, "CIFFDataBlock::CreateForDecoding: %ld Elements (%ld bytes total size)", mDecHdr->count,
             mDecHdr->size);
    return 1;
}

static inline int isValid(CIFFDataBlock *b)
{
    if (b->mDecBuf == 0)
        return 0;
    return b->mDecValid;
}

int CIFFDataBlock::Next()
{
    mCur = 0;
    if (mDecBuf == 0)
        return 0;
    if (isValid(this) == 0 || mIndex >= mDecHdr->count)
        return 0;
    IFFElement *e = (IFFElement *)(mDecBuf + mReadPos);
    unsigned long a = (unsigned long)e & 1;
    if (a != 0) {
        senTrace(senTracer(), 3, "CIFFDataBlock::Next: Alignment correction");
        e = (IFFElement *)((char *)e - a + 2);
    }
    mCur = e;
    unsigned long rest = mSize - mReadPos;
    if (e->len + 4u > rest) {
        mDecValid = 0;
        return 0;
    }
    if (e->len == 0) {
        senTrace(senTracer(), 4, "CIFFDataBlock::Next Element=%ld(%ld) id=%d len=%d (illegal len)", mIndex,
                 mDecHdr->count, e->id, e->len);
        mDecValid = 0;
        return 0;
    } else {
        unsigned short n = 4;
        if (mCur != 0)
            n = mCur->len + 4;
        mReadPos += n;
        mIndex++;
        return 1;
    }
}

int CIFFDataBlock::Add(unsigned short id, int len, const void *data)
{
    if (mCodeBuf == 0)
        return 0;
    if (len + 4u > mSize - mWritePos) {
        mCodeValid = 0;
        return 0;
    }
    IFFElement *e = (IFFElement *)(mCodeBuf + mWritePos);
    unsigned long a = (unsigned long)e & 1;
    if (a != 0) {
        senTrace(senTracer(), 3, "CIFFDataBlock::Coding: Alignment correction");
        e = (IFFElement *)((char *)e + (2 - a));
    }
    e->id = id;
    e->len = len;
    memcpy(e + 1, data, len);
    mWritePos += (unsigned short)(e->len + 4);
    mCodeHdr->count++;
    mCodeHdr->size = mWritePos;
    return 1;
}
