/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 memcpy=0x08049910 */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceMetaChecksum __asm__("d_09ce4658");
extern const char sPrefix[] __asm__("s_095b7af0");
extern const char sMetafileChecksumKey[] __asm__("s_095b7fdc");
extern const char sChecksumLine[] __asm__("s_095b7fe8");
extern const char sSignatureBegin[] __asm__("s_095b7ffc");
extern const char sSignatureKey[] __asm__("s_095b800c");
extern const char sCommon[] __asm__("s_095b79d4");
extern const char sHexPrefix[] __asm__("s_095b782c");
extern const char sH[] __asm__("s_095b8018");
extern const char sCalculated[] __asm__("s_095b801c");
extern const char s0xH[] __asm__("s_095b8038");

extern "C" void *memcpy(void *destination, const void *source, unsigned size);
int formatText(char *text, const char *format, ...) __asm__("FUN_0804bf58");

static inline int inverted(int value)
{
    return value ^ 1;
}

int CASWDownloadCtrlDataContainer::checkMetaInfoChecksum()
{
    CHBTrace trace(&traceMetaChecksum);
    CSwdlLock lock(&containerMutex);
    char *cache = currentDevices()->cache(deviceIds()->mmiId());
    if (!cache)
        return 0;
    m_signatureStart = 0;
    m_signatureSize = 0;
    m_metaInfoCrc = 0;
    int isValid = metaInfo()->isSet(CSwdlString(sMetafileChecksumKey));
    CSwdlTransfer *transfer = currentDevices()->transfer(deviceIds()->mmiId());
    transfer->start();
    char checksumLine[17];
    char signatureBegin[16];
    char signatureKey[10];
    memcpy(checksumLine, sChecksumLine, 17);
    memcpy(signatureBegin, sSignatureBegin, 16);
    memcpy(signatureKey, sSignatureKey, 10);
    unsigned size = currentDevices()->fileSize(deviceIds()->mmiId());
    unsigned position;
    bool isInSignature = false;
    for (position = 0; position < size; position++) {
        if (isEqualIgnoringCase(cache + position, checksumLine, 16)
            || (isInSignature && isEqualIgnoringCase(cache + position, signatureKey, 9))) {
            skipLine(position, size, cache);
            position--;
        } else if (isEqualIgnoringCase(cache + position, signatureBegin, 15)) {
            m_signatureStart = position;
            m_signatureSize = position;
            isInSignature = true;
            skipLine(position, size, cache);
            position--;
        } else {
            if (isInSignature)
                m_signatureSize = position - m_signatureStart;
            isInSignature = false;
            if (position < size)
                transfer->add(cache[position]);
        }
    }
    if (m_signatureStart == m_signatureSize)
        m_signatureSize = size - m_signatureStart;
    CSwdlString value = metaInfo()->value(CSwdlString(sCommon), CSwdlString(checksumLine));
    if (!isValid && value.length() == 0) {
        currentDevices()->setDownloadError(deviceIds()->mmiId(), 7);
        notifyStarted(0);
        return 0;
    }
    value = value.toLower();
    if (inverted(value.startsWith(CSwdlString(sHexPrefix)))) {
        value = CSwdlString(sHexPrefix) + value;
        if (value.charAt(value.length() - 1) != 'H' && value.charAt(value.length() - 1) != 'h')
            value.append(CSwdlString(sH));
        else
            value = value.toLower();
    }
    trace.info(sCalculated, sPrefix, transfer->checksum());
    char text[20];
    formatText(text, s0xH, transfer->checksum());
    m_metaInfoCrc = transfer->checksum();
    value = withoutLeadingZeros(value);
    if (value.compare(CSwdlString(text), 1) == 0)
        return 1;
    if (!isValid) {
        metaInfo()->clear();
        currentDevices()->setDownloadError(deviceIds()->mmiId(), 6);
        notifyStarted(0);
    }
    return isValid;
}
