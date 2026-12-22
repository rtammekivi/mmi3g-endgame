#ifndef CGMAPVIEWTESTWRAPPER_H
#define CGMAPVIEWTESTWRAPPER_H

#pragma interface

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimer(int id) = 0;

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    void start(int interval, int count) __asm__("FUN_08094afc");

private:
    int m_0[4];
};

class CGMapZoomLevels {
public:
    int count() const { return m_count; }
    const double &operator[](int index) const __asm__("FUN_08d35678");

private:
    int m_count;
    int m_4[4];
};

class CGMapView {
public:
    void setZoom(float zoom) __asm__("FUN_08d34380");
    const float &zoom() const { return m_zoom; }
    const CGMapZoomLevels &zoomLevels() const { return m_zoomLevels; }

private:
    char m_0[0x9c3c];
    float m_zoom;
    char m_9c40[0xa8];
    CGMapZoomLevels m_zoomLevels;
};

struct CGMapViewJumpStatistics {
    int m_0[7];
    int m_count;
};

class CGMapViewTestWrapper : public CHBTimerListener {
public:
    CGMapViewTestWrapper(CGMapView *view);
    virtual ~CGMapViewTestWrapper();
    virtual void onTimer(int id);
    int doNextStep() __asm__("FUN_08d4f5a4");
    void testJump(int jumps) __asm__("FUN_08d4e3cc");
    static void printTimeNeeded(double milliseconds) __asm__("FUN_08d4de54");

private:
    void doScrollStep(int x, int y) __asm__("FUN_08d4f184");
    void doZoomStep(int isZoomTest) __asm__("FUN_08d4e61c");
    void doRotationStep(int isFinished) __asm__("FUN_08d4dad0");
    void doMultiRotationStep() __asm__("FUN_08d4ebd4");
    void doJumpStep() __asm__("FUN_08d4dea0");

    CGMapView *m_view;
    int m_14;
    short m_angle;
    short m_startAngle;
    int m_zoomIndex;
    int m_isScrollTest;
    int m_24;
    int m_isZoomTest;
    int m_isRotationTest;
    int m_isZoomRotationTest;
    int m_34[2];
    int m_isMultiRotationTest;
    int m_isJumpTest;
    int m_44;
    int m_48;
    int m_4c;
    CHBTimer *m_routeTimer;
    CHBTimer *m_scrollTimer;
    int m_58;
    int m_5c;
    int m_60;
    int m_64;
    int m_68;
    int m_6c;
    double m_firstZoom;
    int m_78;
    int m_jumps;
    int m_80;
    double m_88;
};

#endif
