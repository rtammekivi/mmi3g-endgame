/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _ZN6CCrc32C1Ei=0x08c7cd80 _ZN6CCrc32D1Ev=0x08c7cdc0 _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN18CSwdlProgressEventC1Ehais=0x086ddb28 _ZN18CSwdlProgressEventD1Ev=0x086ddb7c */
#include "CHBTrace.h"

typedef __SIZE_TYPE__ size_t;
void *operator new[](size_t size);
extern const CHBTraceInfo s_executeTrace __asm__("d_09cf58fc");
extern const CHBTraceInfo s_signatureTrace __asm__("d_09cf58cc");
extern const CHBTraceInfo s_eraseTrace __asm__("d_09cf58f0");
extern const char s_execute[] __asm__("s_095cf0d8");
extern const char s_unknownType[] __asm__("s_095cf128");
extern const char s_signature[] __asm__("s_095cee08");
extern const char s_writeFailed[] __asm__("s_095cee4c");
extern const char s_readFailed[] __asm__("s_095cee80");
extern const char s_compareFailed[] __asm__("s_095ceeb4");
extern const char s_wroteSignature[] __asm__("s_095cef0c");
extern const CHBTraceInfo s_programTrace __asm__("d_09cf58e4");
extern const char s_programFlash[] __asm__("s_095cf050");
extern const char s_eraseFlash[] __asm__("s_095cf098");

struct CSwdlFlash {
    int control(int command, unsigned address, unsigned size, void *data) __asm__("FUN_086ded08");
    unsigned sectorSize() __asm__("FUN_086de1e4");
    int m_0[3];
};

struct CSwdlEventTarget {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void send();
};

class CSwdlProgressEvent {
public:
    CSwdlProgressEvent(unsigned char device, signed char percent, int, short);
    ~CSwdlProgressEvent();
    CSwdlEventTarget *target() __asm__("FUN_086eb8a4");
    int m_0[2];
};

struct CSwdlChecksums {
    unsigned &at(int index) __asm__("FUN_0806baf8");
    int count() const { return m_count; }
    int m_count;
};

extern const CHBTraceInfo s_verifyTrace __asm__("d_09cf58d8");
extern const char s_verifyFlash[] __asm__("s_095cef90");
extern const char s_verifyReadFailed[] __asm__("s_095cefe8");
extern const char s_verified[] __asm__("s_095cf014");
extern const char s_verifyFailed[] __asm__("s_095cf040");
extern const unsigned s_initialCrcs[] __asm__("d_09a5a024");

class CCrc32 {
public:
    CCrc32(int type);
    ~CCrc32();
    void reset() { m_crc = s_initialCrcs[m_type]; }
    int m_0;
    int m_type;
    unsigned m_crc;
};

void addCrc32(const unsigned char *data, int size, CCrc32 *crc) __asm__("FUN_086eb484");

struct CSwdlFlashWorker {
    int execute() __asm__("FUN_086ebe24");
    int writeSignature() __asm__("FUN_086eb35c");
    void eraseFlash() __asm__("FUN_086ebcc4");
    void writeFlash() __asm__("FUN_086ebb58");
    void checkFlash() __asm__("FUN_086eb8dc");
    int isSignatureNeeded() __asm__("FUN_086eb2e8");
    unsigned sectorsOf(unsigned size) __asm__("FUN_086eb300");
    void finish(int result) __asm__("FUN_086eb514");

    int m_0[17];
    short m_device;
    int m_48[4];
    CSwdlFlash m_flash;
    int m_type;
    unsigned m_address;
    unsigned m_size;
    char *m_data;
    unsigned m_signature;
    CSwdlChecksums m_checksums;
    int m_7c[3];
    int m_isStopped;
    unsigned m_done;
    unsigned m_remaining;
    unsigned char *m_buffer;
};

int CSwdlFlashWorker::execute()
{
    CHBTrace trace(&s_executeTrace);
    if (!m_isStopped) {
        if (trace.isEnabled(64))
            trace.debug(s_execute, m_type, m_address, m_size, m_data, m_checksums.count());
        if (m_type == 0) {
            if (!m_done)
                m_remaining = m_size;
            eraseFlash();
        } else if (m_type == 1) {
            if (!m_done)
                m_remaining = m_size;
            writeFlash();
        } else if (m_type == 2) {
            if (isSignatureNeeded()) {
                if (!writeSignature())
                    finish(8708);
                else
                    finish(0xffff);
            } else {
                if (!m_done)
                    m_remaining = m_size;
                checkFlash();
            }
        } else {
            trace.error(s_unknownType, m_type);
        }
    }
    return 10;
}

int CSwdlFlashWorker::writeSignature()
{
    CHBTrace trace(&s_signatureTrace);
    trace.info(s_signature, m_address, m_signature);
    if (m_flash.control(12, m_address, 4, &m_signature)) {
        trace.error(s_writeFailed);
        return 0;
    }
    if (!m_buffer)
        m_buffer = new unsigned char[4];
    if (m_flash.control(10, m_address, 4, m_buffer)) {
        trace.info(s_readFailed);
        return 0;
    }
    unsigned signature = m_buffer[3] << 24 | m_buffer[2] << 16 | m_buffer[1] << 8 | m_buffer[0];
    if (signature != m_signature) {
        trace.info(s_compareFailed, m_signature, signature);
        return 0;
    }
    trace.info(s_wroteSignature, m_address);
    return 1;
}

void CSwdlFlashWorker::eraseFlash()
{
    CHBTrace trace(&s_eraseTrace);
    unsigned percent = m_done * 100 / sectorsOf(m_size);
    {
        CSwdlProgressEvent event(m_device, percent, 0, 0);
        event.target()->send();
    }
    unsigned address = m_address + m_done * m_flash.sectorSize();
    unsigned sectors = sectorsOf(m_remaining) ? 1 : sectorsOf(m_remaining);
    trace.info(s_eraseFlash, address, sectors);
    if (m_flash.control(14, address, sectors, 0)) {
        trace.error(s_eraseFlash, address, sectors);
        finish(8705);
    }
    if (m_remaining <= sectors * m_flash.sectorSize()) {
        m_done = 0;
        finish(0xffff);
    } else {
        m_remaining -= sectors * m_flash.sectorSize();
        m_done += sectors;
    }
}

void CSwdlFlashWorker::writeFlash()
{
    CHBTrace trace(&s_programTrace);
    unsigned percent = m_done * m_flash.sectorSize() * 100 / m_size;
    {
        CSwdlProgressEvent event(m_device, percent, 0, 0);
        event.target()->send();
    }
    unsigned address = m_address + m_done * m_flash.sectorSize();
    unsigned size = m_remaining > 0x80000 ? 0x80000 : m_remaining;
    unsigned offset = m_size - m_remaining;
    trace.info(s_programFlash, address, size, m_data + offset);
    if (m_flash.control(12, address, size, m_data + offset)) {
        trace.error(s_programFlash, address, size, m_data + offset);
        finish(8706);
    }
    if (m_remaining <= size) {
        m_done = 0;
        finish(0xffff);
    } else {
        m_remaining -= size;
        m_done += size / m_flash.sectorSize();
    }
}

void CSwdlFlashWorker::checkFlash()
{
    CHBTrace trace(&s_verifyTrace);
    unsigned address = m_address + m_done * m_flash.sectorSize();
    unsigned size = m_remaining > 0x80000 ? 0x80000 : m_remaining;
    unsigned percent = (m_size - m_remaining) * 100 / m_size;
    {
        CSwdlProgressEvent event(m_device, percent, 0, 0);
        event.target()->send();
    }
    if (trace.isEnabled(64)) {
        do {
            trace.debug(s_verifyFlash, address, size, m_signature, m_checksums.count());
        } while (0);
    }
    if (!m_buffer)
        m_buffer = new unsigned char[0x80000];
    if (m_flash.control(10, address, size, m_buffer)) {
        trace.error(s_verifyReadFailed);
        finish(8980);
        return;
    }
    CCrc32 crc(1);
    int skipped = 0;
    if (!m_done) {
        skipped = 4;
        crc.reset();
        addCrc32((unsigned char *)&m_signature, 4, &crc);
    }
    addCrc32(m_buffer + skipped, size - skipped, &crc);
    int block = m_done / (0x80000 / m_flash.sectorSize());
    if (trace.isEnabled(64)) {
        unsigned sum = crc.m_crc;
        const unsigned &expected = m_checksums.at(block);
        do {
            trace.debug(s_verified, sum, expected, block, size);
        } while (0);
    }
    if (block + 1 > m_checksums.count() || m_checksums.at(block) != crc.m_crc) {
        trace.error(s_verifyFailed);
        finish(8962);
        return;
    }
    m_remaining -= size;
    m_done += 0x80000 / m_flash.sectorSize();
    if (!m_remaining) {
        if (!writeSignature())
            finish(8708);
        else
            finish(0xffff);
    }
}
