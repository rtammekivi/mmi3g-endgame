/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceStartChecksum __asm__("d_09ce3f44");
extern const CHBTraceInfo traceContinueChecksum __asm__("d_09ce4724");
extern const CHBTraceInfo traceVersions __asm__("d_09ce4400");
extern const CHBTraceInfo traceMetaChecksum __asm__("d_09ce4658");
extern const char sPrefix[] __asm__("s_095b7af0");
extern const char sRecvData[] __asm__("s_095b80bc");
extern const char sText[] __asm__("s_095b7a34");
extern const char sCASWDownloadCtrlDataContainerCpp[] __asm__("s_095b7760");
extern const char sChecksum[] __asm__("s_095b80c8");
extern const char sZ[] __asm__("s_095b80d4");
extern const char sChecksumZ[] __asm__("s_095b80d8");
extern const char sText2[] __asm__("s_095b798c");
extern const char sTagNotFound[] __asm__("s_095b80e4");
extern const char sHexPrefix[] __asm__("s_095b782c");
extern const char sH[] __asm__("s_095b8018");
extern const char s0xH[] __asm__("s_095b8038");
extern const char sChecksumMetainfo[] __asm__("s_095b8100");
extern const char sText3[] __asm__("s_095b7880");
extern const char sApp[] __asm__("s_095b7884");
extern const char sBootloader[] __asm__("s_095b7888");
extern const char sText4[] __asm__("s_095b7878");
extern const char sUnsigned[] __asm__("s_095b7890");

int formatText(char *text, const char *format, ...) __asm__("FUN_0804bf58");
int scanValue(const char *text, const char *format, unsigned *value) __asm__("FUN_0804b4d8");

int CASWDownloadCtrlDataContainer::startChecksum(int handle)
{
    CHBTrace trace(&traceStartChecksum);
    CSwdlLock lock(&containerMutex);
    unsigned id = currentDevices()->idOfHandle(handle);
    unsigned char *cache = (unsigned char *)currentDevices()->cache(id);
    if (!cache)
        return 0;
    CSwdlTransfer *transfer = currentDevices()->transfer(id);
    transfer->start();
    int isStarted;
    int size = currentDevices()->readSize(id);
    if (size <= 0) {
        currentDevices()->setDownloadError(id, 10);
        isStarted = 0;
    } else {
        for (int i = 0; i < size - 16; i += 16) {
            if (i == 128)
                break;
            CSwdlString text;
            (text << CSwdlString(sPrefix) << CSwdlString(sRecvData)).setDecimal(0).setWidth(1);
            for (int j = 0; j < 16; j++)
                text << CSwdlString(sText) << (int)cache[i + j];
            trace.info(text.c_str());
        }
        transfer->add(cache[0]);
        currentDevices()->setChecksumPosition(id, currentDevices()->checksumPosition(id) + 1);
        isStarted = 1;
        m_timers->startChecksum(handle);
    }
    return isStarted;
}

static inline int inverted(int value)
{
    return value ^ 1;
}

int CASWDownloadCtrlDataContainer::continueChecksum(int handle)
{
    CHBTrace trace(&traceContinueChecksum);
    CSwdlLock lock(&containerMutex);
    unsigned id = currentDevices()->idOfHandle(handle);
    char *cache = currentDevices()->cache(id);
    if (!cache)
        hbAssertFailed(2213, sCASWDownloadCtrlDataContainerCpp);
    int isValid = 1;
    CSwdlString key(sChecksum);
    CSwdlString file = currentDevices()->fileName(id);
    if (isTransparentDecompression() && file.endsWith(CSwdlString(sZ)))
        key = CSwdlString(sChecksumZ);
    int block = currentDevices()->blockIndex(id);
    if (block != 0) {
        char text[12];
        formatText(text, sText2, block);
        key.append(CSwdlString(text));
    }
    CSwdlString section = currentDevices()->section(id);
    CSwdlString value = metaInfo()->value(section, key);
    if (value.length() == 0) {
        isValid = 0;
        currentDevices()->setDownloadError(id, 9);
        trace.info(sTagNotFound, sPrefix, key.c_str(), section.c_str());
    } else {
        value = value.toLower();
        if (inverted(value.startsWith(CSwdlString(sHexPrefix)))) {
            value = CSwdlString(sHexPrefix) + value;
            if (value.charAt(value.length() - 1) != 'H' && value.charAt(value.length() - 1) != 'h')
                value.append(CSwdlString(sH));
            else
                value = value.toLower();
        }
        int position = currentDevices()->checksumPosition(id);
        unsigned char *data = (unsigned char *)cache + position;
        CSwdlTransfer *transfer = currentDevices()->transfer(id);
        int size = currentDevices()->readSize(id);
        for (; position < size; data++, position++) {
            transfer->add(*data);
            if ((position & 0xffff) == 0) {
                position++;
                break;
            }
        }
        currentDevices()->setChecksumPosition(id, position);
        if (position < size) {
            m_timers->startChecksum(handle);
        } else {
            char text[20];
            formatText(text, s0xH, transfer->checksum());
            value = withoutLeadingZeros(value);
            trace.info(sChecksumMetainfo, sPrefix, text, value.c_str());
            isValid = value.compare(CSwdlString(text), 1) == 0;
            if (!isValid)
                currentDevices()->setDownloadError(id, 11);
            m_timers->stopChecksum(handle);
        }
    }
    return isValid;
}

int CASWDownloadCtrlDataContainer::isVersionInRange(const CSwdlString &range)
{
    CHBTrace trace(&traceVersions);
    CSwdlLock lock(&containerMutex);
    int separator = range.find(CSwdlString(sText3), 0);
    if (separator == -1)
        return 0;
    CSwdlString kind = range.substr(0, separator - 1);
    kind = kind.trimmed();
    if ((kind.compare(CSwdlString(sApp), 1) != 0 || kind.compare(CSwdlString(sBootloader), 1) != 0) != 0)
        return 0;
    int isBootloader = kind.compare(CSwdlString(sBootloader), 1) == 0;
    CSwdlString versions = range.substr(separator + 1);
    versions = versions.trimmed();
    separator = versions.find(CSwdlString(sText4), 0);
    if (separator == -1)
        return 0;
    CSwdlString first = versions.substr(0, separator - 1);
    first = first.trimmed();
    CSwdlString last = versions.substr(separator + 1);
    last = last.trimmed();
    if (first.isEmpty()) {
        if (last.isEmpty())
            return 0;
        unsigned maximum = 0;
        scanValue(last.c_str(), sUnsigned, &maximum);
        if (isBootloader)
            return installedVersion() <= maximum;
        return availableVersion() <= maximum;
    }
    if (last.isEmpty()) {
        unsigned minimum = 0;
        scanValue(last.c_str(), sUnsigned, &minimum);
        if (isBootloader)
            return minimum <= installedVersion();
        return minimum <= availableVersion();
    }
    unsigned minimum = 0;
    scanValue(first.c_str(), sUnsigned, &minimum);
    unsigned maximum = 0;
    scanValue(last.c_str(), sUnsigned, &maximum);
    if (isBootloader)
        return minimum <= installedVersion() && installedVersion() <= maximum;
    return minimum <= availableVersion() && availableVersion() <= maximum;
}
