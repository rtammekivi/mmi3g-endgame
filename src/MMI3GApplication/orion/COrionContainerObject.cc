/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZTV21COrionContainerObject=0x09829b08 _ZN21COrionContainerObjectC1ER14COrionDatabaseP11COrionIndexP22CHeapObjectBasePointer=0x08ce1f70 _ZN21COrionContainerObjectD1Ev=0x08ce1fa4 _ZN21COrionContainerObjectD0Ev=0x08ce1fd4 _ZN21COrionContainerObject14getDescriptionEPc=0x08ce29f0 strcpy=0x08048cd0 memcpy=0x08049910 */
#include "COrionContainerObject.h"

extern "C" char *strcpy(char *target, const char *source);

extern const CGnTraceContext traceReadString __asm__("d_0982a914");
extern const CGnTraceContext traceReadBinary __asm__("d_0982a920");
extern const char s_container[] __asm__("s_09829f60");
extern const char s_closingBracket[] __asm__("s_09829f74");

COrionContainerObject::COrionContainerObject(COrionDatabase &database, COrionIndex *parent,
                                             CHeapObjectBasePointer *basePointer)
    : CHeapObject(Type, basePointer), m_database(&database), m_parent(parent)
{
    CGnTraceNull trace;
}

COrionContainerObject::~COrionContainerObject()
{
    CGnTraceNull trace;
    if (m_parent) {
        m_parent->m_childAmount--;
        m_parent = 0;
    }
}

Bool COrionContainerObject::readString(SOrionContainerObjectCreation &creation)
{
    CGnTraceScope trace(&traceReadString);
    creation.m_stringOffset = creation.m_size;
    if (creation.m_stringSize) {
        const UInt8 *source = creation.m_data + creation.m_descriptionSize + creation.m_tableSize;
        memcpy(data() + creation.m_size, source, creation.m_stringSize);
    }
    creation.m_size += creation.m_stringSize;
    return true;
}

Bool COrionContainerObject::readBinary(SOrionContainerObjectCreation &creation)
{
    CGnTraceScope trace(&traceReadBinary);
    creation.m_binaryOffset = creation.m_size;
    if (creation.m_binarySize) {
        const UInt8 *source =
            creation.m_data + creation.m_descriptionSize + creation.m_tableSize + creation.m_stringSize;
        memcpy(data() + creation.m_size, source, creation.m_binarySize);
    }
    creation.m_size += creation.m_binarySize;
    return true;
}

void COrionContainerObject::getDescription(char *description)
{
    CGnTraceNull trace;
    if (description) {
        strcpy(description, s_container);
        memcpy(description + 16, header().m_name.m_text, header().m_name.m_length);
        strcpy(description + header().m_name.m_length + 16, s_closingBracket);
    }
}
