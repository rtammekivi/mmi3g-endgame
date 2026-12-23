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
    void zoom(int fromCar, int resetOthers) __asm__("FUN_0933fa3c");
};

class CGRouteMapView {
public:
    void requestRedraw(int priority) __asm__("FUN_08d3a3e4");

    char m_0[732];
    CGRouteProvider *m_provider;
};

class CGRouteViewControl {
public:
    void zoomToRoutes() __asm__("FUN_09340490");
    void zoomToRoutes(const void *attributes, int autoUpdate, int fromCar, int resetOthers) __asm__("FUN_09340c14");
    void setRouteAttributes(const void *attributes, int autoUpdate, int fromCar, int resetOthers) __asm__("FUN_09340cd8");

private:
    void applyAttributes(const void *attributes, int autoUpdate) __asm__("FUN_09340b28");

    CGRouteMapView *m_view;
    CHBMutex m_mutex;
};

#endif
