/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringD1Ev=0x08609ae0 _ZdlPv=0x0807e414 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN13CSWFileWriterC1Ev=0x086e4808 _ZN13CSWFileWriterD1Ev=0x086e5bfc _ZN9CHBStringC1EPKc=0x08078040 _ZN10CSWFscListC1Ev=0x08099b5c _ZN10CSWFscListC1ERKS_=0x0831b288 _ZN10CSWFscListD1Ev=0x080728e0 _ZN17CSWIllegalFscListC1Ev=0x0869bb10 _ZN17CSWIllegalFscListC1ERKS_=0x0869c368 _ZN17CSWIllegalFscListD1Ev=0x0869bddc _ZN12CHBErrorDataC1Ev=0x08c7aa10 _ZN12CHBErrorDataC1Ei=0x08c7aa24 _ZN12CHBErrorDataD1Ev=0x08c7aa60 _ZN8CSWTimerC1EP19CASWDLTimerListenerRK9CHBString=0x086ed008 _ZN8CSWTimerD1Ev=0x086ed054 _ZN23CASWDLSwEnabledListenerC2Ev=0x0869bcfc _ZN23CASWDLSwEnabledListenerD2Ev=0x0869bcbc _ZN19CASWDLTimerListenerC2Ev=0x0808581c _ZN19CASWDLTimerListenerD2Ev=0x080857fc _ZN24CASWDLIllegalFscListenerC2Ev=0x0869bd20 _ZN24CASWDLIllegalFscListenerD2Ev=0x0869bcdc _ZN22CHBErrorMemoryListenerC2Ev=0x08071044 _ZN22CHBErrorMemoryListenerD2Ev=0x0807105c _ZN18CHBDiagnosisClientC2Ev=0x0902aad8 _ZN18CHBDiagnosisClientD2Ev=0x0902aafc _ZTV26CASWDLDigitalRightsManager=0x095beb24 _ZN26CASWDLDigitalRightsManagerC1ERK9CHBString=0x0869c19c _ZN26CASWDLDigitalRightsManagerD0Ev=0x0869be34 _ZN26CASWDLDigitalRightsManagerD1Ev=0x0869bf7c _ZN26CASWDLDigitalRightsManagerD2Ev=0x0869c08c */
#include "CASWDLDigitalRightsManager.h"
#include "CHBTrace.h"
#include "CSWFile.h"
#include "CSWString.h"

class CSWCachedFscVisitor {
public:
    void operator()(const CSWString &type, const CSWString &name, CSWFscList &fscs) const __asm__("FUN_0869d390");

private:
    char m_0[4];
};

class CSWIllegalFscVisitor {
public:
    void operator()(const CSWString &type, const CSWString &name, CSWIllegalFscList &fscs, int error) const
        __asm__("FUN_0869cd98");

private:
    char m_0[4];
};

class CSWDirectoryWalker {
public:
    void walk(const CSWString &directory, const CSWCachedFscVisitor &visitor, CSWFscList &fscs)
        __asm__("FUN_0869d49c");
    void walk(const CSWString &directory, const CSWIllegalFscVisitor &visitor, CSWIllegalFscList &fscs, int error)
        __asm__("FUN_0869ceac");

private:
    char m_0[4];
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int joinThread(int thread) __asm__("FUN_080836a4");
int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
void *fillMemory(void *memory, int value, int size) __asm__("FUN_0804b7cc");
char *formatNumber(unsigned number, char *text, int base) __asm__("FUN_08049e18");
int startRightsThread(const char *directory, const int &priority, const char *user) __asm__("FUN_0869c3bc");
int startRightsThread(const char *directory, const CHBString &file, const int &priority, const char *user)
    __asm__("FUN_0869c3e4");
bool endsWith(const CSWString &text, const CSWString &end) __asm__("FUN_086e3630");

extern const CHBTraceInfo s_traceDestructor __asm__("d_09ce48fc");
extern const CHBTraceInfo s_traceIllegalFile __asm__("d_09ce4878");
extern const CHBTraceInfo s_traceCachedFile __asm__("d_09ce486c");
extern const CHBTraceInfo s_traceStatusApp __asm__("d_09ce4860");
extern const CHBTraceInfo s_traceReportIllegal __asm__("d_09ce489c");
extern const CHBTraceInfo s_traceStartThread __asm__("d_09ce48a8");
extern const CHBTraceInfo s_traceUpdate __asm__("d_09ce48b4");
extern const CHBTraceInfo s_traceUpdateCache __asm__("d_09ce48c0");
extern const CHBTraceInfo s_traceReportCached __asm__("d_09ce48cc");
extern const CHBTraceInfo s_traceEnabled __asm__("d_09ce48e4");
extern const CHBTraceInfo s_traceConstructor __asm__("d_09ce4908");
extern const char s_updateEnabling[] __asm__("s_095bec04");
extern const char s_name[] __asm__("s_095bebf8");
extern const char s_empty[] __asm__("d_095bec28");
extern const char s_timerName[] __asm__("s_095bec2c");
extern const char s_errorMemory[] __asm__("s_095bec3c");
extern const char s_file[] __asm__("s_095bebd8");
extern const char s_startingThread[] __asm__("s_095bec48");
extern const char s_fscDirectory[] __asm__("s_095bec5c");
extern const char s_zero[] __asm__("s_095bec70");
extern const char s_fscSuffix[] __asm__("s_095bec74");
extern const char s_setStatus[] __asm__("s_095bece0");
extern const char s_cacheDirectory[] __asm__("s_095bed0c");
extern const char s_updateChache[] __asm__("s_095bed28");
extern const char s_cacheFile[] __asm__("s_095bed48");
extern const char s_fileType[] __asm__("s_095bed6c");
extern const char s_fscFormat[] __asm__("s_095bed74");
extern const char s_detected[] __asm__("s_095bed7c");
extern const char s_ignoring[] __asm__("s_095bed9c");
extern const char s_reportIllegal[] __asm__("s_095bedbc");
extern const char s_illegalSwid[] __asm__("s_095bedd4");
extern const char s_illegalContent[] __asm__("s_095bedf4");
extern const char s_illegalSignature[] __asm__("s_095bee18");

void CASWDLDigitalRightsManager::updateSwEnabling()
{
    CHBTrace trace(&s_traceUpdate);
    trace.info(s_updateEnabling, s_name, m_enabled.count());
    onEnabledChanged(m_enabled);
}

void CASWDLDigitalRightsManager::padText(CHBString &text, unsigned width, const CHBString &fill)
{
    unsigned length = text.length();
    if (width == length || static_cast<unsigned>(fill.length()) > 1)
        return;
    CHBString value(text);
    text = s_empty;
    for (unsigned i = 0; i < width - length; i++)
        text.append(fill);
    text.append(value);
}

CASWDLDigitalRightsManager::CASWDLDigitalRightsManager(const CHBString &user)
    : m_timer(this, CHBString(s_timerName)), m_thread(32767), m_user(user), m_128(1), m_restart(0), m_checkSingle(0),
      m_checkedId(-1), m_errorMemory(CHBErrorMemory::attach(s_errorMemory, this))
{
    CHBTrace trace(&s_traceConstructor);
    CASWDLSwEnabledListener::subscribe();
    CASWDLIllegalFscListener::subscribe();
    if (!m_errorMemory)
        hbAssertFailed(300, s_file);
    m_timer.start(10, 1);
}

void CASWDLDigitalRightsManager::startThread(int priority)
{
    CHBTrace trace(&s_traceStartThread);
    trace.info(s_startingThread, s_name);
    if (m_thread == 32767) {
        if (!m_checkSingle) {
            m_thread = startRightsThread(s_fscDirectory, priority, m_user.c_str());
        } else {
            CHBString file;
            char number[10];
            fillMemory(number, 0, 10);
            formatNumber(m_checkedId, number, 16);
            file.append(number);
            padText(file, 8, CHBString(s_zero));
            file.append(s_fscSuffix);
            m_thread = startRightsThread(s_fscDirectory, file, priority, m_user.c_str());
        }
    } else {
        m_restart = 1;
    }
}

void CASWDLDigitalRightsManager::setStatusApp(const CSWDiagnosisCodeList &codes, const int &status)
{
    CHBTrace trace(&s_traceStatusApp);
    trace.info(s_setStatus);
    int i;
    switch (status) {
    case 1:
        for (i = 0; i < codes.count(); i++) {
            if (codes.at(i) == 76)
                reportStatusOfSwIds();
        }
        break;
    case 3:
        for (i = 0; i < codes.count(); i++) {
            if (codes.at(i) == 76)
                reportStatusOfSwIds();
        }
        break;
    }
}

void CASWDLDigitalRightsManager::updateCache()
{
    CHBTrace trace(&s_traceUpdateCache);
    CSWFileWriter writer;
    writer.makeDirectory(CSWString(s_cacheDirectory));
    writer.removeFiles(CSWString(s_cacheDirectory));
    trace.info(s_updateChache, s_name, m_enabled.count());
    CHBString path;
    for (int i = 0; i < m_enabled.count(); i++) {
        path.format(s_cacheFile, static_cast<const CSWFscList &>(m_enabled).at(i));
        writer.open(CSWString(path.c_str()), 1);
        writer.close();
    }
}

void CASWDLDigitalRightsManager::mergeIllegal(const CSWIllegalFscList &fscs)
{
    int count = fscs.count();
    int known = m_illegal.count();
    if (!count) {
        CSWIllegalFsc none = { 0, 0 };
        m_illegal.resize(0, none);
    }
    for (int i = 0; i < count; i++) {
        bool missing = true;
        for (int j = 0; j < known; j++) {
            if (m_illegal.at(j).m_id == fscs.at(i).m_id) {
                m_illegal.at(j).m_error = fscs.at(i).m_error;
                missing = false;
                break;
            }
        }
        if (missing)
            m_illegal.append(fscs.at(i));
    }
}

void CSWIllegalFscVisitor::operator()(const CSWString &type, const CSWString &name, CSWIllegalFscList &fscs,
                                      int error) const
{
    CHBTrace trace(&s_traceIllegalFile);
    if (type == s_fileType && name.length() == 12 && endsWith(name, CSWString(s_fscSuffix))) {
        unsigned id = 0;
        if (scanText(name.c_str(), s_fscFormat, &id) == 1) {
            trace.info(s_detected, s_name, id);
            CSWIllegalFsc fsc;
            fsc.m_id = id;
            fsc.m_error = error;
            fscs.append(fsc);
        }
    } else {
        trace.info(s_ignoring, s_name, name.c_str(), type.c_str());
    }
}

void CSWDirectoryWalker::walk(const CSWString &directory, const CSWIllegalFscVisitor &visitor, CSWIllegalFscList &fscs,
                              int error)
{
    CSWString name;
    CSWString type;
    CSWFileReader reader;
    reader.openDirectory(directory);
    while (reader.next(name, type))
        visitor(type, name, fscs, error);
}

void CASWDLDigitalRightsManager::mergeEnabled(const CSWFscList &fscs)
{
    unsigned count = fscs.count();
    unsigned known = m_enabled.count();
    if (!count) {
        unsigned none = 0;
        m_enabled.resize(0, none);
    }
    for (unsigned i = 0; i < count; i++) {
        bool missing = true;
        for (unsigned j = 0; j < known; j++) {
            if (fscs == m_enabled) {
                missing = false;
                break;
            }
        }
        if (missing)
            m_enabled.append(fscs.at(i));
    }
}

void CASWDLDigitalRightsManager::onSwEnabled(const CASWDLSwEnabledEvent &event)
{
    CHBTrace trace(&s_traceEnabled);
    if (m_thread != 32767) {
        joinThread(m_thread);
        m_thread = 32767;
    }
    mergeEnabled(event.fscs());
    if (m_checkSingle) {
        CSWFscList fscs = event.fscs();
        if (fscs.count() != 0) {
            const unsigned &id = fscs.at(0);
            onChecked(id, 0);
        } else
            onChecked(m_checkedId, -1);
        m_checkSingle = 0;
    } else {
        reportStatusOfSwIds();
    }
    updateCache();
    updateSwEnabling();
    if (m_restart) {
        restartThread();
        m_restart = 0;
    }
}

void CASWDLDigitalRightsManager::reportIllegalSwIds()
{
    CHBTrace trace(&s_traceReportIllegal);
    trace.info(s_reportIllegal, s_name);
    CSWIllegalFscList fscs;
    CSWIllegalFscVisitor visitor;
    CSWDirectoryWalker walker;
    CSWString directory(s_illegalSwid);
    walker.walk(directory, visitor, fscs, 3);
    directory = CSWString(s_illegalContent);
    walker.walk(directory, visitor, fscs, 4);
    directory = CSWString(s_illegalSignature);
    walker.walk(directory, visitor, fscs, 5);
    mergeIllegal(fscs);
    reportStatusOfSwIds();
    CSWFscList ids;
    for (int i = 0; i < m_illegal.count(); i++)
        ids.append(m_illegal.at(i).m_id);
    onIllegalChanged(ids);
}

void CASWDLDigitalRightsManager::onIllegalFsc(const CASWDLIllegalFscEvent &event)
{
    if (m_thread != 32767) {
        joinThread(m_thread);
        m_thread = 32767;
    }
    mergeIllegal(event.fscs());
    if (m_checkSingle) {
        CSWIllegalFscList fscs(event.fscs());
        if (fscs.count()) {
            const unsigned &id = fscs.at(0).m_id;
            const int &error = fscs.at(0).m_error;
            onChecked(id, error);
        } else {
            onChecked(m_checkedId, -1);
        }
        m_checkSingle = 0;
    } else {
        reportStatusOfSwIds();
    }
    reportIllegalSwIds();
    if (m_restart) {
        restartThread();
        m_restart = 0;
    }
}

void CSWCachedFscVisitor::operator()(const CSWString &type, const CSWString &name, CSWFscList &fscs) const
{
    CHBTrace trace(&s_traceCachedFile);
    if (type == s_fileType && name.length() == 12 && endsWith(name, CSWString(s_fscSuffix))) {
        unsigned id = 0;
        if (scanText(name.c_str(), s_fscFormat, &id) == 1) {
            trace.info(s_detected, s_name, id);
            fscs.append(id);
        }
    } else {
        trace.info(s_ignoring, s_name, name.c_str(), type.c_str());
    }
}

void CSWDirectoryWalker::walk(const CSWString &directory, const CSWCachedFscVisitor &visitor, CSWFscList &fscs)
{
    CSWString name;
    CSWString type;
    CSWFileReader reader;
    reader.openDirectory(directory);
    while (reader.next(name, type))
        visitor(type, name, fscs);
}

void CASWDLDigitalRightsManager::reportCachedRights()
{
    CHBTrace trace(&s_traceReportCached);
    CSWFscList fscs;
    CSWFileWriter writer;
    writer.makeDirectory(CSWString(s_cacheDirectory));
    CSWString directory(s_cacheDirectory);
    CSWCachedFscVisitor visitor;
    CSWDirectoryWalker walker;
    walker.walk(directory, visitor, fscs);
    onEnabledChanged(fscs);
    reportIllegalSwIds();
}

CASWDLDigitalRightsManager::~CASWDLDigitalRightsManager()
{
    CHBTrace trace(&s_traceDestructor);
    CASWDLSwEnabledListener::unsubscribe();
    CASWDLDigitalRightsManager *self = this;
    CASWDLIllegalFscListener *illegal = self;
    illegal->unsubscribe();
    m_errorMemory->detach(this);
    if (m_thread != 32767)
        joinThread(m_thread);
}
