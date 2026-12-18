/* asmtree-syms: _ZN13CIFFDataBlockC2Ev=0x08079ecc _ZN13CIFFDataBlockD2Ev=0x0807a03c _ZTV11CIFFEncoder=0x08094144 _ZN11CIFFEncoderC2EPvm=0x0806f1ac _ZN11CIFFEncoderD2Ev=0x0806f240 _ZN11CIFFEncoderD1Ev=0x0806f260 _ZN11CIFFEncoderD0Ev=0x0806f280 _ZTV11CIFFDecoder=0x08094164 _ZN11CIFFDecoderC2EPvm=0x0806f200 _ZN11CIFFDecoderD2Ev=0x0806f2d0 _ZN11CIFFDecoderD1Ev=0x0806f2f0 _ZN11CIFFDecoderD0Ev=0x0806f310 _ZTV13CCalibEncoder=0x08094134 _ZN13CCalibEncoderC1EPvm=0x0806f2ac _ZN13CCalibEncoderD1Ev=0x08070764 _ZN13CCalibEncoderD0Ev=0x08070784 _ZTV13CCalibDecoder=0x08094154 _ZN13CCalibDecoderC1EPvm=0x0806f33c _ZN13CCalibDecoderD1Ev=0x08070490 _ZN13CCalibDecoderD0Ev=0x08070738 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include "IFFCoder.h"

CIFFEncoder::CIFFEncoder(void *buf, unsigned long size)
{
    CreateForCoding(buf, size);
}

int CIFFEncoder::Finish(void **buf, unsigned long *size, unsigned long *sum)
{
    return FinishCoding(buf, size, sum);
}

CIFFDecoder::CIFFDecoder(void *buf, unsigned long size)
{
    CreateForDecoding(buf, size);
}

CIFFEncoder::~CIFFEncoder()
{
}

CIFFDecoder::~CIFFDecoder()
{
}

CCalibEncoder::CCalibEncoder(void *buf, unsigned long size) : CIFFEncoder(buf, size)
{
}

CCalibDecoder::CCalibDecoder(void *buf, unsigned long size) : CIFFDecoder(buf, size)
{
}

CCalibDecoder::~CCalibDecoder()
{
}

CCalibEncoder::~CCalibEncoder()
{
}
