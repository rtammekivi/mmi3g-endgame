/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN10CSwdlFlashC1Ev=0x086de010 _ZN10CSwdlFlashD1Ev=0x086de0a0 strlen=0x0804cc08 strncmp=0x0804b44c memcpy=0x08049910 */
#include "CASWDLString.h"
#include "CHBTrace.h"

extern "C" {
unsigned strlen(const char *text);
int strncmp(const char *a, const char *b, unsigned size);
void *memcpy(void *to, const void *from, unsigned size);
}

extern const CHBTraceInfo s_fpgaTrace __asm__("d_09ce5564");
extern const char s_headerFailed[] __asm__("s_095c9fb8");
extern const char s_headerWrong[] __asm__("s_095c9fd4");
extern const char s_dataMark[] __asm__("s_095c9fb0");
extern const char s_revisionMark[] __asm__("s_095ca004");
extern const char s_noOffset[] __asm__("s_095ca00c");
extern const char s_infoFailed[] __asm__("s_095ca028");
extern const CHBTraceInfo s_iocTrace __asm__("d_09ce5558");
extern const char s_signatureFailed[] __asm__("s_095c9ef8");
extern const char s_signatureWrong[] __asm__("s_095c9f14");
extern const char s_infoFieldFailed[] __asm__("s_095c9f34");
extern const char s_infoVersion[] __asm__("s_095c9f60");
extern const char s_typeFailed[] __asm__("s_095c9f74");
extern const char s_typeVersion[] __asm__("s_095c9f90");
extern const CHBTraceInfo s_sizeTrace __asm__("d_09ce551c");
extern const char s_hbcifs[] __asm__("s_095ca040");
extern const char s_imagefs[] __asm__("s_095ca048");
extern const char s_noSize[] __asm__("s_095ca050");

class CSwdlFlash {
public:
    CSwdlFlash();
    ~CSwdlFlash();
    int control(int command, unsigned address, unsigned size, void *data) __asm__("FUN_086ded08");
    int m_0[2];
};

unsigned findMark(unsigned address, const CASWDLString &first, const CASWDLString &second) __asm__("FUN_086d1ce4");
unsigned parseFpgaVersion(const char *info) __asm__("FUN_086d2268");
unsigned fpgaVersion(unsigned address) __asm__("FUN_086d22f4");
unsigned iocVersion(unsigned address) __asm__("FUN_086d2078");
unsigned imageSize(unsigned address) __asm__("FUN_086d2494");

unsigned fpgaVersion(unsigned address)
{
    CHBTrace trace(&s_fpgaTrace);
    char header[4];
    CSwdlFlash flash;
    if (flash.control(10, address, sizeof(header), header)) {
        trace.info(s_headerFailed);
        return 0;
    }
    if (header[0] != '.' || header[1] != 'H' || header[2] != 'D' || header[3] != 'G') {
        do {
            trace.info(s_headerWrong, (unsigned char)header[3], (unsigned char)header[2], (unsigned char)header[1], (unsigned char)header[0]);
        } while (0);
        return 0;
    }
    unsigned offset = findMark(address, CASWDLString(s_revisionMark), CASWDLString(s_dataMark));
    if (!offset) {
        trace.info(s_noOffset);
        return 0;
    }
    char info[260];
    if (flash.control(10, offset, 256, info)) {
        trace.info(s_infoFailed);
        return 0;
    }
    return parseFpgaVersion(info);
}


struct CStartupHeader {
    int m_0[9];
    unsigned m_storedSize;
    int m_28[54];
};

struct CHbcifsHeader {
    int m_0[3];
    unsigned m_size;
    int m_10[12];
};

struct CImagefsHeader {
    int m_0[2];
    unsigned m_size;
    int m_c[20];
};

unsigned imageSize(unsigned address)
{
    CHBTrace trace(&s_sizeTrace);
    unsigned char data[257];
    CSwdlFlash flash;
    if (!flash.control(10, address, sizeof(data), data)) {
        if ((data[0] | data[1] << 8 | data[2] << 16 | data[3] << 24) == 0xff7eeb) {
            CStartupHeader header;
            memcpy(&header, data, sizeof(header));
            return header.m_storedSize;
        }
        if (strncmp((const char *)data, s_hbcifs, strlen(s_hbcifs)) == 0) {
            CHbcifsHeader header;
            memcpy(&header, data, sizeof(header));
            return header.m_size + sizeof(header);
        }
        if (strncmp((const char *)data, s_imagefs, strlen(s_imagefs)) == 0) {
            CImagefsHeader header;
            memcpy(&header, data, sizeof(header));
            return header.m_size;
        }
        trace.error(s_noSize, data[0], data[1], data[2], data[3], data[4], data[5], data[6], data[7]);
    }
    return 0;
}

struct CIocInfo {
    unsigned m_magic;
    unsigned m_version;
};

unsigned iocVersion(unsigned address)
{
    CHBTrace trace(&s_iocTrace);
    char signature[4];
    CSwdlFlash flash;
    if (flash.control(10, address, sizeof(signature), signature)) {
        trace.info(s_signatureFailed, address);
        return 0;
    }
    if (signature[0] != (char)0xeb || signature[1] != 0x7e || signature[2] != (char)0xff || signature[3] != 0) {
        do {
            trace.info(s_signatureWrong, (unsigned char)signature[0], (unsigned char)signature[1], (unsigned char)signature[2], (unsigned char)signature[3]);
        } while (0);
        return 0;
    }
    unsigned char version[4];
    CIocInfo info;
    if (flash.control(10, address + 64, sizeof(info), &info)) {
        trace.info(s_infoFieldFailed);
        return 0;
    }
    if (info.m_magic == 0x88000) {
        trace.info(s_infoVersion, info.m_version & 0xfffffff);
        return info.m_version & 0xfffffff;
    }
    if (flash.control(10, address + 52, sizeof(version), version)) {
        trace.info(s_typeFailed);
        return 0;
    }
    do {
        trace.info(s_typeVersion, version[0], version[1], version[2], version[3]);
    } while (0);
    return (version[3] & 15) << 24 | version[2] << 16 | version[1] << 8 | version[0];
}
