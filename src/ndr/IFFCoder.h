#ifndef NDR_IFFCODER_H
#define NDR_IFFCODER_H

#include "CIFFDataBlock.h"

class CIFFEncoder : public CIFFDataBlock {
public:
    CIFFEncoder(void *buf, unsigned long size);
    virtual ~CIFFEncoder();
    int Finish(void **buf, unsigned long *size, unsigned long *sum) __asm__("FUN_0806f1ec");
};

class CIFFDecoder : public CIFFDataBlock {
public:
    CIFFDecoder(void *buf, unsigned long size);
    virtual ~CIFFDecoder();
};

class CCalibEncoder : public CIFFEncoder {
public:
    CCalibEncoder(void *buf, unsigned long size);
    virtual ~CCalibEncoder();
};

class CCalibDecoder : public CIFFDecoder {
public:
    CCalibDecoder(void *buf, unsigned long size);
    virtual ~CCalibDecoder();
};

#endif
