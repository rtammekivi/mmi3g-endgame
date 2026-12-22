/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN20CISLitTilesReferenceC1ERKS_=0x08cdd418 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _Z10hbListCopyI15SGElementHandleEvPT_PKS1_i=0x08c87e2c _ZN7CHBListI15SGElementHandleE6insertEiiPKS0_=0x08c9e188 _ZNK7CHBListI15SGElementHandleEixEi=0x08c9da88 _ZN7CHBListIiE6insertEiiPKi=0x0806bdc8 memcpy=0x08049910 */
#include "CGLitController.h"

template <> void hbListCopy(SGElementHandle *to, const SGElementHandle *from, int n);
template <> const SGElementHandle &CHBList<SGElementHandle>::operator[](int i) const;
template <> void CHBList<int>::insert(int index, int n, const int *values);

inline int makeLayerHandle(unsigned type, unsigned char database, unsigned short layer)
{
    return type << 24 | database << 16 | layer;
}

void CGLitController::getElementIds(const CHBList<SGElementHandle> &handles, CHBList<int> &ids)
{
    CGnTraceNull trace;
    int first = -1;
    int last = -1;
    for (int i = 0; i < handles.count(); i++) {
        if (handles[i].m_type == 6) {
            if (first < 0)
                first = i;
            last = i;
        }
    }
    bool none = first < 0 || first > last;
    if (none)
        return;
    CHeapLock lock(m_mutex);
    for (unsigned char i = 0; i < m_databaseAmount; i++) {
        CISLitTilesReference litTiles(m_databases[i].m_litTiles);
        if (litTiles.isValid()) {
            for (unsigned short layer = 0; layer < getLayerAmount(litTiles.get()); layer++) {
                unsigned short start = 0;
                bool found = false;
                int n;
                do {
                    unsigned short classes[50];
                    n = getElementClasses(litTiles.get(), layer, 50, classes, start);
                    if (n > 0) {
                        start += n;
                        for (int j = 0; j < n && !found; j++) {
                            for (int k = first; k <= last && !found; k++) {
                                if (handles[k].m_type == 6) {
                                    if (handles[k].m_class < 0)
                                        found = true;
                                    else if ((unsigned short)handles[k].m_class == classes[j])
                                        found = true;
                                }
                            }
                        }
                    }
                } while (n > 0 && !found);
                if (found) {
                    int id = makeLayerHandle(4, i, m_databases[i].m_firstLayer + layer);
                    ids.insert(ids.count(), 1, &id);
                }
            }
        }
    }
}

void CGLitController::getElementHandles(unsigned layer, CHBList<SGElementHandle> &handles)
{
    CGnTraceNull trace;
    CHeapLock lock(m_mutex);
    GN_DEBUG();
    int index = findDatabaseForLayerHandle(layer);
    if (index >= 0 && index < m_databaseAmount && m_databases[index].m_litTiles.isValid()) {
        CISLitTilesReference litTiles(m_databases[index].m_litTiles);
        unsigned layerIndex = layer & 0xffff;
        if (layerIndex < getLayerAmount(litTiles.get())) {
            CGnTraceNull request;
            GN_DEBUG();
            unsigned short start = 0;
            int n;
            do {
                unsigned short classes[50];
                n = getElementClasses(litTiles.get(), layerIndex, 50, classes, start);
                start += n;
                for (int i = 0; i < n; i++) {
                    SGElementHandle handle;
                    handle.m_type = 6;
                    handle.m_class = classes[i];
                    handle.m_4 = -1;
                    handle.m_6 = -1;
                    handles.insert(handles.count(), 1, &handle);
                }
            } while (n > 0);
        }
    }
}

template void CHBList<SGElementHandle>::insert(int index, int n, const SGElementHandle *values);
