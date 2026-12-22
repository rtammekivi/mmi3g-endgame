/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringD1Ev=0x08609ae0 _ZN7CSWLockC1EPv=0x086eb0e4 _ZN7CSWLockD1Ev=0x086eb108 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainer.h"
#include "CSWLock.h"

class CSWFileReader {
public:
    CSWFileReader();
    ~CSWFileReader();
    bool open(const CSWString &path, int mode, bool binary) __asm__("FUN_086e6970");
    bool read(unsigned char &value) __asm__("FUN_086e6920");

private:
    int m_0[50];
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
CSWString upperCase(const CSWString &text) __asm__("FUN_086e353c");
CSWString middle(const CSWString &text, int start, int end) __asm__("FUN_08609bb0");
int appendNumber(CSWString &text, unsigned number) __asm__("FUN_086e3a00");
bool checkSignature(const CHBString &data, CSWKeyList *signature, unsigned short crc, int size, int *error) __asm__("FUN_0869f570");

extern const CHBTraceInfo s_traceRegion __asm__("d_09ce4640");
extern const CHBTraceInfo s_traceVariant __asm__("d_09ce464c");
extern const CHBTraceInfo s_traceMetaInfo __asm__("d_09ce4670");
extern const CHBTraceInfo s_traceDataRead __asm__("d_09ce473c");
extern const char s_file[] __asm__("s_095b7760");
extern const char s_class[] __asm__("s_095b7af0");
extern const char s_skipCheckRegion[] __asm__("s_095b8c48");
extern const char s_skipCheckVariant[] __asm__("s_095b8d18");
extern const char s_regionFile[] __asm__("s_095b8c58");
extern const char s_noRegion[] __asm__("s_095b8c7c");
extern const char s_readRegion[] __asm__("s_095b8cac");
extern const char s_unknown[] __asm__("s_095b79c0");
extern const char s_unknownRegion[] __asm__("s_095b8ccc");
extern const char s_region[] __asm__("s_095b8cdc");
extern const char s_variant[] __asm__("s_095b8d38");
extern const char s_common[] __asm__("s_095b79d4");
extern const char s_foundRegion[] __asm__("s_095b8ce4");
extern const char s_foundVariant[] __asm__("s_095b8d40");
extern const char s_regionNotFound[] __asm__("s_095b8cfc");
extern const char s_signature[] __asm__("s_095b800c");
extern const char s_audiSignature[] __asm__("s_095b8ec0");
extern const char s_hex[] __asm__("s_095b8228");
extern const char s_processMetaInfo[] __asm__("s_095b8ed0");
extern const char s_noBuffer[] __asm__("s_095b8ee8");
extern const char s_parseError[] __asm__("s_095b8f14");
extern const char s_userDefined[] __asm__("s_095b8f30");
extern const char s_wrongMode[] __asm__("s_095b8f4c");
extern const char s_wrongHandle[] __asm__("s_095b8f68");
extern const char s_bytesValid[] __asm__("s_095b8f80");
extern const char s_blockCounter[] __asm__("s_095b8fa0");
extern const char s_variantNotFound[] __asm__("s_095b8d54");

bool CASWDownloadCtrlDataContainer::checkRegion()
{
    CHBTrace trace(&s_traceRegion);
    CSWLock lock(g_swdlSection);
    if (notifier()->isCheckDisabled() || iniFile()->isSet(CSWString(s_skipCheckRegion)))
        return true;
    if (downloadMode() > 1)
        return true;
    if (!notifier()->region()) {
        CSWFileReader file;
        unsigned char region = 0;
        bool failed = !file.open(CSWString(s_regionFile), 0, true) || !file.read(region);
        if (failed) {
            hbAssertFailed(3259, s_file);
            trace.info(s_noRegion);
            return true;
        }
        trace.info(s_readRegion, region);
        notifier()->setRegion(region);
    }
    CSWString current = region();
    current = upperCase(current);
    if (current == s_unknown) {
        controller()->setState(deviceInfo()->device(), 32);
        reportMetaInfo(false);
        trace.info(s_unknownRegion);
        return false;
    }
    m_regions.removeAll();
    m_regions.shrink();
    unsigned char index = 1;
    CSWString name;
    do {
        CSWString key(s_region);
        if (index > 1)
            key << index;
        index++;
        name = iniFile()->value(CSWString(s_common), key);
        if (name.length()) {
            name = upperCase(name);
            m_regions.append(name);
            trace.info(s_foundRegion, name.c_str());
        }
    } while (name.length());
    if (m_regions.find(current) == -1) {
        controller()->setState(deviceInfo()->device(), 33);
        reportMetaInfo(false);
        trace.info(s_regionNotFound, current.c_str());
        return false;
    }
    return true;
}

bool CASWDownloadCtrlDataContainer::checkVariant()
{
    CHBTrace trace(&s_traceVariant);
    CSWLock lock(g_swdlSection);
    if (notifier()->isCheckDisabled() || iniFile()->isSet(CSWString(s_skipCheckVariant)))
        return true;
    if (downloadMode() > 1)
        return true;
    m_variants.removeAll();
    m_variants.shrink();
    unsigned char index = 1;
    CSWString name;
    do {
        CSWString key(s_variant);
        if (index > 1)
            key << index;
        index++;
        name = iniFile()->value(CSWString(s_common), key);
        if (name.length()) {
            name = upperCase(name);
            m_variants.append(name);
            trace.info(s_foundVariant, name.c_str());
        }
    } while (name.length());
    CSWString current = variant();
    if (m_variants.find(current) == -1) {
        controller()->setState(deviceInfo()->device(), 31);
        reportMetaInfo(false);
        trace.info(s_variantNotFound, current.c_str());
        return false;
    }
    return true;
}

void CASWDownloadCtrlDataContainer::readSignature()
{
    CSWLock lock(g_swdlSection);
    m_signature.clear();
    for (unsigned part = 0; part < 8; part++) {
        CSWString key(s_signature);
        appendNumber(key, part + 1);
        CSWString value = iniFile()->value(CSWString(s_audiSignature), key);
        if (value.length() != 32) {
            setSignatureValid(false);
            return;
        }
        for (int i = 0; i < 16; i++) {
            int number = 0;
            scanText(middle(value, 2 * i, 2 * i + 2).c_str(), s_hex, &number);
            m_signature.append(number);
        }
    }
    int error = 0;
    setSignatureValid(checkSignature(m_512.str(), &m_signature, m_524, m_528, &error));
}

void CASWDownloadCtrlDataContainer::processMetaInfo()
{
    CHBTrace trace(&s_traceMetaInfo);
    CSWLock lock(g_swdlSection);
    trace.info(s_processMetaInfo, s_class);
    int buffer = controller()->metaInfo(deviceInfo()->device());
    if (!buffer) {
        controller()->setState(deviceInfo()->device(), 2);
        trace.info(s_noBuffer, s_class);
        reportMetaInfo(false);
        return;
    }
    if (iniFile()->parse(buffer, controller()->metaInfoSize(deviceInfo()->device()), &m_errorLine)) {
        controller()->setState(deviceInfo()->device(), 2);
        trace.info(s_parseError, s_class, m_errorLine);
        reportMetaInfo(false);
        return;
    }
    if (!checkRelease() || !checkVariant() || !checkRegion())
        return;
    readSignature();
    m_userDefinedMode = m_userDefinedMode || iniFile()->isSet(CSWString(s_userDefined));
    updateSelection(false);
    controller()->setState(deviceInfo()->device(), 1);
    reportMetaInfo(true);
}

void CASWDownloadCtrlDataContainer::onDataRead(int handle, int bytes, int request)
{
    CHBTrace trace(&s_traceDataRead);
    CSWLock lock(g_swdlSection);
    if (m_1036)
        return;
    int device = deviceOf(request);
    if (controller()->mode(device) != 4) {
        trace.info(s_wrongMode, s_class);
        return;
    }
    CSWDownloadFile *file = controller()->file(device);
    if (!file)
        hbAssertFailed(1685, s_file);
    if (file->m_handle != handle) {
        trace.info(s_wrongHandle, s_class);
        return;
    }
    controller()->setValidBytes(device, bytes);
    trace.info(s_bytesValid, s_class, device, bytes);
    controller()->setStep(device, 3);
    int phase = controller()->phase(device);
    if (phase == 1) {
        int current = deviceInfo()->device();
        m_files->open(file->m_handle);
        setHandle(controller()->fileHandle(current));
        selectDevice(current);
        controller()->prepareDevice(current);
        controller()->startDevice(current);
        controller()->setStep(device, 1);
        processMetaInfo();
    } else if (phase == 3) {
        int counter = controller()->blockCount(device);
        unsigned size = controller()->blockSize(device);
        if (isStreaming()) {
            trace.info(s_blockCounter, s_class, counter, size >> 19);
            CSWDownloadBlock *block = controller()->block(device, 1);
            controller()->setBlockCount(device, block->m_size >> 19);
        } else {
            trace.info(s_blockCounter, s_class, counter, size >> 19);
            controller()->setBlockCount(device, size >> 19);
        }
        controller()->setPending(device, 0);
        requestNextBlock(request);
    } else if (phase == 2) {
        controller()->setPending(device, 0);
        requestNextBlock(request);
    }
}
