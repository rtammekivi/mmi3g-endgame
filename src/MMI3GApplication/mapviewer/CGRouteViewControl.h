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

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_CGRouteViewControl_cpp[] __asm__("s_09a113e4");

class CGRouteId {
public:
    CGRouteId(const CGRouteId &other);

private:
    int m_0[5];
};

const char *routeName(const CGRouteId &id, char *buffer) __asm__("FUN_08ca8c50");

struct CGRouteViewSettingData {
    int m_visible;
    int m_color;
    int m_style;
    int m_zoomable;
    int m_updates;
    int m_width;
    int m_segmentCount;
};

class CGRouteViewSetting {
public:
    CGRouteViewSetting(const CGRouteViewSetting &other);
    ~CGRouteViewSetting();
    CGRouteViewSetting &operator=(const CGRouteViewSetting &other) __asm__("FUN_09341404");
    void setAttributes(int visible, int color, int style, int zoomable) __asm__("FUN_09341038");
    void setSegment(unsigned first, unsigned last, int visible, int color, int style, int zoomable) __asm__("FUN_093417c4");
    void setUpdates(int updates) __asm__("FUN_093410c4");
    int operator!=(const CGRouteViewSetting &other) const { return m_data != other.m_data; }
    int isValid() const;
    int color() const
    {
        if (!m_data)
            hbAssertFailed(333, s_CGRouteViewControl_cpp);
        return m_data->m_color;
    }
    int style() const
    {
        if (!m_data)
            hbAssertFailed(342, s_CGRouteViewControl_cpp);
        return m_data->m_style;
    }
    int zoomable() const
    {
        if (!m_data)
            hbAssertFailed(351, s_CGRouteViewControl_cpp);
        return m_data->m_zoomable;
    }
    int updates() const
    {
        if (!m_data)
            hbAssertFailed(360, s_CGRouteViewControl_cpp);
        return m_data->m_updates;
    }
    int segmentCount() const
    {
        if (!m_data)
            hbAssertFailed(378, s_CGRouteViewControl_cpp);
        return m_data->m_segmentCount;
    }

private:
    CGRouteViewSettingData *m_data;
};

extern const CGRouteViewSetting invalidRouteSetting __asm__("d_09d8aa30");

inline int CGRouteViewSetting::isValid() const
{
    return *this != invalidRouteSetting;
}

class CGRouteProvider {
public:
    CGRouteViewSetting routeSetting(const CGRouteId &route) __asm__("FUN_0933ea74");
    CGRouteViewSetting findSetting(const CGRouteId &route, int updates) __asm__("FUN_0933eac8");
    CGRouteViewSetting createSetting(const CGRouteId &route) __asm__("FUN_0933ec2c");
    int updatesOf(const CGRouteId &route) __asm__("FUN_0933eb20");
    void showRoute(const CGRouteId &route) __asm__("FUN_093401c8");
    void hideRoute(const CGRouteId &route) __asm__("FUN_0933ff98");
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

class CGRouteWay {
public:
    CGRouteId segment() const __asm__("FUN_08164ee0");
    int updates() const __asm__("FUN_08d3c78a");
};

struct CGRouteWayList {
    const CGRouteWay &at(int index) const __asm__("FUN_08d46b18");
    int count() const { return m_count; }

    int m_count;
};

struct CGRouteCard {
    int m_0;
    CGRouteWayList m_ways;
};

struct CGRouteSegmentCard {
    const CGRouteId &segment() const { return m_segment; }
    int updates() const { return m_updates; }
    int first() const { return m_first; }
    int last() const { return m_last; }
    int detail() const { return m_detail; }

    int m_0;
    CGRouteId m_segment;
    int m_updates;
    int m_first;
    int m_last;
    int m_detail;
};

struct CGRouteDescriptor {
    const CGRouteCard &routeCard() const __asm__("FUN_08d30710");
    const CGRouteSegmentCard &segmentCard() const __asm__("FUN_08d30722");
    int visible() const { return m_visible; }
    int color() const { return m_color; }
    int style() const { return m_style; }
    int zoomable() const { return m_zoomable; }

    int m_hasRoute;
    int m_hasSegment;
    int m_8[22];
    int m_visible;
    int m_color;
    int m_style;
    int m_zoomable;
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
    void applyRouteCard(const CGRouteDescriptor &descriptor, CGRouteProvider *provider) __asm__("FUN_09340884");
    void applySegmentCard(const CGRouteDescriptor &descriptor, CGRouteProvider *provider) __asm__("FUN_09340510");

    CGRouteMapView *m_view;
    CHBMutex m_mutex;
};

#endif
