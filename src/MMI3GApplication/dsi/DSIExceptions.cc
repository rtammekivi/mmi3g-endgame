/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN16CDSIThreadErrorsC1Ev=0x086fb584 */
#include "CHBTrace.h"
#include "libcImports.h"

struct CDSIThread {
    int m_used;
    unsigned long long m_id;
    int m_error;
    const char *m_name;
};

class CDSIThreadErrors {
public:
    CDSIThreadErrors();
    int indexOf(unsigned long long id) __asm__("FUN_086fb640");
    void raise(int error) __asm__("FUN_086fb7b4");
    void clear() __asm__("FUN_086fb854");

    CDSIThread m_threads[10];
};

extern const CHBTraceInfo s_ctorTrace __asm__("d_09cf5f38");
extern const CHBTraceInfo s_currentTrace __asm__("d_09cf5f20");
extern const CHBTraceInfo s_indexTrace __asm__("d_09cf5ee4");
extern const CHBTraceInfo s_clearTrace __asm__("d_09cf5ef0");
extern const CHBTraceInfo s_raiseTrace __asm__("d_09cf5efc");
extern const char s_dsiExceptions[] __asm__("s_095d409c");
extern const char s_threadNotFound[] __asm__("s_095d40b0");
extern const char s_raised[] __asm__("s_095d4114");
extern const char s_clearing[] __asm__("s_095d413c");

CDSIThreadErrors::CDSIThreadErrors()
{
    CHBTrace trace(&s_ctorTrace);
    for (int i = 0; i < 10; i++) {
        m_threads[i].m_error = -1;
        m_threads[i].m_used = 0;
        m_threads[i].m_id = 0;
        m_threads[i].m_name = 0;
    }
}

unsigned currentThread() __asm__("FUN_08083014");

unsigned long long currentThreadId() __asm__("FUN_086fb5dc");
unsigned long long currentThreadId()
{
    CHBTrace trace(&s_currentTrace);
    unsigned long long id = currentThread();
    if (id == 32767)
        hbAssertFailed(72, s_dsiExceptions);
    return id;
}

int CDSIThreadErrors::indexOf(unsigned long long id)
{
    CHBTrace trace(&s_indexTrace);
    for (int i = 0; i < 10; i++) {
        if (m_threads[i].m_used == 1 && m_threads[i].m_id == id)
            return i;
    }
    trace.error(s_threadNotFound, id);
    hbAssertFailed(106, s_dsiExceptions);
    return -1;
}

void CDSIThreadErrors::raise(int error)
{
    CHBTrace trace(&s_raiseTrace);
    CDSIThread *thread = &m_threads[indexOf(currentThreadId())];
    if (thread->m_used != 1)
        hbAssertFailed(168, s_dsiExceptions);
    if (thread->m_error != -1)
        hbAssertFailed(169, s_dsiExceptions);
    trace.error(s_raised, error, thread->m_name);
    thread->m_error = error;
}

void CDSIThreadErrors::clear()
{
    CHBTrace trace(&s_clearTrace);
    CDSIThread *thread = &m_threads[indexOf(currentThreadId())];
    if (thread->m_used != 1)
        hbAssertFailed(185, s_dsiExceptions);
    if (thread->m_error == -1)
        hbAssertFailed(186, s_dsiExceptions);
    trace.warning(s_clearing, thread->m_error, thread->m_name);
    thread->m_error = -1;
}
