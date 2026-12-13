#include "../navutil.h"
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include "../SenTrace.h"
#include "../CIFFDataBlock.h"

unsigned long CIFFDataBlock::GetULong()
{
    unsigned char *p = (unsigned char *)GetData();
    switch (GetLen()) {
    case 1:
        return *p;
    case 2:
        return get16(p);
    case 4:
        return get32(p);
    }
    return 0;
}

int CIFFDataBlock::Next()
{
    mCur = 0;
    if (mDecBuf == 0 || mDecValid == 0 || mIndex >= mDecHdr->count)
        return 0;
    IFFElement *e = (IFFElement *)(mDecBuf + mReadPos);
    unsigned long a = (unsigned long)e & 1;
    if (a != 0) {
        senTrace(senTracer(), 3, "CIFFDataBlock::Next: Alignment correction");
        mCur = (IFFElement *)((char *)e + (2 - a));
    } else {
        mCur = e;
    }
    e = mCur;
    if (e->len + 4u > mSize - mReadPos) {
        mDecValid = 0;
        return 0;
    }
    if (e->len == 0) {
        senTrace(senTracer(), 4, "CIFFDataBlock::Next Element=%ld(%ld) id=%d len=%d (illegal len)", mIndex,
                 mDecHdr->count, e->id, e->len);
        mDecValid = 0;
        return 0;
    }
    mReadPos += GetSize();
    mIndex++;
    return 1;
}
