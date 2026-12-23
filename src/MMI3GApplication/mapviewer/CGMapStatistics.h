#ifndef CGMAPSTATISTICS_H
#define CGMAPSTATISTICS_H

#pragma interface

class CHBCpuLoad {
public:
    void measureTotal(float *load, int restart) __asm__("FUN_080811c4");

private:
    int m_0[57];
};

class CHBStopwatch {
public:
    void start() __asm__("FUN_09244bb0");
    unsigned long long elapsed() const __asm__("FUN_09244c4c");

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

class CGMapStatistics {
public:
    void setZoomLevel(int level)
    {
        if (level < m_zoomLevels.count())
            m_zoomLevel = level;
    }
    double zoom() const
    {
        if (m_zoomLevel < 0 || m_zoomLevel > m_zoomLevels.count() - 1)
            return -1.0;
        return m_zoomLevels[m_zoomLevel];
    }
    void clear() __asm__("FUN_0935b84c");
    void print(int all, int from, int to, const char *title) __asm__("FUN_0935be14");
    void start();
    void stop();

private:
    CGMapZoomLevels m_zoomLevels;
    int m_zoomLevel;
    int m_18[27];
    CHBCpuLoad m_cpuLoad;
    unsigned long long m_elapsed;
    int m_170[2];
    float m_cpuPercent;
    int m_17c[8];
    unsigned long long m_startTime;
    unsigned long long m_stopTime;
    CHBStopwatch m_stopwatch;
};

class CGMapTestTimer {
public:
    unsigned long long elapsed() const __asm__("FUN_0935b148");
};

class CGMapTestTimers {
public:
    int start(const char *name, const char *file, const char *test, int line, int isShown) __asm__("FUN_0935b62c");
    const CGMapTestTimer *stop(const char *name) __asm__("FUN_0935b478");
    double stopMilliseconds(const char *name)
    {
        const CGMapTestTimer *timer = stop(name);
        if (!timer)
            return -1.0;
        return (unsigned)(timer->elapsed() / 1000) / 1000.0;
    }
};

class CGMapTestReport {
public:
    int begin(const char *test) __asm__("FUN_0935a258");
    void add(const char *text) __asm__("FUN_093598d4");
    void addZoom(float zoom, float milliseconds) __asm__("FUN_09359bf0");
    void addZoomSummary(int steps, float seconds, float framesPerSecond) __asm__("FUN_09359aa8");
    void addFrames(int zoom, int frames, float seconds, float framesPerSecond) __asm__("FUN_09359d14");
    void end(int isPassed) __asm__("FUN_0935980c");
};

extern CGMapStatistics mapStatistics __asm__("d_09d8bb40");
extern CGMapTestTimers mapTestTimers __asm__("d_09d8bb34");
extern CGMapTestReport mapTestReport __asm__("d_09d8b7dc");

#endif
