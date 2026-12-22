/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN15CSwdlDeviceLockC1EPv=0x086eb0e4 _ZN15CSwdlDeviceLockD1Ev=0x086eb108 _ZN12CASWDLStringC1ERK9CHBString=0x08609b1c */
#define CASWDLSTRING_FROM_TEXT
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

class CSwdlDeviceLock {
public:
    CSwdlDeviceLock(void *mutex);
    ~CSwdlDeviceLock();

    void *m_vtable;
    void *m_mutex;
};

int isEqual(const CHBString &a, const CASWDLString &b) __asm__("FUN_08609cf4");
extern const char s_noMedium[] __asm__("d_095cc778");

struct CSwdlImageInfo {
    const CHBString &medium() const __asm__("FUN_086ac02c");
    const CHBString &application() const __asm__("FUN_086ac094");
};

struct CSwdlTodoList {
    int m_count;
    const CHBString &at(int index) const __asm__("FUN_0806c590");
};

class CASWDLUpdateImages {
public:
    CHBString medium() const __asm__("FUN_086dc074");
    int hasApplication() const __asm__("FUN_086dc15c");
    int m_0[11];
    CSwdlImageInfo *m_image;
    int m_30[2];
    CSwdlTodoList m_todo;
};

CHBString CASWDLUpdateImages::medium() const
{
    const CHBString &medium = m_image->medium();
    for (signed char i = 0; i < m_todo.m_count; i++) {
        if (isEqual(medium, CASWDLString(m_todo.at(i))))
            return m_todo.at(i);
    }
    return CHBString(s_noMedium);
}

int CASWDLUpdateImages::hasApplication() const
{
    const CHBString &application = m_image->application();
    for (signed char i = 0; i < m_todo.m_count; i++) {
        if (isEqual(application, CASWDLString(m_todo.at(i))))
            return 1;
    }
    return 0;
}

extern const CHBTraceInfo s_flashTrace __asm__("d_09cf5998");
extern const char s_stopError[] __asm__("s_095cfec0");
extern const char s_notStarted[] __asm__("s_095cfee8");
int sendControl(int fd, int code, void *data, int size, int) __asm__("FUN_086e8bdc");
int *errorNumber() __asm__("FUN_0804acc0");
const char *errorText(int error) __asm__("FUN_080491bc");

struct CSwdlFlashProcess {
    int m_0[9];
    int m_started;
    int m_fd;
    int stop() __asm__("FUN_086eee90");
};

int CSwdlFlashProcess::stop()
{
    CHBTrace trace(&s_flashTrace);
    if (m_started) {
        int error = sendControl(m_fd, 0x502, 0, 0, 0);
        if (error) {
            trace.error(s_stopError, errorText(*errorNumber()));
            return 6;
        }
        m_started = error;
        return 0;
    }
    trace.error(s_notStarted);
    return 7;
}

extern const CHBTraceInfo s_adapterTrace __asm__("d_09ce56dc");
extern const char s_normalMode[] __asm__("s_095cbc0c");
extern const char s_swdlMode[] __asm__("s_095cbc2c");
extern const char s_unknownMode[] __asm__("s_095cbc4c");

struct CSwdlModeList {
    void notify(const int &mode) __asm__("FUN_086d77f8");
};

struct CSwdlSystemAdapter {
    int m_0;
    CSwdlModeList m_listeners;
    int m_8[6];
    void *m_mutex;
    void setSystemState(int state) __asm__("FUN_086d7980");
};

void CSwdlSystemAdapter::setSystemState(int state)
{
    CHBTrace trace(&s_adapterTrace);
    CSwdlDeviceLock lock(m_mutex);
    int mode = 0;
    if (state == 0) {
        trace.info(s_normalMode);
        mode = state;
    } else if (state == 2) {
        trace.info(s_swdlMode);
        mode = state;
    } else {
        trace.error(s_unknownMode, state);
        return;
    }
    m_listeners.notify(mode);
}

