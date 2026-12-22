/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
#include "COrionContainerObject.h"

extern const CGnTraceContext traceCreateObjects __asm__("d_0982a944");
extern const char s_status[] __asm__("s_09829bb4");
extern const char s_createCompositeFailed[] __asm__("s_09829f00");

Bool COrionContainerObject::createObjects(SOrionContainerObjectCreation &creation)
{
    CGnTraceScope trace(&traceCreateObjects);
    UInt32 *index = reinterpret_cast<UInt32 *>(data() + creation.m_objectIndexOffset);
    char *next = data() + creation.m_objectOffset;
    if (creation.m_container->m_version.m_major == 4 && creation.m_container->m_version.m_minor > 3)
        *index++ = 0;
    for (UInt16 i = 0; i < creation.m_compositeAmount; i++) {
        SOrionComposite *composite = creation.m_composites[i];
        if (composite->m_matchState == MatchState_Matched && composite->m_kind == CompositeKind_Table) {
            SOrionContainerTable *table =
                reinterpret_cast<SOrionContainerTable *>(data() + composite->m_table->m_offset);
            table->m_index = reinterpret_cast<char *>(index) - data();
            for (UInt32 amount = composite->m_objectAmount; amount; amount--) {
                char *created = 0;
                if (!createComposite(composite, created, next)) {
                    GN_ASSERT(&traceCreateObjects, GnError, 0xca4, s_status, (s_createCompositeFailed));
                    return false;
                }
                *index = created - data();
                index++;
            }
        }
    }
    creation.m_size = next - data();
    checkCreation(creation);
    return true;
}
