/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: memcpy=0x08049910 memcmp=0x0804b44c _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN7CHBListIyEixEi=0x08407628 _ZN7CHBListI17SGSingleContainerE6insertEiiPKS0_=0x08c8e500 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGAtlasTasks.h"
#include "COrionDatabaseDescription.h"

extern const CGnTraceContext traceExecute __asm__("d_0980c180");
extern const char textMap[] __asm__("s_0980bfd4");
extern const char textImage[] __asm__("s_0980bfd8");
extern const char textSoarTerrain[] __asm__("s_0980bfe0");
extern const char textInvalidSize[] __asm__("s_0980bfec");
extern const char textSizeValid[] __asm__("s_0980c024");
extern const char textUnknownName[] __asm__("s_0980c038");
extern const char textNotFound[] __asm__("s_0980c08c");
extern const char textResult[] __asm__("s_0980c0e4");
extern const char textDelayed[] __asm__("s_0980c138");

double getThreadSeconds() __asm__("FUN_080b554c");
bool getContainer(CHeapObject *database, unsigned long long handle, CHeapReference &reference, int wait)
    __asm__("FUN_08ce0a78");

template <> unsigned long long &CHBList<unsigned long long>::operator[](int i);
template <> void CHBList<SGSingleContainer>::insert(int index, int n, const SGSingleContainer *values);

struct COrionContainerData {
    int m_0;
    COrionName m_name;
};

struct COrionContainerObject : public CHeapObject {
    COrionContainerObject();

    int m_28[2];
    COrionContainerData m_data;
};

struct CSoarTerrainObject : public CHeapObject {
    CSoarTerrainObject();

    int m_28[11];
    unsigned m_containerSize;
};

inline int getContainer(CHeapObject *database, const unsigned long long &handle, CHeapReference &reference)
{
    return getContainer(database, handle, reference, 1);
}

class COrionContainerReference : public CHeapReference {
public:
    int isValid() const { return m_object != 0; }
    COrionContainerObject *get() const { return static_cast<COrionContainerObject *>(m_object); }
};

bool CGAtlasGetContainerTask::execute()
{
    CGnTraceScope trace(&traceExecute);
    double seconds = getSeconds();
    double threadSeconds = getThreadSeconds();
    unsigned type = m_layer >> 24;
    for (int i = 0; i < m_handles.count(); i++) {
        COrionContainerReference reference;
        if (getContainer(m_database->m_database.m_object, m_handles[i], reference) && reference.isValid()) {
            const char *data = (const char *)&reference.get()->m_data;
            COrionName name = reference.get()->m_data.m_name;
            if (name == textMap) {
                if (type == 8) {
                    reference->addReference();
                    SGSingleContainer container;
                    container.m_type = 8;
                    container.m_offset = data - (const char *)m_controller->m_server->m_heapBase;
                    container.m_layer = m_database->m_index << 16 | 0x9000000;
                    m_containers.insert(m_containers.count(), 1, &container);
                    m_result = true;
                }
            } else if (name == textImage) {
                if (type == 9) {
                    reference->addReference();
                    SGSingleContainer container;
                    container.m_type = 9;
                    container.m_offset = data - (const char *)m_controller->m_server->m_heapBase;
                    m_containers.insert(m_containers.count(), 1, &container);
                    m_result = true;
                }
            } else if (name == textSoarTerrain) {
                if (type == 11) {
                    reference->addReference();
                    unsigned size = static_cast<CSoarTerrainObject *>(m_database->m_soarTerrain.m_object)->m_containerSize;
                    if (!(size > 0))
                        GN_ASSERT(&traceExecute, GnError, 197, textSizeValid, (textInvalidSize, size));
                    SGSingleContainer container;
                    container.m_type = 11;
                    container.m_offset = data - (const char *)m_controller->m_server->m_heapBase;
                    container.m_position = (m_handles[i] & 0x0fffffffffffffffULL) * size;
                    container.m_size = size;
                    m_containers.insert(m_containers.count(), 1, &container);
                    m_result = true;
                }
            } else {
                GN_TRACE(&traceExecute, GnInfo,
                         (textUnknownName, m_layer, getHigh(m_handles[i]), getLow(m_handles[i])));
            }
        } else {
            GN_TRACE(&traceExecute, GnInfo, (textNotFound, m_layer, getHigh(m_handles[i]), getLow(m_handles[i])));
        }
    }
    if (m_result) {
        CGnTimeText text;
        CGnTimeText threadText;
        seconds = getSeconds() - seconds;
        threadSeconds = getThreadSeconds() - threadSeconds;
        GN_TRACE(&traceExecute, GnInfo,
                 (textResult, m_layer, getHigh(m_handles[0]), getLow(m_handles[0]), m_handles.count(),
                  formatTime(seconds, text), formatTime(threadSeconds, threadText)));
    } else {
        delayThread(500);
        GN_TRACE(&traceExecute, GnInfo, (textDelayed));
    }
    return true;
}
