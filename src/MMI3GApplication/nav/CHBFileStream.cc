/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZTV13CHBFileStream=0x09578378 _ZN11CHBIOStreamC2Ev=0x08095a50 _ZN11CHBIOStreamD2Ev=0x08095a84 _ZN13CHBFileStreamC1ERK9CHBStringNS_4ModeE=0x085a1a7c _ZN13CHBFileStreamD1Ev=0x085a1c4c _ZN13CHBFileStreamD0Ev=0x085a1b90 _ZdlPv=0x0807e414 */
#include "CHBFileStream.h"

extern const char sReadText[] __asm__("s_095783c4");
extern const char sReadBinary[] __asm__("s_095783c8");
extern const char sWriteText[] __asm__("s_095783cc");
extern const char sWriteBinary[] __asm__("s_095783d0");
extern const char sAppend[] __asm__("s_095783d4");

CHBFile *hbFileOpen(const char *name, const char *mode) __asm__("FUN_0804b778");
CHBFile *hbFileReopen(const char *name, const char *mode, CHBFile *file) __asm__("FUN_0804c754");
int hbFileClose(CHBFile *file) __asm__("FUN_0804b98c");
int hbFileError(CHBFile *file) __asm__("FUN_0804ae10");
int hbFileEnd(CHBFile *file) __asm__("FUN_08049be8");
void hbFileRewind(CHBFile *file) __asm__("FUN_0804c700");
unsigned hbFileRead(void *data, unsigned size, unsigned count, CHBFile *file) __asm__("FUN_0804b5d4");

int CHBFileStream::isOpen() const
{
    return m_file && !hbFileError(m_file) && !hbFileEnd(m_file) && m_checksumValid;
}

int CHBFileStream::readBytes(void *data, unsigned size)
{
    int count = 0;
    if (data && canTransfer(size)) {
        count = hbFileRead(data, 1, size, m_file);
        m_readBytes += count;
    }
    return count;
}

unsigned CHBFileStream::computeChecksum()
{
    if (m_file)
        hbFileRewind(m_file);
    unsigned checksum;
    *this >> checksum;
    checksum = 5381;
    if (m_file) {
        while (!hbFileEnd(m_file)) {
            unsigned value;
            *this >> value;
            checksum = (checksum << 5) + checksum + value;
        }
    }
    if (m_file)
        hbFileRewind(m_file);
    return checksum;
}

CHBFileStream::CHBFileStream(const CHBString &name, Mode mode)
    : m_file(0), m_readBytes(0), m_writtenBytes(0), m_checksumValid(1), m_name(name), m_mode(mode)
{
    CHBString modeText;
    switch (m_mode) {
    case READ_TEXT:
        modeText = sReadText;
        break;
    case READ_BINARY:
        modeText = sReadBinary;
        break;
    case WRITE_TEXT:
        modeText = sWriteText;
        break;
    case WRITE_BINARY:
        modeText = sWriteBinary;
        break;
    default:
        modeText = sReadText;
        break;
    }
    m_file = hbFileOpen(m_name.c_str(), modeText.c_str());
    if (m_file) {
        if (m_mode == WRITE_TEXT || m_mode == WRITE_BINARY) {
            *this << 0u;
            m_writtenBytes = 0;
        } else {
            verifyChecksum();
        }
    }
}

CHBFileStream::~CHBFileStream()
{
    if (m_mode == WRITE_TEXT || m_mode == WRITE_BINARY) {
        if (m_file) {
            hbFileReopen(m_name.c_str(), sAppend, m_file);
            if (m_file) {
                *this << computeChecksum();
                hbFileClose(m_file);
            }
        }
    } else if (m_file) {
        hbFileClose(m_file);
    }
}
