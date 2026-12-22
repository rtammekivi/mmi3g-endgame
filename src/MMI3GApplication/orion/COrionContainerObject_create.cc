/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: _ZN26CHeapLoadableMemoryPointerD1Ev=0x08cc48ec _ZN29SOrionContainerObjectCreationC1ER14COrionDatabaseR26CHeapLoadableMemoryPointer=0x08ce40fc _ZN21COrionContainerObjectC1ER14COrionDatabaseP11COrionIndexP22CHeapObjectBasePointer=0x08ce1f70 memcpy=0x08049910 */
#include "COrionContainerObject.h"

enum { Compression_None = 1 };

extern const CGnTraceContext traceCreate __asm__("d_0982ad94");
extern const char s_status[] __asm__("s_09829bb4");
extern const char s_uncompressionFailed[] __asm__("s_0982a72c");
extern const char s_parsingFailed[] __asm__("s_0982a744");
extern const char s_matchingFailed[] __asm__("s_0982a754");
extern const char s_canNotInstantiate[] __asm__("s_0982a764");
extern const char s_object[] __asm__("s_0982a79c");
extern const char s_canNotInstantiateContent[] __asm__("s_0982a7b8");
extern const char s_calculateOffsetsFailed[] __asm__("s_0982a7e4");
extern const char s_createTablesFailed[] __asm__("s_0982a800");
extern const char s_createDescriptionsFailed[] __asm__("s_0982a818");
extern const char s_createObjectsFailed[] __asm__("s_0982a834");
extern const char s_readStringFailed[] __asm__("s_0982a84c");
extern const char s_readBinaryFailed[] __asm__("s_0982a864");
extern const char s_sizeExceeded[] __asm__("s_0982a87c");
extern const char s_sizeSufficient[] __asm__("s_0982a8a4");

Bool COrionContainerObject::create(CHeapLoadableMemoryPointer &memory, COrionDatabase &database,
                                   COrionIndex *parent, CHeapObjectBasePointer *basePointer,
                                   COrionContainerObject *&object)
{
    CGnTraceScope trace(&traceCreate);
    SOrionContainerObjectCreation creation(database, memory);
    do {
        if (creation.m_container->m_compression == Compression_None) {
            creation.m_data = creation.m_container->m_data;
        } else if (!uncompress(creation, database, memory)) {
            GN_ASSERT(&traceCreate, GnError, 0x242, s_status, (s_uncompressionFailed));
            break;
        }
        if (!parseDescriptions(creation)) {
            GN_ASSERT(&traceCreate, GnError, 0x24c, s_status, (s_parsingFailed));
            break;
        }
        if (!matchDescriptions(creation)) {
            GN_ASSERT(&traceCreate, GnError, 0x255, s_status, (s_matchingFailed));
            break;
        }
        object = new (database.m_management, creation.m_maximumSize)
            COrionContainerObject(database, parent, basePointer);
        if (!object) {
            GN_ASSERT(&traceCreate, GnError, 0x25e, s_object, (s_canNotInstantiate, creation.m_maximumSize));
            break;
        }
        do {
            SOrionContainerData &data = object->header();
            if (!creation.m_content->create(&data)) {
                GN_ASSERT(&traceCreate, GnError, 0x26a, s_status, (s_canNotInstantiateContent));
                break;
            }
            data.m_name.assign(creation.m_name);
            data.m_identifier = creation.m_container->m_identifier;
            data.m_objectIndexOffset = creation.m_objectIndexOffset;
            if (!object->calculateOffsets(creation)) {
                GN_ASSERT(&traceCreate, GnError, 0x277, s_status, (s_calculateOffsetsFailed));
                break;
            }
            if (!object->createTables(creation)) {
                GN_ASSERT(&traceCreate, GnError, 0x280, s_status, (s_createTablesFailed));
                break;
            }
            if (!object->createDescriptions(creation)) {
                GN_ASSERT(&traceCreate, GnError, 0x289, s_status, (s_createDescriptionsFailed));
                break;
            }
            if (!object->createObjects(creation)) {
                GN_ASSERT(&traceCreate, GnError, 0x292, s_status, (s_createObjectsFailed));
                break;
            }
            if (!object->readString(creation)) {
                GN_ASSERT(&traceCreate, GnError, 0x29b, s_status, (s_readStringFailed));
                break;
            }
            data.m_stringOffset = creation.m_stringOffset;
            if (!object->readBinary(creation)) {
                GN_ASSERT(&traceCreate, GnError, 0x2a6, s_status, (s_readBinaryFailed));
                break;
            }
            data.m_binaryOffset = creation.m_binaryOffset;
            if (creation.m_size > creation.m_maximumSize)
                GN_ASSERT(&traceCreate, GnFatal, 0x2ad, s_sizeSufficient,
                          (s_sizeExceeded, creation.m_size, creation.m_maximumSize));
            object->shrinkTo(creation.m_size + sizeof(COrionContainerObject), database.m_management);
            return true;
        } while (false);
        delete object;
    } while (false);
    return false;
}
