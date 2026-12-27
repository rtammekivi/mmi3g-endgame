/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN18CHeapObjectPointerD2Ev=0x08cc48ec strcpy=0x08048cd0 _ZN13CGdbMrdObjectC2EhP22CHeapObjectBasePointer=0x08cbef74 _ZN13CGdbMrdObjectD2Ev=0x08cbefbc _ZN11CGdbMrdTripC1Ev=0x08cc37f4 _ZN11CGdbMrdTripD1Ev=0x08cc37a0 _ZN11CGdbMrdTripD0Ev=0x08cc3744 _ZTV11CGdbMrdTrip=0x09826588 */
#include "CGdbMrdTrip.h"
#include "CGdb.h"
#include "CGnTrace.h"

extern "C" char *strcpy(char *target, const char *source);

extern const CGnTraceContext traceGetObject __asm__("d_09826da4");
extern const CGnTraceContext traceGetChangedObject __asm__("d_09826dbc");
extern const CGnTraceContext traceBeginProcess __asm__("d_09826dc8");
extern const CGnTraceContext traceDeleteObject __asm__("d_09826df8");
extern const CGnTraceContext traceDump __asm__("d_09826de0");
extern const CGnTraceContext traceAbortProcess __asm__("d_09826dd4");
extern const CGnTraceContext traceCreate __asm__("d_09826e10");
extern const CGnTraceContext traceEndProcess __asm__("d_09826dec");
extern const char s_mrdTrip[] __asm__("s_098269c8");
extern const char s_identifierGetNavIdMIdentifierGetNavId[] __asm__("s_098266b4");
extern const char s_requestNavIdDoesNotMatchTo[] __asm__("s_098266e4");
extern const char s_trMWayPointerNULL1[] __asm__("s_0982671c");
extern const char s_trMWayPointerNULL2[] __asm__("s_09826830");
extern const char s_trMWayPointerNULL4[] __asm__("s_09826894");
extern const char s_false[] __asm__("s_098268b4");
extern const char s_defaultCaseInSwitch[] __asm__("s_098268bc");
extern const char s_trMWayPointerNULL3[] __asm__("s_09826aa0");
extern const char s_mrdTripIdentifierIndexChangeOffset[] __asm__("s_0982692c");
extern const char s_trMWayPointerNULL[] __asm__("s_09826970");
extern const char s_trMWayPointerNULL7[] __asm__("s_098268f8");
extern const char s_rootPointerIsNotNull[] __asm__("s_09826b8c");
extern const char s_rootNodeNotExistent[] __asm__("s_09826ba4");
extern const char s_equalNavIds[] __asm__("s_09826bbc");
extern const char s_creatingNodeSNavIdDoesNot[] __asm__("s_09826bc8");
extern const char s_mWayLimit1MWayAmount[] __asm__("s_09826a38");

CGdbMrdTrip::CGdbMrdTrip() : CGdbMrdObject(30, 0), m_wayAmount(0), m_currentWay(-1)
{
    CGnTraceNull trace;
}

CGdbMrdTrip::~CGdbMrdTrip()
{
    CGnTraceNull trace;
}

void CGdbMrdTrip::getDescription(char *description)
{
    CGnTraceNull trace;
    if (description)
        strcpy(description, s_mrdTrip);
}

unsigned CGdbMrdTrip::GetObject(const CRouteIdentifier &identifier, CGdbMrdObjectPointer &object)
{
    CGnTraceScope trace(&traceGetObject);
    if (!(identifier.getNavId() == m_identifier.getNavId())) {
        GN_ASSERT(&traceGetObject, GnWarning, 185, s_identifierGetNavIdMIdentifierGetNavId, (s_requestNavIdDoesNotMatchTo, identifier.getNavId(), m_identifier.getNavId()));
        object.clear();
        return 0;
    }
    if (m_identifier == identifier) {
        object.set(this);
        return 0;
    }
    for (unsigned index = 0; index < m_wayAmount; index++) {
        if (!m_ways[index].m_object) {
            GN_TRACE(&traceGetObject, GnError, (s_trMWayPointerNULL1, index));
        } else {
            m_ways[index]->GetObject(identifier, object);
            if (object.isValid())
                return 0;
        }
    }
    object.clear();
    return 0;
}

unsigned CGdbMrdTrip::GetChangedObject(CGdbMrdObjectPointer &object)
{
    CGnTraceScope trace(&traceGetChangedObject);
    if (m_change.m_flags) {
        object.set(this);
        return 0;
    }
    for (unsigned index = 0; index < m_wayAmount; index++) {
        if (!m_ways[index].m_object) {
            GN_TRACE(&traceGetChangedObject, GnError, (s_trMWayPointerNULL2, index));
        } else {
            m_ways[index]->GetChangedObject(object);
            if (object.isValid())
                return 0;
        }
    }
    object.clear();
    return 0;
}

unsigned CGdbMrdTrip::BeginProcess(int subtree, unsigned)
{
    CGnTraceScope trace(&traceBeginProcess);
    switch (m_state) {
    case StateReady:
        if (!subtree) {
            m_state = StateBegin;
        } else {
            m_state = StateSubtree;
            m_currentWay = -1;
            for (unsigned index = 0; index < m_wayAmount; index++) {
                if (!m_ways[index].m_object)
                    GN_TRACE(&traceBeginProcess, GnError, (s_trMWayPointerNULL4, index));
                else
                    m_ways[index]->BeginProcess(false, 0);
            }
        }
        return 0;
    default:
        GN_ASSERT(&traceBeginProcess, GnWarning, 408, s_false, (s_defaultCaseInSwitch));
        return 0x80000000;
    }
}

unsigned CGdbMrdTrip::DeleteObject(const CRouteIdentifier &identifier)
{
    CGnTraceScope trace(&traceDeleteObject);
    for (unsigned index = 0; index < m_wayAmount; index++) {
        if (!m_ways[index].m_object) {
            GN_TRACE(&traceDeleteObject, GnError, (s_trMWayPointerNULL3, index));
        } else if (identifier == m_ways[index]->m_identifier) {
            m_ways[index]->Destroy();
            m_wayAmount--;
            for (; index < m_wayAmount; index++)
                m_ways[index] = m_ways[index + 1];
            m_ways[m_wayAmount].clear();
            return 0;
        }
    }
    return 0;
}

void CGdbMrdTrip::Dump()
{
    CGnTraceScope trace(&traceDump);
    char text[48];
    GN_TRACE(&traceDump, GnInfo, (s_mrdTripIdentifierIndexChangeOffset, m_identifier.toString(text), m_index, m_change.m_flags, m_change.m_offset));
    for (unsigned index = 0; index < m_wayAmount; index++) {
        if (!m_ways[index].m_object)
            GN_TRACE(&traceDump, GnInfo, (s_trMWayPointerNULL, index));
        else
            m_ways[index]->Dump();
    }
}

unsigned CGdbMrdTrip::AbortProcess()
{
    CGnTraceScope trace(&traceAbortProcess);
    switch (m_state) {
    case StateIdle:
    case StateBegin: {
        TIsGdbMrdChange change;
        change.m_flags = 8;
        change.m_offset = 0;
        m_root->AddChange(change);
        m_change.m_flags |= 32;
        m_state = StateReady;
        return 0;
    }
    case StateSubtree:
        for (unsigned index = 0; index < m_wayAmount; index++) {
            if (!m_ways[index].m_object)
                GN_TRACE(&traceAbortProcess, GnError, (s_trMWayPointerNULL7, index));
            else
                m_ways[index]->AbortProcess();
        }
        m_currentWay = -1;
        m_change.m_offset = 0;
        m_change.m_flags |= 40;
        m_state = StateReady;
        return 0;
    default:
        GN_ASSERT(&traceAbortProcess, GnWarning, 615, s_false, (s_defaultCaseInSwitch));
        return 0x80000000;
    }
}

void CGdbMrdTrip::Create(const CRouteIdentifier &identifier, const CGdbMrdObjectPointer &root, CGdb &gdb,
                         CGdbMrdObjectPointer &tripPointer)
{
    CGnTraceScope trace(&traceCreate);
    tripPointer.clear();
    if (!root.m_object) {
        GN_ASSERT(&traceCreate, GnError, 84, s_rootPointerIsNotNull, (s_rootNodeNotExistent));
        return;
    }
    if (!identifier.equalNavIds(root->m_identifier)) {
        GN_ASSERT(&traceCreate, GnError, 94, s_equalNavIds,
                  (s_creatingNodeSNavIdDoesNot, identifier.getNavId(), root->m_identifier.getNavId()));
        return;
    }
    CGdbMrdTrip *trip = new (gdb.getManagement(), 0) CGdbMrdTrip;
    if (!trip)
        return;
    trip->initialise(&gdb, identifier);
    trip->m_root = root;
    for (unsigned index = 0; index < MaximumWayAmount; index++)
        trip->m_ways[index] = CGdbMrdObjectPointer();
    trip->m_wayAmount = 0;
    trip->m_currentWay = -1;
    tripPointer.set(trip);
}

unsigned CGdbMrdTrip::EndProcess(int &processed)
{
    CGnTraceScope trace(&traceEndProcess);
    CGnTraceNull nullTrace;
    switch (m_state) {
    case StateBegin:
        m_state = StateReady;
        processed = 0;
        return 0;
    case StateProcessed:
        m_change.m_flags &= ~48;
        m_state = StateReady;
        processed = 1;
        return 0;
    case StateSubtree: {
        unsigned index = 0;
        while (index < m_wayAmount) {
            if (m_ways[index].m_object) {
                int isWayProcessed;
                m_ways[index]->EndProcess(isWayProcessed);
                if (!isWayProcessed) {
                    m_ways[index]->Destroy();
                    m_wayAmount--;
                    for (unsigned next = index; next < m_wayAmount; next++)
                        m_ways[next] = m_ways[next + 1];
                    m_ways[m_wayAmount].clear();
                } else {
                    index++;
                }
            }
        }
        if ((unsigned char)m_currentWay + 1 != m_wayAmount)
            GN_ASSERT(&traceEndProcess, GnError, 699, s_false, (s_mWayLimit1MWayAmount));
        m_change.m_flags &= ~72;
        m_state = StateReady;
        processed = 1;
        return 0;
    }
    default:
        GN_ASSERT(&traceEndProcess, GnWarning, 716, s_false, (s_defaultCaseInSwitch));
        return 0x80000000;
    }
}

extern const CGnTraceContext traceGetObjects __asm__("d_09826db0");
extern const char s_objects[] __asm__("s_098267b4");
extern const char s_noObjects[] __asm__("s_098267c4");

static inline int isPresent(const void *data) { return data != 0; }
static inline int isLess(unsigned first, unsigned second) { return first < second; }
static inline int isRequested(unsigned type, unsigned own) { return type == own || type == (unsigned)CGdbMrdObject::AllObjectTypes; }

unsigned CGdbMrdTrip::GetObjects(unsigned type, CGdbMrdObjectPointer *objects, unsigned maximumAmount, unsigned &amount)
{
    CGnTraceScope trace(&traceGetObjects);
    if (!objects)
        GN_ASSERT(&traceGetObjects, GnError, 236, s_objects, (s_noObjects));
    if (isRequested(type, ObjectTypeTrip)) {
        if (isLess(amount, maximumAmount) & isPresent(objects))
            objects[amount].set(this);
        amount++;
    }
    for (unsigned index = 0; index < m_wayAmount; index++)
        m_ways[index]->GetObjects(type, objects, maximumAmount, amount);
    return 0;
}

extern const CGnTraceContext traceDestroy __asm__("d_09826e04");
extern const char s_text[] __asm__("s_09826ad8");

void CGdbMrdTrip::Destroy()
{
    CGnTraceScope trace(&traceDestroy);
    m_state = StateDestroyed;
    while (m_wayAmount) {
        if (m_ways[m_wayAmount - 1].isValid())
            m_ways[m_wayAmount - 1]->Destroy();
        else
            GN_TRACE(&traceDestroy, GnError, (s_text, m_wayAmount - 1));
        m_ways[--m_wayAmount] = CGdbMrdObjectPointer();
    }
    m_currentWay = -1;
    m_gdb = 0;
    m_identifier = CRouteIdentifier();
    m_index = 0;
    m_change.m_flags = 0;
    m_change.m_offset = 0;
    m_root = CGdbMrdObjectPointer();
    
}
