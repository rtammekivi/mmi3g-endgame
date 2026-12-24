#ifndef CGMAPJVRENDERERBASE_H
#define CGMAPJVRENDERERBASE_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"

class CGImage;
struct CGLaneData;
class CGManeuverAppearance;
struct CGManeuverTile;

class CGMapWindowClient {
public:
    CGMapWindowClient();
    virtual ~CGMapWindowClient();
    virtual void unblockRequest(int window);
    virtual void formatDistance(int distance, int metricSystem, CHBString &text);
    virtual void responseSetVisible();
    virtual void responseSetScreenViewport();
    virtual void responseSetMapViewportConfirmed();
    virtual void responseUnfreezeConfirmed();
};

class CG3dJVScene;
struct CGManeuverTile;

class CGMapJVRendererBase {
public:
    virtual void setStyleName(const CHBString &name) = 0;
    virtual void setOverlayName(const CHBString &name) = 0;
    virtual void setPosition(int x, int y) = 0;
    virtual void setVisible(int visible, int immediate) = 0;
    virtual int setDemo(unsigned flags, unsigned mask) = 0;
    virtual void setMetricSystem(int metricSystem) = 0;
    virtual void setWindowClient(CGMapWindowClient *client) = 0;
    virtual void setText(const CHBString &text) = 0;
    virtual void setTile(CG3dJVScene *scene, const CGManeuverTile *tile, unsigned short id) = 0;
    virtual void setLanes(const CHBList<CGLaneData> &lanes) = 0;
    virtual void setRotation(int axis, float angle) = 0;
    virtual void setScale(float scale) = 0;
    virtual void setTranslation(float x, float y, float z) = 0;
    virtual void setManeuver(unsigned short id, int valid, int distance, int hasDistance) = 0;
    virtual void setAppearance(const CGManeuverAppearance &appearance) = 0;
    virtual void setConfiguration(unsigned char configuration) = 0;

protected:
    CGMapWindowClient *m_client;
};

#endif
