/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: memcpy=0x08049910 _ZN7CHBListI12CGMapFeatureEaSERKS1_=0x0811525c */
#include "CGMap2DRequest.h"

void CGMap2DProxy::setScale(const float scale)
{
    CGMap2DRequest *request = newRequest(1);
    CGMap2DParams &params = request->m_params;
    params.setScale(scale);
    post(request);
}

void CGMap2DProxy::scrollBy(const CGMapPoint &step, const unsigned short interval)
{
    CGMap2DRequest *request = newRequest(5);
    CGMap2DParams &params = request->m_params;
    params.setScrollStep(step);
    params.setScrollInterval(interval);
    post(request);
}

void CGMap2DProxy::setCameraCenter(const CGMapPosition &center)
{
    CGMap2DRequest *request = newRequest(7);
    CGMap2DParams &params = request->m_params;
    params.setCenter(center);
    post(request);
}

void CGMap2DProxy::zoom(const unsigned short direction, const unsigned short interval, const unsigned short width, const unsigned short step, const double speed, const double acceleration)
{
    CGMap2DRequest *request = newRequest(16);
    CGMap2DParams &params = request->m_params;
    params.setDirection(direction);
    params.setInterval(interval);
    params.setWidth(width);
    params.setSpeed(speed);
    params.setAcceleration(acceleration);
    params.setStep(step);
    post(request);
}

void CGMap2DProxy::scroll(const CGMapPosition &target, const int angle, const unsigned short height, const unsigned short width, const unsigned short interval, const double speed, const double acceleration)
{
    CGMap2DRequest *request = newRequest(18);
    CGMap2DParams &params = request->m_params;
    params.setTarget(target);
    params.setAngle(angle);
    params.setScrollHeight(height);
    params.setScrollWidth(width);
    params.setInterval(interval);
    params.setSpeed(speed);
    params.setAcceleration(acceleration);
    post(request);
}

void CGMap2DProxy::scrollFrom(const CGMapPosition &start, const int angle, const unsigned short height, const unsigned short width, const unsigned short interval, const double speed, const double acceleration)
{
    CGMap2DRequest *request = newRequest(21);
    CGMap2DParams &params = request->m_params;
    params.setStart(start);
    params.setAngle(angle);
    params.setScrollHeight(height);
    params.setScrollWidth(width);
    params.setInterval(interval);
    params.setSpeed(speed);
    params.setAcceleration(acceleration);
    post(request);
}

void CGMap2DProxy::showPosition(const CGMapPosition &position, const int isAnimated)
{
    CGMap2DRequest *request = newRequest(22);
    CGMap2DParams &params = request->m_params;
    params.setPosition(position);
    params.setMode(isAnimated);
    post(request);
}

void CGMap2DProxy::rotate(const short rotation, const int interval)
{
    CGMap2DRequest *request = newRequest(23);
    CGMap2DParams &params = request->m_params;
    params.setRotation(rotation);
    params.setScrollInterval(interval);
    post(request);
}

void CGMap2DProxy::setObjectFilter(const int &mode, const CGMapObjectFilter &filter)
{
    CGMap2DRequest *request = newRequest(25);
    CGMap2DParams &params = request->m_params;
    params.setFilterMode(mode);
    params.setFilter(filter);
    post(request);
}

void CGMap2DProxy::setHotPoint(const unsigned short x, const unsigned short y)
{
    CGMap2DRequest *request = newRequest(27);
    CGMap2DParams &params = request->m_params;
    params.setHotPointX(x);
    params.setHotPointY(y);
    post(request);
}

void CGMap2DProxy::setStyle(const int &style, const int state)
{
    CGMap2DRequest *request = newRequest(32);
    CGMap2DParams &params = request->m_params;
    params.setStyle(style);
    params.setStyleState(state);
    post(request);
}

void CGMap2DProxy::setRouteStyle(const int type, const int dayStyle, const int nightStyle)
{
    CGMap2DRequest *request = newRequest(33);
    CGMap2DParams &params = request->m_params;
    params.setRouteStyle(type);
    params.setDayStyle(dayStyle);
    params.setNightStyle(nightStyle);
    post(request);
}

void CGMap2DProxy::setCenter(const CGMapPosition &position)
{
    CGMap2DRequest *request = newRequest(34);
    CGMap2DParams &params = request->m_params;
    params.setNewCenter(position);
    post(request);
}

void CGMap2DProxy::transform(const CGMapPosition &from, const CGMapPosition &to, const int mode, const int scale)
{
    CGMap2DRequest *request = newRequest(35);
    CGMap2DParams &params = request->m_params;
    params.setFrom(from);
    params.setTo(to);
    params.setMode(mode);
    params.setScaleIndex(scale);
    post(request);
}

void CGMap2DProxy::highlight(const CGMapHighlight &highlight, const int type, const int state)
{
    CGMap2DRequest *request = newRequest(36);
    CGMap2DParams &params = request->m_params;
    params.setHighlight(highlight);
    params.setHighlightType(type);
    params.setHighlightState(state);
    post(request);
}

void CGMap2DProxy::selectArea(const int x, const int y, const int width, const int height, const int state)
{
    CGMap2DRequest *request = newRequest(38);
    CGMap2DParams &params = request->m_params;
    params.setX(x);
    params.setY(y);
    params.setRectWidth(width);
    params.setRectHeight(height);
    params.setRectState(state);
    post(request);
}

void CGMap2DProxy::addFeatures(const CHBList<CGMapFeature> &features, const int id, const int group, const int priority)
{
    CGMap2DRequest *request = newRequest(39);
    CGMap2DParams &params = request->m_params;
    params.setFeatures(features);
    params.setFeatureId(id);
    params.setFeatureGroup(group);
    params.setFeaturePriority(priority);
    post(request);
}

void CGMap2DProxy::showFeatures(const CHBList<CGMapFeature> &features, const int id, const int group, const int priority)
{
    CGMap2DRequest *request = newRequest(40);
    CGMap2DParams &params = request->m_params;
    params.setFeatures(features);
    params.setFeatureId(id);
    params.setFeatureGroup(group);
    params.setFeaturePriority(priority);
    post(request);
}

void CGMap2DProxy::scrollByDistance(const CGMapFeature &route, const int &start, const int distance, const int speed)
{
    CGMap2DRequest *request = newRequest(41);
    CGMap2DParams &params = request->m_params;
    params.setRoute(route);
    params.setRouteStart(start);
    params.setRouteDistance(distance);
    params.setRouteSpeed(speed);
    post(request);
}

void CGMap2DProxy::scrollByDirection(const CGMapFeature &route, const int &start, const int distance, const int speed)
{
    CGMap2DRequest *request = newRequest(42);
    CGMap2DParams &params = request->m_params;
    params.setRoute(route);
    params.setRouteStart(start);
    params.setRouteDirection(distance);
    params.setRouteSpeed(speed);
    post(request);
}

int CGMap2DProxy::setViewport(CGMap2DClient *client, const CGMapArea &viewport)
{
    attach(0x80000007, ++m_sequence, client);
    CGMap2DRequest *request = newRequest(46);
    CGMap2DParams &params = request->m_params;
    params.setViewport(viewport);
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}

void CGMap2DProxy::dragArea(const CGMapDragArea &area, const int isActive)
{
    CGMap2DRequest *request = newRequest(47);
    CGMap2DParams &params = request->m_params;
    params.setDragArea(area);
    params.setActive(isActive);
    post(request);
}

void CGMap2DProxy::showLayer(const int &layer, const int isActive)
{
    CGMap2DRequest *request = newRequest(49);
    CGMap2DParams &params = request->m_params;
    params.setLayer(layer);
    params.setActive(isActive);
    post(request);
}

int CGMap2DProxy::selectAt(CGMap2DClient *client, const int x, const int y, const int radius, const int layers, const int isExtended)
{
    attach(0x80000001, ++m_sequence, client);
    CGMap2DRequest *request = newRequest(52);
    CGMap2DParams &params = request->m_params;
    params.setX(x);
    params.setY(y);
    params.setRadius(radius);
    params.setLayers(layers);
    params.setExtended(isExtended);
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}

void CGMap2DProxy::setTilt(const unsigned short tilt)
{
    CGMap2DRequest *request = newRequest(54);
    CGMap2DParams &params = request->m_params;
    params.setTilt(tilt);
    post(request);
}

int CGMap2DProxy::setTime(CGMap2DClient *client, const long long &time)
{
    attach(0x80000009, ++m_sequence, client);
    CGMap2DRequest *request = newRequest(56);
    CGMap2DParams &params = request->m_params;
    params.setTime(time);
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}

void CGMap2DProxy::setInsets(const CGMapPoint &first, const CGMapPoint &last)
{
    CGMap2DRequest *request = newRequest(58);
    CGMap2DParams &params = request->m_params;
    params.setFirstInset(first);
    params.setLastInset(last);
    post(request);
}

void CGMap2DProxy::showScreen(const int id, const int mode, const long long &range, const int width, const int height, const int format, const int colors, const unsigned short quality)
{
    CGMap2DRequest *request = newRequest(60);
    CGMap2DParams &params = request->m_params;
    params.setScreenId(id);
    params.setScreenMode(mode);
    params.setScreenRange(range);
    params.setScreenWidth(width);
    params.setScreenHeight(height);
    params.setScreenFormat(format);
    params.setScreenColors(colors);
    params.setScreenQuality(quality);
    post(request);
}

void CGMap2DProxy::drag(const int x, const int y, const int type, const int state)
{
    CGMap2DRequest *request = newRequest(64);
    CGMap2DParams &params = request->m_params;
    params.setX(x);
    params.setY(y);
    params.setDragType(type);
    params.setDragState(state);
    post(request);
}

void CGMap2DProxy::scrollInDirection(const unsigned short ticks, const CGMapPoint &step)
{
    CGMap2DRequest *request = newRequest(69);
    CGMap2DParams &params = request->m_params;
    params.setTicks(ticks);
    params.setTickStep(step);
    post(request);
}

void CGMap2DProxy::moveDragArea(const CGMapDragArea &area, const int isActive)
{
    CGMap2DRequest *request = newRequest(70);
    CGMap2DParams &params = request->m_params;
    params.setDragArea(area);
    params.setActive(isActive);
    post(request);
}
