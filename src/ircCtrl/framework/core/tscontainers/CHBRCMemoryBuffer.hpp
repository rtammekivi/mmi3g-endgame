#ifndef CHBRCMEMORYBUFFER_HPP
#define CHBRCMEMORYBUFFER_HPP

#include "framework/core/base/HBTypes.h"

class CHBRCMemoryBuffer
{
public:
    union Align
    {
        bool boolean;
        char character;
        unsigned char uchar;
        signed char schar;
        short unsigned int ushort;
        short int sshort;
        unsigned int uint;
        int sint;
        long unsigned int ulong;
        long int slong;
        float fl;
        double dbl;
        long double ldbl;
        wchar_t wchar;
    };
    struct RCMemBuffer
    {
        UInt32 refCnt;
        UInt32 size;
        void* pMem;
    };
    struct AllocationType
    {
        RCMemBuffer memBuffer;
        Align alignment[1];
    };
private:
    RCMemBuffer* mpRCBuffer;
    static RCMemBuffer sNullBuffer;
public:
    CHBRCMemoryBuffer();
    CHBRCMemoryBuffer(UInt32);
    CHBRCMemoryBuffer(CHBRCMemoryBuffer const&);
    ~CHBRCMemoryBuffer();
    CHBRCMemoryBuffer& operator=(CHBRCMemoryBuffer const&);
    void const* getBuffer() const;
    void* getBuffer();
    UInt32 getSize() const;
    bool isShared() const;
    bool operator==(CHBRCMemoryBuffer const&) const;
    bool operator!=(CHBRCMemoryBuffer const&) const;
private:
    void removeRef();
    void addRef();
};

inline bool CHBRCMemoryBuffer::isShared() const
{
    return mpRCBuffer->refCnt > 1;
}

inline UInt32 CHBRCMemoryBuffer::getSize() const
{
    return mpRCBuffer->size;
}

inline void const* CHBRCMemoryBuffer::getBuffer() const
{
    return mpRCBuffer->pMem;
}

inline void* CHBRCMemoryBuffer::getBuffer()
{
    return mpRCBuffer->pMem;
}

#endif
