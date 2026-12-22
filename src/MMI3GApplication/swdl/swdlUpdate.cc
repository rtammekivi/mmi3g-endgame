/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

struct CSwdlEvent {
    virtual void v0();
    virtual void destroy();
    virtual void v2();
    virtual void cancel();
    virtual void v4();
    virtual int handles(int id);
};

struct CSwdlEventList {
    int m_count;
    int m_4[3];
    CSwdlEvent *&at(int index) __asm__("FUN_0861e1fc");
    void clear() __asm__("FUN_086eae40");
};

extern const char s_containerTimerEvent[] __asm__("s_095cecf4");

class CASWDLProcessContainerTimerEvent {
public:
    CSwdlEvent *find(int id) __asm__("FUN_086ea890");
    int handles(int id) __asm__("FUN_086ea8fc");
    int m_0[9];
    CSwdlEventList m_events;
};

CSwdlEvent *CASWDLProcessContainerTimerEvent::find(int id)
{
    for (int i = 0; i < m_events.m_count; i++) {
        CSwdlEvent *event = m_events.at(i);
        if (!event)
            hbAssertFailed(157, s_containerTimerEvent);
        if (event->handles(id))
            return event;
    }
    return 0;
}

int CASWDLProcessContainerTimerEvent::handles(int id)
{
    for (int i = 0; i < m_events.m_count; i++) {
        CSwdlEvent *event = m_events.at(i);
        if (!event)
            hbAssertFailed(141, s_containerTimerEvent);
        if (event->handles(id))
            return 1;
    }
    return 0;
}

static inline int isBlank(const CHBString &text)
{
    return text.length() == 0;
}

extern const CHBTraceInfo s_updateImagesTrace __asm__("d_09ce5710");
extern const char s_emAppTodo[] __asm__("s_095cc7b0");
extern const char s_appTodo[] __asm__("s_095cc7f0");

class CASWDLUpdateImages {
public:
    CHBString release() const __asm__("FUN_086dc3cc");
    CHBString variant() const __asm__("FUN_086dc544");
    int hasRelease() const __asm__("FUN_086dc4c0");
    int hasVariant() const __asm__("FUN_086dc6d4");
};

int CASWDLUpdateImages::hasRelease() const
{
    CHBTrace trace(&s_updateImagesTrace);
    CHBString text = release();
    if (trace.isEnabled(64))
        trace.debug(s_emAppTodo, text.c_str());
    return !isBlank(text);
}

int CASWDLUpdateImages::hasVariant() const
{
    CHBTrace trace(&s_updateImagesTrace);
    CHBString text = variant();
    if (trace.isEnabled(64))
        trace.debug(s_appTodo, text.c_str());
    return !isBlank(text);
}

struct CSwdlFileWriter {
    int create(const char *name, int, int) __asm__("FUN_086ec8d8");
};

class CAWriteFFSDataTarget {
public:
    int prepare() __asm__("FUN_086e62b8");
    bool open() __asm__("FUN_086e6eac");
    int m_0;
    CSwdlFileWriter m_file;
    int m_8[9];
    CASWDLString m_name;
    int m_38[8];
    int m_written;
    int m_errors;
    int m_blocks;
};

bool CAWriteFFSDataTarget::open()
{
    bool ok = false;
    if (!m_name.isEmpty()) {
        m_written = 0;
        m_blocks = 0;
        m_errors = 0;
        if (prepare()) {
            if (m_file.create(m_name.c_str(), 0, 0) != -1)
                ok = true;
        }
    }
    return ok;
}

class CASWDLFileAccesWorker {
public:
    int check(const CASWDLString *name) __asm__("FUN_086d050c");
    int read() __asm__("FUN_086d07fc");
    int write() __asm__("FUN_086d05e4");
    int run() __asm__("FUN_086d0a44");
    int m_0[12];
    int m_mode;
    int m_34[7];
    int m_source;
    int m_target;
};

void stopThread(void *thread) __asm__("FUN_08c78408");

int CASWDLFileAccesWorker::run()
{
    if (m_mode == 1) {
        if (check((CASWDLString *)&m_source) || read())
            return 10;
    } else if (m_mode == 2) {
        if (check((CASWDLString *)&m_target) || write())
            return 10;
    }
    stopThread(this);
    return -1;
}
