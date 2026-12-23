/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: atexit=0x0804bfac _ZN14CGHydraWrapperC1EPi=0x092675c0 _ZN14CGHydraWrapper10lastChangeEv=0x0926739c _ZN14CGHydraWrapper11requestTileEP19CGLayerUpdateEventsjy=0x0926729c _ZN14CGHydraWrapper14navigableRangeEv=0x09267400 _ZN14CGHydraWrapper17layerDescriptionsEv=0x092674d4 _ZN14CGHydraWrapper9setClientEP8CGClient=0x09267618 _ZThn4_N14CGHydraWrapper9setClientEP8CGClient=0x0926760c __tcf_0=0x0926752c _ZN13IGHydraClientC2Ev=0x09268418 _ZTV14CGHydraWrapper=0x099fa538 _ZGVZN14CGHydraWrapper17layerDescriptionsEvE8noLayers=0x09d83b78 _ZN13CGPointerListI22IGHydraConnectListenerE2atEi=0x0805f3e4 _ZN13CGPointerListI22IGHydraConnectListenerE6resizeEiRKPv=0x080774b0 _ZN17CGPointerListBaseC2Ev=0x0805f2ec _ZN17CGPointerListBaseD2Ev=0x0805f374 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZZN14CGHydraWrapper10lastChangeEvE8noChange=0x09d83b80 _ZZN14CGHydraWrapper14navigableRangeEvE7noRange=0x09d83ba8 _ZZN14CGHydraWrapper17layerDescriptionsEvE8noLayers=0x09d83bb8  _ZGVZN14CGHydraWrapper10lastChangeEvE8noChange=0x09d83b70 _ZGVZN14CGHydraWrapper14navigableRangeEvE7noRange=0x09d83b68 */
#include "CGLayer.h"

extern const CHBTraceInfo traceGetNavigableRange __asm__("d_09d83b5c");
extern const char s_CGHydraWrapper_cpp[] __asm__("s_099fa588");
extern const char s_getNavigableRange[] __asm__("s_099fa59c");

enum { Request_Tile = 3 };

typedef CGPointerList<CGLayerDescription> CGLayerDescriptionList;

struct CGMapCoordinate {
    CGMapCoordinate() {}
    CGMapCoordinate(int x, int y) : m_x(x), m_y(y) {}

    int m_x;
    int m_y;
};

struct CGNavigableRange {
    CGNavigableRange() {}

    CGMapCoordinate m_from;
    CGMapCoordinate m_to;
};

class CGClient {
public:
    void requestGetSingleContainer(CGLayerUpdateEvents *consumer, unsigned layer, unsigned long long container) __asm__("FUN_08c83da0");
    const CGLayerChange *lastChange(int &state) const __asm__("FUN_08c84116");
    const CGBoundingBox &navigableRange(int &state) const __asm__("FUN_08c84128");
    CGLayerDescriptionList *layers() { return &m_layers; }

private:
    int m_requests[1072];
    CGLayerDescriptionList m_layers;
};

class IGHydraConnectListener {
public:
    virtual ~IGHydraConnectListener();
    virtual void connected();
};

class IGHydraClientOwner {
public:
    virtual void setClient(CGClient *client) = 0;
};

class CGHydraWrapper : public IGHydraClient, public IGHydraClientOwner {
public:
    CGHydraWrapper(int *statistics);
    virtual ~CGHydraWrapper();
    virtual void addConnectListener(IGHydraConnectListener *listener);
    virtual void requestArea(CGLayerUpdateEvents *listener, unsigned layer, const CHBList<CGSceneryMapPoint> &points);
    virtual void requestTile(CGLayerUpdateEvents *listener, unsigned layer, const unsigned long long tile);
    virtual void slot5();
    virtual void releaseTile(IGHydraTile *tile);
    virtual IGHydraTileAccessor *tile();
    virtual const CHBList<SGContainerElement> *tilesInArea();
    virtual void *layerDescriptions();
    virtual const CGLayerChange *lastChange();
    virtual void addListener(unsigned layer, IGHydraClientEvents *listener);
    virtual void removeListener(unsigned layer, IGHydraClientEvents *listener);
    virtual const CGBoundingBox &navigableRange();
    virtual void setClient(CGClient *client);

private:
    CGClient *m_client;
    CGPointerList<IGHydraConnectListener> m_listeners;
    int *m_statistics;
};

static inline void traceRange(CHBTrace &trace, const CGBoundingBox &range)
{
    trace.info(s_getNavigableRange, range.m_left, range.m_right, range.m_top, range.m_bottom);
}

CGHydraWrapper::CGHydraWrapper(int *statistics) : m_client(0), m_statistics(statistics)
{
}

void CGHydraWrapper::setClient(CGClient *client)
{
    if (m_client)
        hbAssertFailed(63, s_CGHydraWrapper_cpp);
    m_client = client;
    int i = m_listeners.count();
    while (--i != -1)
        m_listeners[i]->connected();
    m_listeners.clear();
}

void CGHydraWrapper::requestTile(CGLayerUpdateEvents *listener, unsigned layer, const unsigned long long tile)
{
    if (m_client) {
        m_client->requestGetSingleContainer(listener, layer, tile);
        m_statistics[Request_Tile]++;
    }
}

void *CGHydraWrapper::layerDescriptions()
{
    if (!m_client) {
        static CGLayerDescriptionList noLayers;
        return &noLayers;
    }
    return m_client->layers();
}

const CGLayerChange *CGHydraWrapper::lastChange()
{
    static CGLayerChange noChange;
    if (!m_client) {
        noChange.clear();
        return &noChange;
    }
    int state;
    return m_client->lastChange(state);
}

const CGBoundingBox &CGHydraWrapper::navigableRange()
{
    CHBTrace trace(&traceGetNavigableRange);
    if (!m_client) {
        static CGNavigableRange noRange;
        noRange.m_from = CGMapCoordinate(-0x7fffffff, -0x7fffffff);
        noRange.m_to = CGMapCoordinate(0x7fffffff, 0x7fffffff);
        return reinterpret_cast<const CGBoundingBox &>(noRange);
    }
    int state;
    const CGBoundingBox &range = m_client->navigableRange(state);
    if (range.m_left > range.m_right || range.m_top > range.m_bottom)
        hbAssertFailed(216, s_CGHydraWrapper_cpp);
    traceRange(trace, range);
    return range;
}
