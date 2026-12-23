#ifndef CGROUTEVIEWCONTROL_H
#define CGROUTEVIEWCONTROL_H

class CHBMutex {
public:
    int m_0[2];
};

int lockMutex(CHBMutex *mutex) __asm__("FUN_0804c770");
int unlockMutex(CHBMutex *mutex) __asm__("FUN_0804bd28");

class CGMutexLock {
public:
    CGMutexLock(CHBMutex *mutex) : m_mutex(mutex) { lockMutex(m_mutex); }
    ~CGMutexLock() { unlockMutex(m_mutex); }

private:
    CHBMutex *m_mutex;
};

class CGRouteProvider {
public:
    void redraw() __asm__("FUN_0933f988");
    void beginRoutes() __asm__("FUN_0933ebec");
    void endRoutes() __asm__("FUN_0933ebac");
    void updateRoutes() __asm__("FUN_0933ec7c");
    void zoom(int fromCar, int resetOthers) __asm__("FUN_0933fa3c");
};

class CGRouteMapView {
public:
    void requestRedraw(int priority) __asm__("FUN_08d3a3e4");

    char m_0[732];
    CGRouteProvider *m_provider;
};

struct CGRouteDescriptor {
    int m_segmentCount;
    int m_routeCount;
};

struct CGRouteDescriptorList {
    CGRouteDescriptor &at(int index) __asm__("FUN_093406f8");
    int count() const { return m_count; }

    int m_count;
};

class CGRouteViewControl {
public:
    void zoomToRoutes() __asm__("FUN_09340490");
    void zoomToRoutes(CGRouteDescriptorList &descriptors, int autoUpdate, int fromCar, int resetOthers) __asm__("FUN_09340c14");
    void setRouteAttributes(CGRouteDescriptorList &descriptors, int autoUpdate, int fromCar, int resetOthers) __asm__("FUN_09340cd8");

private:
    void applyAttributes(CGRouteDescriptorList &descriptors, int autoUpdate) __asm__("FUN_09340b28");
    void logDescriptors(CGRouteDescriptorList &descriptors) __asm__("FUN_09340730");
    void applySegments(const CGRouteDescriptor &descriptor, CGRouteProvider *provider) __asm__("FUN_09340884");
    void applyRoutes(const CGRouteDescriptor &descriptor, CGRouteProvider *provider) __asm__("FUN_09340510");

    CGRouteMapView *m_view;
    CHBMutex m_mutex;
};

#endif
