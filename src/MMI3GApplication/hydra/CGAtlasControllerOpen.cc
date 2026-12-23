/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZNK9CHBString3midEi=0x0807923c _ZN9CHBStringD1Ev=0x08077774 stricmp=0x0804a764 memcmp=0x0804b44c _ZN14CHeapReferenceD1Ev=0x08cc48ec */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGAtlasController.h"
#include "COrionDatabaseDescription.h"

extern "C" int stricmp(const char *a, const char *b);

extern const CGnTraceContext traceOpen __asm__("d_0980b9f8");
extern const char textAtlasExtension[] __asm__("s_0980b44c");
extern const char textCanNotGetHeap[] __asm__("s_0980b454");
extern const char textHeapNotNull[] __asm__("s_0980b468");
extern const char textStatus[] __asm__("s_0980b1e0");
extern const char textCanNotCreateLoader[] __asm__("s_0980b478");
extern const char textDatabaseNotValid[] __asm__("s_0980b490");
extern const char textAtlas[] __asm__("s_0980b4a4");
extern const char textModelMismatch[] __asm__("s_0980b4ac");
extern const char textModelIsAtlas[] __asm__("s_0980b4c4");
extern const char textAddingResource[] __asm__("s_0980b4ec");
extern const char textCreatingSlot[] __asm__("s_0980b534");
extern const char textNoSlot[] __asm__("s_0980b57c");
extern const char textFalse[] __asm__("s_0980b5c4");
extern const char textCanNotOpenDatabase[] __asm__("s_0980b5cc");
extern const unsigned long long lastInvalidTimestamp __asm__("d_0980b5e4");

bool CGAtlasController::open(CGFileResource *resource)
{
    CGnTraceScope trace(&traceOpen);
    COrionDatabaseDescription description;
    CHeapManagement *heap;
    SGAtlasDatabase *database;
    bool isComplete;
    if (stricmp(resource->m_name.mid(6).c_str(), textAtlasExtension) != 0)
        goto rejected;
    heap = m_server->m_heapManagement;
    if (!heap) {
        GN_ASSERT(&traceOpen, GnError, 264, textHeapNotNull, (textCanNotGetHeap));
        goto rejected;
    }
    {
        CHeapReference loader;
        bool status = CGLoader::create(heap, loader);
        if (!status) {
            GN_ASSERT(&traceOpen, GnError, 278, textStatus, (textCanNotCreateLoader));
            goto rejected;
        }
        static_cast<CGLoader *>(loader.m_object)->addResource(resource, 0);
        status = getDatabaseDescription(heap, static_cast<CGLoader *>(loader.m_object), description);
        if (!status) {
            GN_ASSERT(&traceOpen, GnError, 289, textStatus, (textDatabaseNotValid));
            goto rejected;
        }
        if (description.m_model != textAtlas) {
            if (!(description.m_model == textAtlas) && isTraceEnabled(GnError))
                CGnTraceAssert(&traceOpen, GnError, 296, textModelIsAtlas).print(textModelMismatch);
            goto rejected;
        }
    }
    lockMutex(&m_mutex);
    for (unsigned char i = 0; i < MaximumDatabaseAmount; i++) {
        database = &m_databases[i];
        if (m_databases[i].m_state != SGAtlasDatabase::Closed
            && ((database->m_timestamp > lastInvalidTimestamp && database->m_timestamp == description.m_timestamp)
                || (database->m_timestamp <= lastInvalidTimestamp
                    && static_cast<CGLoader *>(m_databases[i].m_loader.m_object)->hasResource(resource)))) {
            GN_TRACE(&traceOpen, GnStatus,
                     (textAddingResource, resource->m_name.c_str(), i, description.m_resourceIndex));
            goto assigned;
        }
    }
    for (unsigned char i = 0; i < MaximumDatabaseAmount; i++) {
        database = &m_databases[i];
        if (m_databases[i].m_state == SGAtlasDatabase::Closed) {
            GN_TRACE(&traceOpen, GnStatus,
                     (textCreatingSlot, i, resource->m_name.c_str(), description.m_resourceIndex));
            goto created;
        }
    }
    GN_ASSERT(&traceOpen, GnError, 352, textFalse, (textNoSlot));
    goto failed;
created:
    database->m_state = SGAtlasDatabase::Opening;
    database->m_requestCount = 0;
    database->m_timestamp = description.m_timestamp;
    {
        bool status = CGLoader::create(heap, database->m_loader);
        if (!status) {
            GN_ASSERT(&traceOpen, GnError, 370, textStatus, (textCanNotCreateLoader));
            goto closed;
        }
    }
assigned:
    database->loader()->addResource(resource, description.m_resourceIndex);
    isComplete = database->m_state == SGAtlasDatabase::Opening
        && (database->m_timestamp <= lastInvalidTimestamp || database->loader()->getSize() == description.m_size);
    for (unsigned char i = 0; isComplete && i < description.m_resourceAmount; i++)
        isComplete &= database->loader()->getResource(i) != 0;
    if (isComplete) {
        bool status = openModules(heap, database);
        if (!status) {
            GN_ASSERT(&traceOpen, GnError, 395, textStatus, (textCanNotOpenDatabase));
            goto notOpened;
        }
        database->m_state = SGAtlasDatabase::Ready;
        m_changed = 1;
    }
    unlockMutex(&m_mutex);
    return true;
notOpened:
    database->m_loader.release();
closed:
    database->m_state = SGAtlasDatabase::Closed;
failed:
    unlockMutex(&m_mutex);
rejected:
    return false;
}
