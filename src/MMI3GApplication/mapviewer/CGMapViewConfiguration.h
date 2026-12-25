#ifndef CGMAPVIEWCONFIGURATION_H
#define CGMAPVIEWCONFIGURATION_H

#include "CGISZoomCtrl.h"
#include "CGMap2DCtrl.h"
#include "CGMapCompassCtrl.h"
#include "CGMapJctCtrl.h"
#include "CGMapRgsCtrl.h"
#include "CHBString.h"
#include "CHBTrace.h"

CGMap2DProxy *createMap2DProxy(const char *role) __asm__("FUN_08d2ad7c");
CGMapRgsProxy *createMapRgsProxy(const char *role) __asm__("FUN_08d25bec");
CGISZoomProxy *createISZoomProxy(const char *role) __asm__("FUN_08d26de8");
CGMapJctProxy *createMapJctProxy(const char *role) __asm__("FUN_08d245d8");
CGMapCompassProxy *createMapCompassProxy(const char *role) __asm__("FUN_08d22d64");
void destroyMap2DProxy(CGMap2DProxy *proxy) __asm__("FUN_08d2ae04");
void destroyMapRgsProxy(CGMapRgsProxy *proxy) __asm__("FUN_08d25c18");
void destroyISZoomProxy(CGISZoomProxy *proxy) __asm__("FUN_08d26e14");
void destroyMapJctProxy(CGMapJctProxy *proxy) __asm__("FUN_08d24604");
void destroyMapCompassProxy(CGMapCompassProxy *proxy) __asm__("FUN_08d22d90");
void destroyMapViewProxy(void *proxy) __asm__("FUN_08d22374");

struct CGMapOverviewSettings {
    ~CGMapOverviewSettings();
};

class CGMapViewConfiguration {
public:
    CGMapViewConfiguration(int type, int width, int height);
    ~CGMapViewConfiguration();

    static CGMapViewConfiguration *createView(const char *role, unsigned char instance, int width, int height, CGMap2DSettings *settings);
    static CGMapViewConfiguration *createView(const char *role, unsigned char instance, int width, int height, CGMapWindowSettings *settings);
    static CGMapViewConfiguration *createView(const char *role, unsigned char instance, int width, int height, CGISZoomSettings *settings);
    static CGMapViewConfiguration *createView(const char *role, unsigned char instance, int width, int height, CGMapWindowState *settings);
    static CGMapViewConfiguration *createCompassView(const char *role, unsigned char instance, int width, int height, void *settings);

    const int &type() const { return m_type; }
    CHBString role() const __asm__("FUN_0810f6d0");

    int m_type;
    CGMapViewCtrl *m_ctrl;
    void *m_proxy;
    void *m_settings;
    int m_width;
    int m_height;
    int m_instance;
    CHBString m_role;
};

#endif
