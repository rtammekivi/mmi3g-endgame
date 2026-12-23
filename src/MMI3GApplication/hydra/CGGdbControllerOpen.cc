/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZNK9CHBString3midEi=0x0807923c _ZN9CHBStringD1Ev=0x08077774 stricmp=0x0804a764 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 */
#include "CGGdbController.h"
#include "CGGdbRouteController.h"

extern const CGnTraceContext traceOpen __asm__("d_0980f184");
extern const char textExtension[] __asm__("s_0980ed5c");
extern const char textAddingFirst[] __asm__("s_0980ed64");
extern const char textSecondExtension[] __asm__("s_0980ed7c");
extern const char textAddingSecond[] __asm__("s_0980ed84");
extern const char textCanNotGetHeap[] __asm__("s_0980ed9c");
extern const char textHeapNotNull[] __asm__("s_0980edb0");
extern const char textCanNotCreateLoader[] __asm__("s_0980edc0");
extern const char textStatus[] __asm__("s_0980e750");
extern const char textAddingFile[] __asm__("s_0980edd8");
extern const char textNoLoader[] __asm__("s_0980edfc");
extern const char textLoaderNotNull[] __asm__("s_0980ee0c");
extern const char textIncomplete[] __asm__("s_0980ee28");
extern const char textAvailableSize[] __asm__("s_0980ee40");
extern const char textCanNotCreateDatabase[] __asm__("s_0980ee54");
extern const char textResultOk[] __asm__("s_0980ee68");
extern const char textOpenFailed[] __asm__("s_0980ee80");
extern const char textAreaStyle[] __asm__("s_0980ee98");
extern const char textLineStyle[] __asm__("s_0980eea4");
extern const char textPointStyle[] __asm__("s_0980eeb0");
extern const char textRoadIcon[] __asm__("s_0980eebc");
extern const char textNoBlobs[] __asm__("s_0980eec8");
extern const char textNoRasterBlob[] __asm__("s_0980eee0");
extern const char textNavigableRectangle[] __asm__("s_0980eef8");
extern const char textNoBounding[] __asm__("s_0980ef2c");
extern const char textCanNotLoadRasterBlob[] __asm__("s_0980ef60");
extern const char textRasterBlob[] __asm__("s_0980ef84");

extern "C" int stricmp(const char *a, const char *b);

enum { DatabaseOk = 0, DatabaseIncomplete = 5, RasterBlob = 9000 };

int createDatabase(CHeapManagement *heap, CGGdbDatabaseReference &database) __asm__("FUN_08cb117c");
int openDatabase(CGGdbDatabase *database, COrionLoader *loader, unsigned long long size) __asm__("FUN_08cb27dc");
int findBlob(CGGdbBlobTable *table, int type, int index) __asm__("FUN_08cb0dcc");
CHeapReference getBlob(CGGdbBlobTable *table, short index, int isWaiting) __asm__("FUN_08cb0b38");

bool CGGdbController::open(CGFileResource *const resource)
{
    CGnTraceScope trace(&traceOpen);
    CHBString extension = resource->m_name.mid(4);
    int resourceIndex;
    if (!stricmp(extension.c_str(), textExtension)) {
        GN_TRACE(&traceOpen, GnStatus, (textAddingFirst));
        resourceIndex = 0;
    } else if (!stricmp(extension.c_str(), textSecondExtension)) {
        resourceIndex = 1;
        GN_TRACE(&traceOpen, GnStatus, (textAddingSecond));
    } else {
        return false;
    }
    CHeapManagement *heap = m_server->m_heapManagement;
    if (!heap) {
        GN_ASSERT(&traceOpen, GnError, 313, textHeapNotNull, (textCanNotGetHeap));
        return false;
    }
    int index = -1;
    lockMutex(&m_mutex);
    for (int i = 0; i < m_databaseAmount & index < 0; i++) {
        if (m_databases[i].m_loader.isValid()
            && m_databases[i].m_loader.get()->canAddResource(resource, (unsigned char)resourceIndex))
            index = i;
    }
    if (index < 0) {
        if (m_databaseAmount >= MaximumDatabaseAmount) {
            unlockMutex(&m_mutex);
            return false;
        }
        index = m_databaseAmount++;
        SGGdbDatabase &database = m_databases[index];
        database.m_loader.release();
        bool status = CGLoader::create(heap, database.m_loader);
        if (!status) {
            GN_ASSERT(&traceOpen, GnError, 347, textStatus, (textCanNotCreateLoader));
            unlockMutex(&m_mutex);
            return false;
        }
        database.m_loader.get()->addResource(resource, resourceIndex);
        database.m_loader.get()->setValid();
        database.m_state = SGGdbDatabase::Opening;
        database.m_requestCount = 0;
    } else {
        GN_TRACE(&traceOpen, GnStatus, (textAddingFile, resource->m_name.c_str(), index));
        m_databases[index].m_loader.get()->addResource(resource, resourceIndex);
    }
    unlockMutex(&m_mutex);
    SGGdbDatabase &database = m_databases[index];
    if (!database.m_loader.get()) {
        GN_ASSERT(&traceOpen, GnError, 369, textLoaderNotNull, (textNoLoader));
        return false;
    }
    unsigned long long size = database.m_loader.get()->getSize();
    if (size == 0) {
        GN_ASSERT(&traceOpen, GnWarning, 380, textAvailableSize, (textIncomplete));
        return true;
    }
    if (!createDatabase(heap, database.m_database)) {
        GN_ASSERT(&traceOpen, GnError, 388, textStatus, (textCanNotCreateDatabase));
        database.m_loader.release();
        return false;
    }
    int result = openDatabase(database.m_database.get(), database.m_loader.get(), size);
    if (result == DatabaseIncomplete) {
        GN_ASSERT(&traceOpen, GnWarning, 398, textResultOk, (textIncomplete));
        database.m_database.release();
        return true;
    }
    if (result != DatabaseOk) {
        GN_ASSERT(&traceOpen, GnError, 405, textResultOk, (textOpenFailed));
        database.m_database.release();
        database.m_loader.release();
        return false;
    }
    getStylesFromProperty(database.m_database, textAreaStyle, database.m_areaStyles);
    getStylesFromProperty(database.m_database, textLineStyle, database.m_lineStyles);
    getStylesFromProperty(database.m_database, textPointStyle, database.m_pointStyles);
    getStylesFromProperty(database.m_database, textRoadIcon, database.m_roadIcons);
    database.m_bounding.m_from.m_x = database.m_database.get()->getLeft();
    database.m_bounding.m_from.m_y = database.m_database.get()->getTop();
    database.m_bounding.m_to.m_x = database.m_database.get()->getRight();
    database.m_bounding.m_to.m_y = database.m_database.get()->getBottom();
    CGGdbBlobTable *blobs = database.m_database.get()->m_blobTable;
    if (!blobs) {
        GN_TRACE(&traceOpen, GnInfo, (textNoBlobs));
    } else {
        int blob = findBlob(blobs, RasterBlob, -1);
        if (blob < 0) {
            GN_TRACE(&traceOpen, GnInfo, (textNoRasterBlob));
        } else {
            GN_DEBUG();
            static_cast<CHeapReference &>(database.m_rasterBlob) = getBlob(blobs, blob, 1);
            if (database.m_rasterBlob.isValid()) {
                if (database.m_rasterBlob.getBounding(database.m_bounding))
                    GN_TRACE(&traceOpen, GnInfo,
                             (textNavigableRectangle, database.m_bounding.m_from.m_x, database.m_bounding.m_from.m_y,
                              database.m_bounding.m_to.m_x, database.m_bounding.m_to.m_y));
                else
                    GN_TRACE(&traceOpen, GnError, (textNoBounding));
            } else if (!database.m_rasterBlob.isValid()) {
                GN_ASSERT(&traceOpen, GnError, 449, textRasterBlob, (textCanNotLoadRasterBlob));
            }
        }
    }
    database.m_8 = (int)resource;
    database.m_state = SGGdbDatabase::Ready;
    m_changed = 1;
    if (m_routeController)
        m_routeController->checkProviders();
    return true;
}
