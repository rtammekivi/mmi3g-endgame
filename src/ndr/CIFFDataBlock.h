#ifndef NDR_CIFFDATABLOCK_H
#define NDR_CIFFDATABLOCK_H

struct IFFHeader {
    unsigned long checksum;
    long version;
    long hdrSize;
    long count;
    unsigned long size;
};

struct IFFElement {
    unsigned short id;
    unsigned short len;
};

unsigned long iffChecksum(const void *p, unsigned long n, int swap) __asm__("FUN_0807a0b8");

class CIFFDataBlock {
public:
    CIFFDataBlock();
    virtual ~CIFFDataBlock();
    int CreateForCoding(void *buf, unsigned long size) __asm__("FUN_08079efc");
    unsigned short GetId() __asm__("FUN_08079f3e");
    unsigned short GetLen() __asm__("FUN_08079f5e");
    void *GetData() __asm__("FUN_08079f80");
    int IsValid() __asm__("FUN_08079fa0");
    unsigned short GetSize()
    {
        return mCur != 0 ? mCur->len + 4 : 4;
    }
    unsigned long GetULong() __asm__("FUN_08079fb8");
    float GetFloat() __asm__("FUN_0807a054");
    int FinishCoding(void **buf, unsigned long *size, unsigned long *sum) __asm__("FUN_0807a16c");
    int CreateForDecoding(void *buf, unsigned long size) __asm__("FUN_0807a1e0");
    int Next() __asm__("FUN_0807a2b0");
    int Add(unsigned short id, int len, const void *data) __asm__("FUN_0807a38c");

    IFFHeader *mDecHdr;
    IFFHeader *mCodeHdr;
    char *mDecBuf;
    char *mCodeBuf;
    unsigned long mSize;
    unsigned long mReadPos;
    unsigned long mWritePos;
    int mCodeValid;
    int mDecValid;
    int mIndex;
    IFFElement *mCur;
};

#endif
