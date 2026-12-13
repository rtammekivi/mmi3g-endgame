#include "../navutil.h"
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

int CIFFDataBlock::CreateForDecoding(void *buf, unsigned long size)
{
    mDecValid = 0;
    if (size < 20) {
        senTrace(senTraceObj, 3, "CIFFDataBlock::CreateForDecoding: illegal buffer size");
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
        senTrace(senTraceObj, 3, "CIFFDataBlock::CreateForDecoding: illegal Header");
        return 0;
    }
    if (iffChecksum((char *)buf + 4, ((IFFHeader *)buf)->size - 4, 0) != mDecHdr->checksum) {
        mDecValid = 0;
        senTrace(senTraceObj, 3, "CIFFDataBlock::CreateForDecoding: illegal Checksum");
        return 0;
    }
    senTrace(senTraceObj, 2, "CIFFDataBlock::CreateForDecoding: %ld Elements (%ld bytes total size)", mDecHdr->count,
             mDecHdr->size);
    return 1;
}

int CIFFDataBlock::Next()
{
    mCur = 0;
    if (mDecBuf == 0 || mDecValid == 0 || mIndex >= mDecHdr->count)
        return 0;
    IFFElement *e = (IFFElement *)(mDecBuf + mReadPos);
    unsigned long a = (unsigned long)e & 1;
    if (a != 0) {
        senTrace(senTraceObj, 3, "CIFFDataBlock::Next: Alignment correction");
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
        senTrace(senTraceObj, 4, "CIFFDataBlock::Next Element=%ld(%ld) id=%d len=%d (illegal len)", mIndex,
                 mDecHdr->count, e->id, e->len);
        mDecValid = 0;
        return 0;
    }
    mReadPos += GetSize();
    mIndex++;
    return 1;
}
