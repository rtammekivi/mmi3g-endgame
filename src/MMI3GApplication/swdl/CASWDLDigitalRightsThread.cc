/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1ERK9CHBString=0x08609b1c _ZN9CSWStringD1Ev=0x08609ae0 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN13CSWFileWriterC1Ev=0x086e4808 _ZN13CSWFileWriterD1Ev=0x086e5bfc _ZN9CHBStringC1EPKc=0x08078040 _ZN10CSWFscListC1Ev=0x08099b5c _ZN17CSWIllegalFscListC1Ev=0x0869bb10 _ZN15CHBWorkerThreadC2Ev=0x08c781e8 _ZTV25CASWDLDigitalRightsThread=0x095bf2ec _ZN18CASWDLDigitalRightC1ERK9CHBString=0x0869f29c _ZN18CASWDLDigitalRightD1Ev=0x0869ee7c _ZN25CASWDLDigitalRightsThreadC1ERK9CHBStringS2_i=0x0869e0e8 _ZN25CASWDLDigitalRightsThreadC1ERK9CHBStringi=0x0869e1c4 */
/* asmtree-syms: */
#include "CASWDLDigitalRightsThread.h"
#include "CASWDLDigitalRight.h"
#include "CHBTrace.h"
#include "CSWString.h"

class CASWDLSwEnabledEvent {
public:
    static CASWDLSwEnabledEvent *create() __asm__("FUN_0869e608");
    virtual ~CASWDLSwEnabledEvent();
    virtual void v2();
    virtual void send();
    void append(unsigned id) { m_data.append(id); }

private:
    class Data {
    public:
        void append(unsigned id) __asm__("FUN_0869db7c");

    private:
        int m_0;
    };

    int m_4[4];
    Data m_data;
};

class CASWDLIllegalFscEvent {
public:
    static CASWDLIllegalFscEvent *create() __asm__("FUN_0869e7d0");
    virtual ~CASWDLIllegalFscEvent();
    virtual void v2();
    virtual void send();
    void append(unsigned id, int error) { m_data.append(id, error); }

private:
    class Data {
    public:
        void append(unsigned id, int error) __asm__("FUN_0869da38");

    private:
        int m_0;
    };

    int m_4[4];
    Data m_data;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
bool endsWith(const CSWString &text, const CSWString &end) __asm__("FUN_086e3630");

extern const CHBTraceInfo s_traceIllegal __asm__("d_09ce491c");
extern const CHBTraceInfo s_traceEnabled __asm__("d_09ce4928");
extern const CHBTraceInfo s_traceRemove __asm__("d_09ce4934");
extern const CHBTraceInfo s_traceMove __asm__("d_09ce4940");
extern const CHBTraceInfo s_traceCheck __asm__("d_09ce494c");
extern const CHBTraceInfo s_traceRun __asm__("d_09ce4958");
extern const CHBTraceInfo s_traceConstructor __asm__("d_09ce4970");
extern const char s_illegal[] __asm__("s_095bf39c");
extern const char s_slash[] __asm__("s_095bf3a8");
extern const char s_removeIllegal[] __asm__("s_095bf3ac");
extern const char s_name[] __asm__("s_095bf3c4");
extern const char s_search[] __asm__("s_095bf3d0");
extern const char s_empty[] __asm__("d_095bf3ec");
extern const char s_content[] __asm__("s_095bf3f0");
extern const char s_swid[] __asm__("s_095bf414");
extern const char s_signature[] __asm__("s_095bf41c");
extern const char s_wrongId[] __asm__("s_095bf3f8");
extern const char s_failed[] __asm__("s_095bf428");
extern const char s_skipped[] __asm__("s_095bf458");
extern const char s_succeeded[] __asm__("s_095bf4ac");
extern const char s_updateEnabling[] __asm__("s_095bf4e4");
extern const char s_file[] __asm__("s_095bf37c");
extern const char s_updateIllegal[] __asm__("s_095bf50c");
extern const char s_fileType[] __asm__("s_095bf528");
extern const char s_fscSuffix[] __asm__("s_095bf530");
extern const char s_fscFormat[] __asm__("s_095bf538");
extern const char s_ignoring[] __asm__("s_095bf540");

void CASWDLDigitalRightsThread::moveIllegal(const CHBString &name, const CHBString &reason)
{
    CHBTrace trace(&s_traceMove);
    CSWFileWriter writer;
    writer.makeDirectory(CSWString(m_directory + s_illegal + reason));
    writer.move(CSWString(m_directory + s_slash + name), CSWString(m_directory + s_illegal + reason + s_slash + name));
}

void CASWDLDigitalRightsThread::removeIllegal(const CHBString &name, const CHBString &reason)
{
    CHBTrace trace(&s_traceRemove);
    CSWFileReader reader;
    CSWString path(m_directory + s_illegal + reason + s_slash + name);
    if (reader.exists(path, 0)) {
        trace.info(s_removeIllegal, s_name, path.c_str());
        CSWFileWriter writer;
        writer.remove(path);
    }
}

CASWDLDigitalRightsThread::CASWDLDigitalRightsThread(const CHBString &directory, const CHBString &file, int fast)
    : m_directory(directory), m_file(file), m_fast(fast)
{
    CHBTrace trace(&s_traceConstructor);
    m_reader.openDirectory(CSWString(m_directory));
    trace.info(s_search, s_name, m_directory.c_str());
}

CASWDLDigitalRightsThread::CASWDLDigitalRightsThread(const CHBString &directory, int fast)
    : m_directory(directory), m_file(s_empty), m_fast(fast)
{
    CHBTrace trace(&s_traceConstructor);
    m_reader.openDirectory(CSWString(m_directory));
    trace.info(s_search, s_name, m_directory.c_str());
}

bool CASWDLDigitalRightsThread::checkFile(const CHBString &name, unsigned id)
{
    CHBTrace trace(&s_traceCheck);
    CHBString reason;
    CASWDLDigitalRight right(m_directory + s_slash + name);
    int error = 0;
    int keyMissing = 0;
    if (!right.checkContent()) {
        error = 4;
        reason = s_content;
    } else if (id != right.id()) {
        CHBString text;
        text.format(s_wrongId, id, right.id());
        error = 3;
        right.setError(text);
        reason = s_swid;
    } else if (!right.checkSignature(keyMissing) && !keyMissing) {
        error = 5;
        reason = s_signature;
    }
    if (error) {
        trace.info(s_failed, s_name, name.c_str());
        CSWIllegalFsc fsc;
        fsc.m_id = id;
        fsc.m_error = error;
        m_illegal.append(fsc);
        moveIllegal(name, reason);
        right.log(name, reason);
        return false;
    }
    if (keyMissing) {
        right.log(name, CHBString(s_signature));
        trace.info(s_skipped, s_name, name.c_str(), id);
    } else {
        trace.info(s_succeeded, s_name, name.c_str(), id);
    }
    m_fscs.append(id);
    removeIllegal(name, CHBString(s_content));
    removeIllegal(name, CHBString(s_swid));
    removeIllegal(name, CHBString(s_signature));
    return true;
}

void CASWDLDigitalRightsThread::updateSwEnabling()
{
    CHBTrace trace(&s_traceEnabled);
    trace.info(s_updateEnabling, s_name, m_fscs.count());
    CASWDLSwEnabledEvent *event = CASWDLSwEnabledEvent::create();
    if (!event)
        hbAssertFailed(364, s_file);
    for (int i = 0; i < m_fscs.count(); i++)
        event->append(m_fscs.at(i));
    event->send();
}

void CASWDLDigitalRightsThread::updateIllegal()
{
    CHBTrace trace(&s_traceIllegal);
    trace.info(s_updateIllegal, s_name, m_illegal.count());
    CASWDLIllegalFscEvent *event = CASWDLIllegalFscEvent::create();
    if (!event)
        hbAssertFailed(381, s_file);
    for (int i = 0; i < m_illegal.count(); i++) {
        const CSWIllegalFsc &fsc = m_illegal.at(i);
        event->append(fsc.m_id, fsc.m_error);
    }
    event->send();
}

int CASWDLDigitalRightsThread::run()
{
    CHBTrace trace(&s_traceRun);
    CSWString name;
    CSWString type;
    int matches = 0;
    if (m_reader.next(name, type)) {
        if (m_file.isEmpty()) {
            if (type == s_fileType && name.length() == 12 && endsWith(name, CSWString(s_fscSuffix)) == true)
                matches = 1;
        } else {
            int match = type == s_fileType && name.length() == 12 && endsWith(name, CSWString(s_fscSuffix)) == true && m_file == name.str();
            if (match)
                matches = 1;
        }
        if (matches) {
            unsigned id = 0;
            if (scanText(name.c_str(), s_fscFormat, &id) == 1)
                checkFile(name.str(), id);
        } else {
            trace.info(s_ignoring, s_name, name.c_str());
        }
        return m_fast ? 10 : 1000;
    }
    if (!m_file.isEmpty()) {
        if (m_fscs.count())
            updateSwEnabling();
        else if (!m_illegal.isEmpty())
            updateIllegal();
        else
            updateIllegal();
    } else {
        updateSwEnabling();
        updateIllegal();
    }
    CHBWorkerThread::stop();
    return -1;
}
