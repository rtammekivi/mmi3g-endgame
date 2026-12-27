/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerD2Ev=0x08cc48ec memset=0x0804b7cc _ZN19CGdbRawRoutePointerC1Ev=0x08c90248 _ZN23CGdbRouteAdministrationC1ER11CGdbPointer=0x08cbb884 _ZN23CGdbRouteAdministrationD1Ev=0x08cbbd84 _ZN23CGdbRouteAdministrationD0Ev=0x08cbbcf4 _ZTV23CGdbRouteAdministration=0x09822650 _ZN6CMutexC1EPKc=0x080b63fc _ZN6CMutexD1Ev=0x080b6618 */
#include "CGdbRouteAdministration.h"
#include "CGdbMrdWay.h"
#include "CGnTrace.h"

extern "C" void *memset(void *target, int value, unsigned size);

extern const CGnTraceContext traceCreate __asm__("d_09822ff4");
extern const CGnTraceContext traceGetObject __asm__("d_09822f70");
extern const CGnTraceContext traceGetObjects __asm__("d_09822f7c");
extern const CGnTraceContext traceGetChangedObject __asm__("d_09822f88");
extern const CGnTraceContext traceDeleteObject __asm__("d_09822f94");
extern const CGnTraceContext traceAddChange __asm__("d_09822fa0");
extern const CGnTraceContext traceBeginProcess __asm__("d_09822fac");
extern const CGnTraceContext traceProcess __asm__("d_09822fb8");
extern const CGnTraceContext traceAbortProcess __asm__("d_0982300c");
extern const CGnTraceContext traceEndProcess __asm__("d_09823000");
extern const CGnTraceContext traceGetRawRoute __asm__("d_09822fc4");
extern const CGnTraceContext traceRemoveCallback __asm__("d_09822fdc");
extern const CGnTraceContext traceProcessRoute __asm__("d_09822fe8");
extern const char s_cGdbRouteAdministrationMLock[] __asm__("s_09822d0c");
extern const char s_routeAdministrationNull[] __asm__("s_09822d9c");
extern const char s_canNotInstantiateCGdbRouteAdministration[] __asm__("s_09822db8");
extern const char s_routeAdministrationMMrdRoot[] __asm__("s_09822de4");
extern const char s_cGdbMrdRootCreateFailed[] __asm__("s_09822e04");
extern const char s_false[] __asm__("s_098229d0");
extern const char s_processPreconditionsFailed[] __asm__("s_098229d8");
extern const char s_noActiveProcessToAbort[] __asm__("s_09822ef4");
extern const char s_noActiveProcessToFinalize[] __asm__("s_09822e80");
extern const char s_raRemoveCallbackCallback[] __asm__("s_09822c0c");

CGdbRouteAdministration::CGdbRouteAdministration(CGdbPointer &gdb)
    : CHeapObject(25, 0), m_gdb(gdb), m_navId((unsigned char)CRouteIdentifier::Undefined), m_lock(s_cGdbRouteAdministrationMLock), m_callbackAmount(0)
{
    CGnTraceNull trace;
    memset(m_callbacks, 0, sizeof(m_callbacks));
}

CGdbRouteAdministration::~CGdbRouteAdministration()
{
    CGnTraceNull trace;
    Reset();
    m_gdb.clear();
    m_navId = (unsigned char)CRouteIdentifier::Undefined;
    m_callbackAmount = 0;
    memset(m_callbacks, 0, sizeof(m_callbacks));
}

bool CGdbRouteAdministration::create(CGdbPointer &gdb, unsigned char navId, CGdbRouteAdministrationPointer &pointer)
{
    CGnTraceScope trace(&traceCreate);
    CGdbRouteAdministration *administration = new (gdb->getManagement(), 0) CGdbRouteAdministration(gdb);
    if (!administration) {
        GN_ASSERT(&traceCreate, GnError, 104, s_routeAdministrationNull, (s_canNotInstantiateCGdbRouteAdministration));
        return false;
    }
    administration->m_navId = navId;
    administration->m_mrd.m_identifier.setNavId(navId);
    CGdbMrdRoot::Create(gdb.operator->(), administration->m_mrd.m_root, navId);
    if (!administration->m_mrd.m_root.isValid()) {
        GN_ASSERT(&traceCreate, GnError, 117, s_routeAdministrationMMrdRoot, (s_cGdbMrdRootCreateFailed));
        delete administration;
        return false;
    }
    pointer.set(administration);
    return true;
}

unsigned CGdbRouteAdministration::GetObject(const CRouteIdentifier &identifier, CGdbMrdObjectPointer &object) const
{
    CGnTraceScope trace(&traceGetObject);
    m_lock.lock();
    unsigned result = m_mrd.m_root->GetObject(identifier, object);
    m_lock.unlock();
    return result;
}

unsigned CGdbRouteAdministration::GetObjects(unsigned type, CGdbMrdObjectPointer *objects, unsigned maximumAmount,
                                             unsigned &amount) const
{
    CGnTraceScope trace(&traceGetObjects);
    amount = 0;
    m_lock.lock();
    unsigned result = m_mrd.m_root->GetObjects(type, objects, maximumAmount, amount);
    m_lock.unlock();
    return result;
}

unsigned CGdbRouteAdministration::GetChangedObject(CGdbMrdObjectPointer &object) const
{
    CGnTraceScope trace(&traceGetChangedObject);
    m_lock.lock();
    unsigned result = m_mrd.m_root->GetChangedObject(object);
    m_lock.unlock();
    return result;
}

unsigned CGdbRouteAdministration::DeleteObject(const CRouteIdentifier &identifier)
{
    CGnTraceScope trace(&traceDeleteObject);
    m_lock.lock();
    unsigned result = m_mrd.m_root->DeleteObject(identifier);
    m_lock.unlock();
    return result;
}

unsigned CGdbRouteAdministration::AddChange(const CRouteIdentifier &identifier, const TIsGdbMrdChange &change)
{
    CGnTraceScope trace(&traceAddChange);
    unsigned result = 0x80000000;
    m_lock.lock();
    CGdbMrdObjectPointer object;
    if ((int)m_mrd.m_root->GetObject(identifier, object) >= 0 && object.isValid()) {
        object->AddChange(change);
        result = 0;
    }
    m_lock.unlock();
    return result;
}

unsigned CGdbRouteAdministration::BeginProcess(const CRouteIdentifier &identifier, int subtree, unsigned offset)
{
    CGnTraceScope trace(&traceBeginProcess);
    unsigned result = 0x80000000;
    m_lock.lock();
    if ((int)m_mrd.m_root->GetObject(identifier, m_mrd.m_current) >= 0 && m_mrd.m_current.isValid())
        result = m_mrd.m_current->BeginProcess(subtree, offset);
    m_lock.unlock();
    return result;
}

unsigned CGdbRouteAdministration::Process(const CRouteIdentifier &identifier, TGdbMrdInformation &information)
{
    CGnTraceScope trace(&traceProcess);
    unsigned result = 0x80000000;
    m_lock.lock();
    if (m_mrd.m_current.isValid() && m_mrd.m_current->m_identifier == identifier)
        result = m_mrd.m_current->Process(information, *this);
    else
        GN_ASSERT(&traceProcess, GnError, 291, s_false, (s_processPreconditionsFailed));
    m_lock.unlock();
    return result;
}

unsigned CGdbRouteAdministration::AbortProcess(const CRouteIdentifier &identifier)
{
    CGnTraceScope trace(&traceAbortProcess);
    unsigned result = 0x80000000;
    m_lock.lock();
    if (m_mrd.m_current.isValid()) {
        if (m_mrd.m_current->m_identifier == identifier)
            result = m_mrd.m_current->AbortProcess();
        m_mrd.m_current = CGdbMrdObjectPointer();
    } else {
        GN_ASSERT(&traceAbortProcess, GnError, 320, s_false, (s_noActiveProcessToAbort));
    }
    m_lock.unlock();
    return result;
}

unsigned CGdbRouteAdministration::EndProcess(const CRouteIdentifier &identifier, int &processed)
{
    CGnTraceScope trace(&traceEndProcess);
    unsigned result = 0x80000000;
    m_lock.lock();
    if (m_mrd.m_current.isValid()) {
        if (m_mrd.m_current->m_identifier == identifier)
            result = m_mrd.m_current->EndProcess(processed);
        m_mrd.m_current = CGdbMrdObjectPointer();
    } else {
        GN_ASSERT(&traceEndProcess, GnError, 349, s_false, (s_noActiveProcessToFinalize));
    }
    m_lock.unlock();
    return result;
}

unsigned CGdbRouteAdministration::GetRawRoute(const CRouteIdentifier &identifier, CGdbRawRoutePointer &rawRoute) const
{
    CGnTraceScope trace(&traceGetRawRoute);
    unsigned result = 0x80000000;
    m_lock.lock();
    CGdbMrdObjectPointer object;
    m_mrd.m_root->GetObject(identifier, object);
    if (object.isValid() && object->GetType() == CGdbMrdObject::ObjectTypeWay)
        result = ((CGdbMrdWay *)object.m_object)->GetRawRoute(rawRoute);
    m_lock.unlock();
    return result;
}

void CGdbRouteAdministration::Dump()
{
    CGnTraceNull trace;
    m_lock.lock();
    m_mrd.m_root->Dump();
    m_lock.unlock();
}


bool CGdbRouteAdministration::removeCallback(IGdbRouteAdministrationCallback *callback)
{
    CGnTraceScope trace(&traceRemoveCallback);
    GN_TRACE(&traceRemoveCallback, GnInfo, (s_raRemoveCallbackCallback, callback));
    for (unsigned index = 0; index < (unsigned char)m_callbackAmount; index++) {
        if (m_callbacks[index] == callback) {
            m_callbackAmount--;
            if (index != (unsigned char)m_callbackAmount)
                m_callbacks[index] = m_callbacks[(unsigned char)m_callbackAmount];
            m_callbacks[(unsigned char)m_callbackAmount] = 0;
            return true;
        }
    }
    return false;
}

unsigned CGdbRouteAdministration::ProcessRoute(const CRouteIdentifier &identifier, int action)
{
    CGnTraceScope trace(&traceProcessRoute);
    CGdbRawRoutePointer rawRoute;
    if (m_mrd.m_identifier == identifier)
        m_mrd.m_identifier = CRouteIdentifier(m_navId);
    GetRawRoute(identifier, rawRoute);
    if (rawRoute.isValid() && rawRoute->m_data.m_state == 1 && action == 0)
        m_mrd.m_identifier = identifier;
    if (m_callbacks) {
        for (unsigned index = 0; index < (unsigned char)m_callbackAmount; index++)
            m_callbacks[index]->processRoute(identifier, action);
    }
    return 0;
}

extern const CGnTraceContext traceReset __asm__("d_09823018");

void CGdbRouteAdministration::Reset()
{
    CGnTraceScope trace(&traceReset);
    CGnTraceNull null;
    m_lock.lock();
    ((CGdbMrdRoot *)m_mrd.m_root.m_object)->Reset();
    m_mrd.m_identifier = CRouteIdentifier(m_navId), m_mrd.m_current = CGdbMrdObjectPointer();
    m_lock.unlock();
}
