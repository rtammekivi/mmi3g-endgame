/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN13CGdbMrdObjectC2EhP22CHeapObjectBasePointer=0x08cbef74 _ZTV13CGdbMrdObject=0x098241ec */
#include "CGdbMrdObject.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceDeleteObject __asm__("d_098246cc");
extern const CGnTraceContext traceBeginProcess __asm__("d_098246d8");
extern const CGnTraceContext traceProcess __asm__("d_098246e4");
extern const CGnTraceContext traceAbortProcess __asm__("d_098246f0");
extern const CGnTraceContext traceEndProcess __asm__("d_098246fc");
extern const CGnTraceContext traceDump __asm__("d_09824708");
extern const char s_false[] __asm__("s_09824328");
extern const char s_notImplemented[] __asm__("s_09824564");
extern const char s_notImplemented2[] __asm__("s_098245bc");

unsigned CGdbMrdObject::GetObject(const CRouteIdentifier &identifier, CGdbMrdObjectPointer &object)
{
    CGnTraceNull trace;
    if (m_identifier == identifier)
        object.set(this);
    else
        object.clear();
    return 0;
}

unsigned CGdbMrdObject::GetChangedObject(CGdbMrdObjectPointer &object)
{
    CGnTraceNull trace;
    if (m_change.m_flags)
        object.set(this);
    else
        object.clear();
    return 0;
}

unsigned CGdbMrdObject::DeleteObject(const CRouteIdentifier &)
{
    CGnTraceScope trace(&traceDeleteObject);
    GN_ASSERT(&traceDeleteObject, GnError, 193, s_false, (s_notImplemented));
    return 0x80000000;
}

unsigned CGdbMrdObject::BeginProcess(int, unsigned)
{
    CGnTraceScope trace(&traceBeginProcess);
    GN_ASSERT(&traceBeginProcess, GnError, 206, s_false, (s_notImplemented2));
    return 0x80000000;
}

unsigned CGdbMrdObject::Process(TGdbMrdInformation &, CGdbRouteAdministration &)
{
    CGnTraceScope trace(&traceProcess);
    GN_ASSERT(&traceProcess, GnError, 219, s_false, (s_notImplemented2));
    return 0x80000000;
}

unsigned CGdbMrdObject::AbortProcess()
{
    CGnTraceScope trace(&traceAbortProcess);
    GN_ASSERT(&traceAbortProcess, GnError, 231, s_false, (s_notImplemented2));
    return 0x80000000;
}

unsigned CGdbMrdObject::EndProcess(int &)
{
    CGnTraceScope trace(&traceEndProcess);
    GN_ASSERT(&traceEndProcess, GnError, 244, s_false, (s_notImplemented2));
    return 0x80000000;
}

void CGdbMrdObject::Dump()
{
    CGnTraceScope trace(&traceDump);
    GN_ASSERT(&traceDump, GnError, 256, s_false, (s_notImplemented2));
    CGnTraceNull end;
}

CGdbMrdObject::CGdbMrdObject(unsigned char type, CHeapObjectBasePointer *selfReference)
    : CHeapObject(type, selfReference), m_gdb(0), m_index(0), m_state(StateIdle)
{
    CGnTraceNull trace;
    m_change.m_flags = 0;
    m_change.m_offset = 0;
}

extern const CGnTraceContext traceDestroy __asm__("d_098246b4");
extern const char s_text[] __asm__("s_09824330");

void CGdbMrdObject::Destroy()
{
    CGnTraceScope trace(&traceDestroy);
    GN_ASSERT(&traceDestroy, GnError, 69, s_false, (s_text));
    m_state = StateDestroyed;
    m_gdb = 0;
    m_identifier = CRouteIdentifier();
    m_index = 0;
    m_change.m_flags = 0;
    m_change.m_offset = 0;
}
