/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN13CHBStringListC1Ev=0x080642b0 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN7CHBListI11CGLayerInfoEixEi=0x080b034c _ZN7CHBListI11CGLayerInfoE6resizeEiRKS0_=0x080b151c _ZNK7CHBListI16STrailCoordinateEixEi=0x08c84ebc _ZN19CTrailContainerListC1Ev=0x08c89990 _ZN19CTrailContainerListD1Ev=0x08c87d0c */
#include "CGTrailController.h"
#include "CGLayerInfo.h"

struct STrailCoordinate {
    int m_x;
    int m_y;
};

class CTrailCoordinateList : public CHBList<STrailCoordinate> {
};

struct STrailContainer {
    int m_layer;
    long long m_position;
    CGBoundingBox m_bounding;
    int m_count;
    int m_time;
};

class CTrailContainerList {
public:
    CTrailContainerList();
    ~CTrailContainerList();
    void insert(int index, int count, const STrailContainer *containers) __asm__("FUN_08c8f5d4");
    void append(const STrailContainer &container) { insert(m_count, 1, &container); }
    operator const CHydraIdList &() const { return *reinterpret_cast<const CHydraIdList *>(this); }

private:
    int m_count;
    int m_capacity;
    STrailContainer *m_data;
    STrailContainer m_default;
};

extern template struct CHBList<CGLayerInfo>;
extern template struct CHBList<STrailCoordinate>;

extern const CGTraceInfo areaInfo __asm__("d_098151a8");
extern const CGTraceInfo layerInfo __asm__("d_098151b4");

void CGTrailController::requestGetContainersInArea(int session, int context, int, const CTrailCoordinateList &area)
{
    CGTraceScope scope(&areaInfo);
    CGBoundingBox box;
    box.m_left = box.m_right = area[0].m_x;
    box.m_top = box.m_bottom = area[0].m_y;
    for (int i = 1; i < area.count(); i++) {
        if (box.m_left > area[i].m_x)
            box.m_left = area[i].m_x;
        if (box.m_top > area[i].m_y)
            box.m_top = area[i].m_y;
        if (box.m_right < area[i].m_x)
            box.m_right = area[i].m_x;
        if (box.m_bottom < area[i].m_y)
            box.m_bottom = area[i].m_y;
    }
    CTrailContainerList containers;
    if (m_isOpen && m_nextTile.isValid()) {
        CTrailBounds &bounds = m_nextTile->bounds();
        if (bounds.m_isValid && bounds.m_minX <= box.m_right && bounds.m_minY <= box.m_bottom && bounds.m_maxX >= box.m_left && bounds.m_maxY >= box.m_top) {
            STrailContainer container;
            container.m_layer = 0x0d000000;
            container.m_position = m_nextTile->bounds().m_length;
            container.m_bounding.m_left = bounds.m_minX;
            container.m_bounding.m_top = bounds.m_minY;
            container.m_bounding.m_right = bounds.m_maxX;
            container.m_bounding.m_bottom = bounds.m_maxY;
            container.m_count = 1;
            container.m_time = m_nextTile->time();
            containers.append(container);
        }
    }
    m_server->responseContainersInArea(session, context, containers);
}

void CGTrailController::requestGetLayerInfo(int layer, CHBList<CGLayerInfo> &layers)
{
    CGTraceScope scope(&layerInfo);
    if (layer == 13) {
        if (!m_isOpen)
            return;
        if (!m_nextTile.isValid())
            return;
        int index = layers.count();
        layers.resize(index + 1, CGLayerInfo());
        CGLayerInfo &info = layers[index];
        info.m_type = CGLayerInfo::Tile;
        info.m_handle = 0x0d000000;
        info.m_tile.m_0 = 3;
        info.m_tile.m_bounding.m_left = m_nextTile->bounds().m_minX;
        info.m_tile.m_bounding.m_top = m_nextTile->bounds().m_minY;
        info.m_tile.m_bounding.m_right = m_nextTile->bounds().m_maxX;
        info.m_tile.m_bounding.m_bottom = m_nextTile->bounds().m_maxY;
        info.m_tile.m_minimumScale = 0;
        info.m_tile.m_maximumScale = 100000000;
        info.m_tile.m_1c = 512;
        m_8 = 0;
    }
}
