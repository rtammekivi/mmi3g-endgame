/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: _ZN22CHeapObjectPointerBaseC2EP22CHeapObjectBasePointer=0x08cc48b4 _ZN22CHeapObjectPointerBaseC2EP22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuePv=0x08cc48cc _ZN22CHeapObjectPointerBaseD2Ev=0x08cc48ec _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZTV11COrionIndex=0x09829830 _ZN11COrionIndexC1ER14COrionDatabasePS_P22CHeapObjectBasePointer=0x08ce15b8 _ZN11COrionIndexD1Ev=0x08ce15fc _ZN11COrionIndexD0Ev=0x08ce163c _ZN11COrionIndex14getDescriptionEPc=0x08ce19f8 _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 sprintf=0x0804bf58 */
#include "COrionHeapObjects.h"

extern "C" int sprintf(char *text, const char *format, ...);

extern const char s_description[] __asm__("s_09829a54");

COrionIndex::COrionIndex(COrionDatabase &database, COrionIndex *parent, CHeapObjectBasePointer *basePointer)
    : CHeapObject(Type, basePointer), m_database(&database), m_parent(parent), m_childAmount(0), m_kind(0),
      m_amount(0), m_offsets(0), m_children(0)
{
    CGnTraceNull trace;
}

COrionIndex::~COrionIndex()
{
    CGnTraceNull trace;
    if (m_parent) {
        m_parent->m_childAmount--;
        m_parent = 0;
    }
    m_childAmount = 0;
    m_kind = 0;
    m_amount = 0;
    m_offsets = 0;
    m_children = 0;
}

void COrionIndex::getDescription(char *description)
{
    CGnTraceNull trace;
    if (description)
        sprintf(description, s_description, m_childAmount);
}

Bool COrionIndex::getContainer(UInt64 container, COrionContainerPointer &pointer, Bool wait)
{
    CGnTraceNull trace;
    if (!m_amount)
        return false;
    if (m_kind == Kind_Index) {
        UInt32 first = 0;
        UInt32 range = m_amount;
        while (range > 1) {
            UInt32 half = range >> 1;
            UInt32 middle = first + half;
            range = half;
            if (m_offsets[middle] <= container)
                first = middle;
        }
        SOrionIndexChild *child = &m_children[first];
        COrionIndexPointer index;
        if (wait) {
            SOrionLoadContext context(child, this);
            index = COrionIndexPointer(&child->m_pointer, &m_database->m_indexLoader, m_database->m_management,
                                       &context);
        } else {
            index = COrionIndexPointer(&child->m_pointer);
        }
        if (!index.isNull())
            return index->getContainer(container, pointer, wait);
        return true;
    } else if (m_kind == Kind_Container) {
        UInt32 first = 0;
        UInt32 range = m_amount;
        do {
            UInt32 half = (range + 1) >> 1;
            UInt32 middle = first + half;
            if (middle < m_amount && m_offsets[middle] <= container)
                first = middle;
            range = half;
        } while (range > 1);
        if (m_offsets[first] == container) {
            SOrionIndexChild *child = &m_children[first];
            if (wait) {
                SOrionLoadContext context(child, this);
                pointer = COrionContainerPointer(&child->m_pointer, &m_database->m_containerLoader,
                                                 m_database->m_management, &context);
            } else {
                pointer = COrionContainerPointer(&child->m_pointer);
            }
            return true;
        }
        return false;
    }
    return false;
}
