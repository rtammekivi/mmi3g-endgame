/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN12CHBErrorDataC1Ei=0x08c7aa24 _ZN12CHBErrorDataC1Ev=0x08c7aa10 _ZN12CHBErrorDataD1Ev=0x08c7aa60 _ZN13CSWDeviceListC1Eii=0x0860f394 _ZN13CSWDeviceListD1Ev=0x0860caa4 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN13CSWFileWriterC1Ev=0x086e4808 _ZN13CSWFileWriterD1Ev=0x086e5bfc _ZN18CHBDiagnosisClientC2Ev=0x0902aad8 _ZN18CHBDiagnosisClientD2Ev=0x0902aafc _ZN22CHBErrorMemoryListenerC2Ev=0x08071044 _ZN22CHBErrorMemoryListenerD2Ev=0x0807105c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringD1Ev=0x08609ae0 _Znwj=0x0807e738 _ZNK7CHBListIiEixEi=0x080d3950 _ZN16CASWDLSvmDtcInfoC1Ev=0x086c72a8 _ZN14CASWDLSvmTableC1ERK9CSWStringS2_=0x086d9220 _ZN14CASWDLSvmTableD1Ev=0x086d91d8 _ZTV16CASWDLSvmManager=0x095c70f8 _ZN16CASWDLSvmManagerC1Ev=0x086c5ddc _ZN16CASWDLSvmManagerD0Ev=0x086c5c94 memcpy=0x08049910 */
#include "CASWDLSvmManager.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CHBTrace.h"
#include "CSWFile.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int printLog(const char *format, ...) __asm__("FUN_08048fc4");
struct CSWListRef;
const CSWListRef &listItems(const CSWDeviceList &list) __asm__("FUN_086c5b5c");
int listEquals(const CSWListRef &a, const CSWListRef &b) __asm__("FUN_086c5fa4");
int *errorNumber() __asm__("FUN_0804acc0");
unsigned currentTime(unsigned *time) __asm__("FUN_0804ba6c");
void seedRandom(unsigned seed) __asm__("FUN_0804b8e4");
int nextRandom() __asm__("FUN_0804ae9c");

extern const CHBTraceInfo s_trace __asm__("d_09ce5228");
extern const char s_ackFile[] __asm__("s_095c720c");
extern const char s_ackFileText[] __asm__("s_095c742c");
extern const char s_openAck[] __asm__("s_095c740c");
extern const char s_failed[] __asm__("s_095c7420");
extern const char s_writeAck[] __asm__("s_095c744c");
extern const char s_wroteAck[] __asm__("s_095c7460");
extern const char s_saveVersion[] __asm__("s_095c7474");
extern const char s_empty[] __asm__("d_095c715c");
extern const char s_slash[] __asm__("s_095c7300");
extern const char s_blank[] __asm__("s_095c72fc");
extern const char s_infoFile[] __asm__("s_095c7160");
extern const char s_oldFile[] __asm__("s_095c7180");
extern const char s_errorMemory[] __asm__("s_095c7304");
extern const char s_file[] __asm__("s_095c72a8");
extern const char s_noErrorMemory[] __asm__("s_095c7310");
extern const char s_noUser[] __asm__("s_095c7128");
extern const char s_user[] __asm__("s_095c71a0");
extern const char s_randomFile[] __asm__("s_095c71e8");
extern const char s_writeRandom[] __asm__("s_095c749c");
extern const char s_wroteRandom[] __asm__("s_095c74bc");
extern const char s_saveNew[] __asm__("s_095c74dc");
extern const char s_noNew[] __asm__("s_095c750c");
extern const char s_separator[] __asm__("s_095c7528");
extern const char s_newDevice[] __asm__("s_095c752c");
extern const char s_checkStart[] __asm__("s_095c7550");
extern const char s_notOk[] __asm__("s_095c7574");
extern const char s_checkEnd[] __asm__("s_095c7584");
extern const char s_checkOk[] __asm__("s_095c75a4");
extern const char s_setStatus[] __asm__("s_095c75bc");
extern const char s_notified[] __asm__("s_095c75dc");
extern const char s_status[] __asm__("s_095c75f4");
extern const char s_unexpected[] __asm__("s_095c7608");
extern const char s_denotified[] __asm__("s_095c7620");
extern const char s_cleared[] __asm__("s_095c763c");
extern const char s_logExt[] __asm__("s_095c7390");
extern const char s_replaceFrom[] __asm__("d_095c73a0");
extern const char s_replaceTo[] __asm__("d_095c73a4");
extern const char s_openLogFailed[] __asm__("s_095c73a8");
extern const char s_logNewline[] __asm__("d_095c73c4");
extern const char s_writeLogFailed[] __asm__("s_095c73c8");

static inline int isFalse(int value)
{
    return value ^ 1;
}

static inline unsigned short ackOf(unsigned short random)
{
    return random ^ 0xc9d2;
}

CASWDLSvmManager::CASWDLSvmManager()
    : m_table(new CASWDLSvmTable(CSWString(s_infoFile), CSWString(s_oldFile))), m_devices(1, 1), m_messages(1, 1),
      m_written(1, 1), m_container(swdlContainer()), m_isOk(1), m_dtcInfo(0),
      m_errorMemory(CHBErrorMemory::attach(s_errorMemory, this))
{
    CHBTrace trace(&s_trace);
    m_dtcInfo = new CASWDLSvmDtcInfo;
    if (!m_dtcInfo)
        hbAssertFailed(79, s_file);
    if (!m_errorMemory) {
        trace.error(s_noErrorMemory);
        if (!m_errorMemory)
            hbAssertFailed(86, s_file);
    }
}

CASWDLSvmManager::~CASWDLSvmManager()
{
    m_errorMemory->detach(this);
    if (m_table) {
        delete m_table;
        m_table = 0;
    }
    if (m_dtcInfo) {
        delete m_dtcInfo;
        m_dtcInfo = 0;
    }
}

void CASWDLSvmManager::removePersistentData()
{
    CHBTrace trace(&s_trace);
    if (!m_container->isUserUpdate()) {
        trace.info(s_noUser);
        m_table->setFiles(CSWString(s_empty), CSWString(s_empty));
        m_table->setFiles(CSWString(s_infoFile), CSWString(s_oldFile));
    } else {
        trace.info(s_user);
    }
}

bool CASWDLSvmManager::hasRandomValue()
{
    CSWFileReader reader;
    short value = 0;
    bool result = reader.CSWFileReader::open(CSWString(s_randomFile), 0, true) && reader.CSWFileReader::read(value);
    return result;
}

unsigned short CASWDLSvmManager::randomValue()
{
    short value = 5842;
    CSWFileReader reader;
    bool isOpen = reader.CSWFileReader::open(CSWString(s_randomFile), 0, true);
    if (isOpen)
        reader.CSWFileReader::read(value);
    return value;
}

int CASWDLSvmManager::nextLogIndex(const CSWString &prefix)
{
    CSWFileReader reader;
    CSWString path;
    int i = 1;
    do {
        path = CSWString(s_empty);
        path << prefix << CSWString(s_slash) << i;
        if (!reader.CSWFileReader::directoryExists(path, 0))
            return i;
    } while (++i < 50);
    return 1;
}

void CASWDLSvmManager::writeLog(CSWDeviceList &written, CSWDeviceList &entries, const CSWString &prefix)
{
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    if (!container)
        hbAssertFailed(593, s_file);
    if (container->isLogDisabled())
        return;
    if (listEquals(listItems(written), listItems(entries)) == 1)
        return;
    CSWFileWriter writer;
    CSWString path;
    CSWFileReader reader;
    int number = nextLogIndex(prefix);
    int i = 0;
    for (i = number; i <= number + 1; i++) {
        path = CSWString(s_empty);
        ((path += prefix) += CSWString(s_slash)) << i;
        if (reader.directoryExists(path, 0)) {
            writer.removeFiles(path);
            writer.removeDirectory(path);
        }
    }
    CSWString stamp = container->trainName();
    path = CSWString(s_empty);
    (((((path += prefix) += CSWString(s_slash)) << number) += CSWString(s_slash)) += stamp) += CSWString(s_logExt);
    path = path.replace(CSWString(s_replaceFrom), CSWString(s_replaceTo));
    if (!writer.create(path) || !writer.open(path, 0)) {
        hbAssertFailed(626, s_file);
        printLog(s_openLogFailed, path.c_str());
    }
    CSWString linePrefix;
    (linePrefix << (unsigned long long)container->notifier()->time()) += CSWString(s_blank);
    for (i = 0; i < entries.count(); i++) {
        if (written.find(entries.item(i)) == -1) {
            int failed = writer.writeLine((linePrefix + entries.item(i)) + CSWString(s_logNewline)) ^ 1;
            if (failed) {
                hbAssertFailed(640, s_file);
                printLog(s_writeLogFailed, entries.item(i).c_str());
            }
        }
    }
    writer.close();
    written = entries;
}

bool CASWDLSvmManager::writeAck(int value)
{
    CHBTrace trace(&s_trace);
    unsigned short ack = value;
    if (value == -1)
        ack = ackOf(randomValue());
    if (value != -1 || ack != ackValue()) {
        CSWFileWriter writer;
        writer.create(CSWString(s_ackFile));
        if (isFalse(writer.CSWFileWriter::open(CSWString(s_ackFile), 0))) {
            CSWString message(s_openAck);
            message << ack << CSWString(s_failed) << CSWString(s_ackFileText) << *errorNumber();
            trace.error(message.c_str());
            addError(message);
            writeHistory();
            return false;
        }
        if (!writer.writeShort(ack)) {
            CSWString message(s_writeAck);
            message << ack << CSWString(s_failed) << CSWString(s_ackFileText) << *errorNumber();
            addError(message);
            trace.error(message.c_str());
            writeHistory();
            return false;
        }
        trace.info(s_wroteAck, ack);
    }
    m_isOk = 1;
    reportStatus();
    return true;
}

bool CASWDLSvmManager::confirm(const short &value)
{
    CHBTrace trace(&s_trace);
    unsigned short ack = value;
    if (ack != ackOf(randomValue())) {
        CSWString message(s_saveVersion);
        message << (unsigned short)value << CSWString(s_blank) << (unsigned short)(randomValue() ^ 0xc9d2)
                << CSWString(s_blank) << randomValue();
        trace.error(message.c_str());
        addError(message);
        writeHistory();
        return false;
    }
    m_table->setConfirmed(true);
    return writeAck((unsigned short)value);
}

void CASWDLSvmManager::saveRandomValue(unsigned short value)
{
    CHBTrace trace(&s_trace);
    CSWString message;
    CSWFileWriter writer;
    writer.create(CSWString(s_randomFile));
    if (writer.CSWFileWriter::open(CSWString(s_randomFile), 0)) {
        if (!writer.writeShort(value)) {
            hbAssertFailed(428, s_file);
            message << CSWString(s_writeRandom) << CSWString(s_randomFile) << CSWString(s_blank) << value;
            trace.error(message.c_str());
        } else {
            message << CSWString(s_wroteRandom) << value;
            trace.info(message.c_str());
        }
    } else {
        hbAssertFailed(441, s_file);
        message << CSWString(s_writeRandom) << CSWString(s_randomFile);
        trace.error(message.c_str());
    }
    m_messages.append(message);
}

void CASWDLSvmManager::saveNewRandomValue()
{
    CHBTrace trace(&s_trace);
    CSWString message;
    unsigned short random = randomValue();
    unsigned short ack = ackValue();
    trace.info(s_saveNew, random, ack);
    if (ackOf(random) == ack || !hasRandomValue()) {
        seedRandom(currentTime(0));
        unsigned short next;
        do {
            next = nextRandom();
        } while (ackOf(next) == ack);
        saveRandomValue(next);
    } else {
        message << CSWString(s_noNew) << random;
        trace.info(message.c_str());
    }
    m_messages.append(message);
}

void CASWDLSvmManager::checkDevice(const CSWString &id)
{
    CSWModule *module = m_container->dataBase()->findModule(id, CSWString(s_empty));
    if (m_table->isIgnored(module))
        return;
    CSWString name = module->displayName();
    int result = m_table->checkModule(module, m_dtcInfo);
    if (result) {
        CSWString error;
        int isOk = m_table->checkVersion(module, m_dtcInfo, error);
        if (!isOk && m_devices.find(name) == -1) {
            m_devices.append(name);
            CSWString message = name + CSWString(s_separator) + error;
            if (m_messages.find(message) == -1)
                m_messages.append(error);
            m_isOk = isOk;
            update();
        }
    } else if (m_devices.find(name) == -1) {
        m_devices.append(name);
        CSWString message = name + CSWString(s_newDevice);
        if (m_messages.find(message) == -1)
            m_messages.append(message);
        m_isOk = result;
        update();
    }
}

bool CASWDLSvmManager::checkAllDevices()
{
    CHBTrace trace(&s_trace);
    m_table->collectErrors(m_messages);
    CSWDeviceList devices(1, 1);
    CSWDeviceList errors(1, 1);
    m_table->checkDevices(devices, m_dtcInfo, errors);
    if (devices.count() > 0) {
        trace.info(s_checkStart, devices.count());
        for (signed char i = 0; i < devices.count(); ++i) {
            if (m_devices.find(devices.item(i)) == -1) {
                if (trace.isEnabled(64))
                    trace.debug(s_notOk, devices.item(i).c_str(), errors.item(i).c_str());
                m_devices.append(devices.item(i));
            }
            CSWString message = devices.item(i) + CSWString(s_separator) + errors.item(i);
            if (m_messages.find(message) == -1)
                m_messages.append(message);
        }
        trace.info(s_checkEnd);
        m_isOk = 0;
        update();
    } else {
        trace.info(s_checkOk);
        writeAck(-1);
    }
    return true;
}

void CASWDLSvmManager::setStatus(const CHBList<int> &codes, const int &state)
{
    CHBTrace trace(&s_trace);
    trace.info(s_setStatus);
    switch (state) {
    case 1:
        trace.info(s_notified);
        for (int i = 0; i < codes.m_count; ++i) {
            if (trace.isEnabled(64))
                trace.debug(s_status, codes[i]);
            if (codes[i] == 4) {
                m_isOk = 1;
                checkAllDevices();
            } else if (trace.isEnabled(64)) {
                trace.debug(s_unexpected, codes[i]);
            }
        }
        break;
    case 2:
        trace.info(s_denotified);
        break;
    case 3:
        trace.info(s_cleared);
        for (int i = 0; i < codes.m_count; ++i) {
            if (codes[i] == 4) {
                m_isOk = 1;
                checkAllDevices();
            }
        }
        break;
    }
}
