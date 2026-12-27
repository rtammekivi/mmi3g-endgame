/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2EP11CHeapObject=0x08cc48a0 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc48cc _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN18CHeapObjectPointerD1Ev=0x08cc4900 _ZN11CDataBufferC1Ei=0x0924b5dc _ZN11CDataBufferD1Ev=0x0924b5ec _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec _ZN17CGdbRefTableEntryC1Ev=0x08cb7080 _ZN17CGdbRefTableEntryD1Ev=0x08cb709c memset=0x0804b7cc memcpy=0x08049910 sprintf=0x0804bf58 strcpy=0x08048cd0 _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN13CGdbMrdObjectC2EhP22CHeapObjectBasePointer=0x08cbef74 _ZN13CGdbMrdObjectD2Ev=0x08cbefbc _ZN11CGdbMrdRootC1Ev=0x08cbe7cc _ZN11CGdbMrdRootD1Ev=0x08cbe780 _ZN11CGdbMrdRootD0Ev=0x08cbe72c _ZTV11CGdbMrdRoot=0x09823b74 */
#include "CGdbMrdRoot.h"
#include "CGdb.h"
#include "CGnTrace.h"

extern "C" char *strcpy(char *target, const char *source);

extern const CGnTraceContext traceGetObject __asm__("d_09824198");
extern const CGnTraceContext traceBeginProcess __asm__("d_098241b0");
extern const CGnTraceContext traceAbortProcess __asm__("d_098241bc");
extern const CGnTraceContext traceEndProcess __asm__("d_098241d4");
extern const CGnTraceContext traceDump __asm__("d_098241c8");
extern const char s_mrdRoot[] __asm__("s_09823f60");
extern const char s_identifierGetNavIdMIdentifierGetNavId[] __asm__("s_09823ca0");
extern const char s_requestNavIdDoesNotMatchTo[] __asm__("s_09823cd0");
extern const char s_false[] __asm__("s_09823e40");
extern const char s_subtreeIsNotEmptyAtBegin[] __asm__("s_09823e48");
extern const char s_defaultCaseInSwitchStatement[] __asm__("s_09823e70");
extern const char s_defaultCaseInSwitch[] __asm__("s_09823eb8");
extern const char s_mrdRootIdentifierIndexChangeOffset[] __asm__("s_09823ee4");

CGdbMrdRoot::CGdbMrdRoot() : CGdbMrdObject(29, 0), m_tripAmount(0)
{
    CGnTraceNull trace;
}

CGdbMrdRoot::~CGdbMrdRoot()
{
    CGnTraceNull trace;
}

void CGdbMrdRoot::getDescription(char *description)
{
    CGnTraceNull trace;
    if (description)
        strcpy(description, s_mrdRoot);
}

unsigned CGdbMrdRoot::GetObject(const CRouteIdentifier &identifier, CGdbMrdObjectPointer &object)
{
    CGnTraceScope trace(&traceGetObject);
    if (!(identifier.getNavId() == m_identifier.getNavId())) {
        GN_ASSERT(&traceGetObject, GnWarning, 166, s_identifierGetNavIdMIdentifierGetNavId, (s_requestNavIdDoesNotMatchTo, identifier.getNavId(), m_identifier.getNavId()));
        object.clear();
        return 0;
    }
    if (m_identifier == identifier) {
        object.set(this);
        return 0;
    }
    for (unsigned index = 0; index < m_tripAmount; index++) {
        m_trips[index]->GetObject(identifier, object);
        if (object.isValid())
            return 0;
    }
    object.clear();
    return 0;
}

unsigned CGdbMrdRoot::GetChangedObject(CGdbMrdObjectPointer &object)
{
    CGnTraceNull trace;
    if (m_change.m_flags) {
        object.set(this);
        return 0;
    }
    for (unsigned index = 0; index < m_tripAmount; index++) {
        m_trips[index]->GetChangedObject(object);
        if (object.isValid())
            return 0;
    }
    object.clear();
    return 0;
}

unsigned CGdbMrdRoot::BeginProcess(int subtree, unsigned)
{
    CGnTraceScope trace(&traceBeginProcess);
    switch (m_state) {
    case StateIdle:
        if (!subtree) {
            m_state = StateBegin;
            return 0;
        }
        GN_ASSERT(&traceBeginProcess, GnError, 337, s_false, (s_subtreeIsNotEmptyAtBegin));
        return 0x80000000;
    case StateReady:
        if (!subtree) {
            m_state = StateBegin;
        } else {
            m_state = StateSubtree;
            for (unsigned index = 0; index < m_tripAmount; index++)
                m_trips[index]->BeginProcess(false, 0);
        }
        return 0;
    default:
        GN_ASSERT(&traceBeginProcess, GnWarning, 370, s_false, (s_defaultCaseInSwitchStatement));
        return 0x80000000;
    }
}

unsigned CGdbMrdRoot::AbortProcess()
{
    CGnTraceScope trace(&traceAbortProcess);
    switch (m_state) {
    case StateIdle:
    case StateBegin:
        m_change.m_flags |= 32;
        m_state = StateReady;
        return 0;
    case StateSubtree:
        for (unsigned index = 0; index < m_tripAmount; index++)
            m_trips[index]->AbortProcess();
        m_change.m_offset = 0;
        m_change.m_flags |= 40;
        m_state = StateReady;
        return 0;
    default:
        GN_ASSERT(&traceAbortProcess, GnWarning, 522, s_false, (s_defaultCaseInSwitch));
        return 0x80000000;
    }
}

unsigned CGdbMrdRoot::EndProcess(int &processed)
{
    CGnTraceScope trace(&traceEndProcess);
    switch (m_state) {
    case StateBegin:
        m_state = StateReady;
        processed = false;
        return 0;
    case StateProcessed:
        m_change.m_flags &= ~48;
        m_state = StateReady;
        processed = true;
        return 0;
    case StateSubtree: {
        unsigned index = 0;
        while (index < m_tripAmount) {
            int isTripProcessed;
            m_trips[index]->EndProcess(isTripProcessed);
            if (!isTripProcessed) {
                m_trips[index]->Destroy();
                m_tripAmount--;
                for (unsigned next = index; next < m_tripAmount; next++)
                    m_trips[next] = m_trips[next + 1];
                m_trips[m_tripAmount].clear();
            } else {
                index++;
            }
        }
        m_change.m_flags &= ~72;
        m_state = StateReady;
        processed = true;
        return 0;
    }
    default:
        GN_ASSERT(&traceEndProcess, GnWarning, 611, s_false, (s_defaultCaseInSwitch));
        return 0x80000000;
    }
}

void CGdbMrdRoot::Reset()
{
    CGnTraceNull trace;
    while (m_tripAmount) {
        m_trips[m_tripAmount - 1]->Destroy();
        m_trips[--m_tripAmount] = CGdbMrdObjectPointer();
    }
    m_index = 0;
    m_state = StateIdle;
    m_change.m_flags = 32;
    m_change.m_offset = 0;
}

void CGdbMrdRoot::Dump()
{
    CGnTraceScope trace(&traceDump);
    char text[48];
    GN_TRACE(&traceDump, GnInfo, (s_mrdRootIdentifierIndexChangeOffset, m_identifier.toString(text), m_index, m_change.m_flags, m_change.m_offset));
    for (unsigned index = 0; index < m_tripAmount; index++) {
        m_trips[index]->Dump();
    }
}

unsigned CGdbMrdRoot::DeleteObject(const CRouteIdentifier &identifier)
{
    CGnTraceNull trace;
    unsigned index;
    for (index = 0; index < m_tripAmount; index++) {
        if (identifier == m_trips[index]->m_identifier) {
            m_trips[index]->Destroy();
            m_tripAmount--;
            for (; index < m_tripAmount; index++)
                m_trips[index] = m_trips[index + 1];
            m_trips[m_tripAmount].clear();
            return 0;
        }
    }
    for (index = 0; index < m_tripAmount; index++)
        m_trips[index]->DeleteObject(identifier);
    return 0;
}

extern const CGnTraceContext traceGetObjects __asm__("d_098241a4");
extern const char s_objects[] __asm__("s_09823d80");
extern const char s_noObjects[] __asm__("s_09823d90");

static inline int isPresent(const void *data) { return data != 0; }
static inline int isLess(unsigned first, unsigned second) { return first < second; }
static inline int isRequested(unsigned type, unsigned own) { return type == own || type == (unsigned)CGdbMrdObject::AllObjectTypes; }

unsigned CGdbMrdRoot::GetObjects(unsigned type, CGdbMrdObjectPointer *objects, unsigned maximumAmount, unsigned &amount)
{
    CGnTraceScope trace(&traceGetObjects);
    if (!objects)
        GN_ASSERT(&traceGetObjects, GnError, 209, s_objects, (s_noObjects));
    if (isRequested(type, ObjectTypeRoot)) {
        if (isLess(amount, maximumAmount) & isPresent(objects))
            objects[amount].set(this);
        amount++;
    }
    for (unsigned index = 0; index < m_tripAmount; index++)
        m_trips[index]->GetObjects(type, objects, maximumAmount, amount);
    return 0;
}

void CGdbMrdRoot::Create(CGdb *gdb, CGdbMrdObjectPointer &root, unsigned char navId)
{
    CGnTraceNull trace;
    root.clear();
    CGdbMrdRoot *object = new (gdb->getManagement(), 0) CGdbMrdRoot;
    if (object) {
        object->m_gdb = gdb;
        object->m_identifier = CRouteIdentifier(navId);
        object->m_index = 0;
        object->m_state = StateIdle;
        object->m_change.m_flags = 32;
        object->m_change.m_offset = 0;
        
        for (unsigned index = 0; index < MaximumTripAmount; index++)
            object->m_trips[index] = CGdbMrdObjectPointer();
        object->m_tripAmount = 0;
        root.set(object);
    }
}

void CGdbMrdRoot::Destroy()
{
    CGnTraceNull trace;
    m_state = StateDestroyed;
    while (m_tripAmount) {
        m_trips[m_tripAmount - 1]->Destroy();
        m_trips[--m_tripAmount] = CGdbMrdObjectPointer();
    }
    m_gdb = 0;
    m_identifier = CRouteIdentifier();
    m_index = 0;
    m_change.m_flags = 0;
    m_change.m_offset = 0;
}
