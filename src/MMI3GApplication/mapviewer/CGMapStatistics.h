#ifndef CGMAPSTATISTICS_H
#define CGMAPSTATISTICS_H

#pragma interface

#include "CHBCpuLoad.h"
#include "CHBPerformanceCheck.h"

class CGMapViewImpl;

class CGMapZoomLevels {
public:
    CGMapZoomLevels(int capacity);
    int count() const { return m_count; }
    const double &operator[](int index) const __asm__("FUN_08d35678");

private:
    int m_count;
    int m_4[4];
};

class CGMapStatistics {
public:
    CGMapStatistics();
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
    void setView(CGMapViewImpl *view) { m_view = view; }
    void setActive(int isActive) { m_isActive = isActive; }
    void print(int all, int from, int to, const char *title) __asm__("FUN_0935be14");
    void start();
    void stop();

private:
    void exportThreads(CHBThreadInfoVector &threads, int all, const char *title) __asm__("FUN_0935b888");

    CGMapZoomLevels m_zoomLevels;
    int m_zoomLevel;
    int m_24;
    int m_28;
    CHBThreadInfoVector m_threads;
    CHBCpuLoad m_cpuLoad;
    CHBPerformanceCheck m_totalStopwatch;
    unsigned long long m_352;
    unsigned long long m_elapsed;
    unsigned long long m_printedElapsed;
    float m_cpuPercent;
    CHBTimeSpan m_totalTime;
    CHBTimeSpan m_idleTime;
    unsigned long long m_startTime;
    unsigned long long m_stopTime;
    CHBPerformanceCheck m_stopwatch;
    int m_isActive;
    CGMapViewImpl *m_view;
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
        if (timer)
            return (unsigned)(timer->elapsed() / 1000) / 1000.0;
        return -1.0;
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
    void beginTable(int columns, const char *title) __asm__("FUN_093596a0");
    void endTable() __asm__("FUN_093595a0");
    void endHeader() __asm__("FUN_09359618");
    void beginRow() __asm__("FUN_0935a07c");
    void endRow() __asm__("FUN_0935a0d4");
    void addCell(const char *text) __asm__("FUN_093595dc");
    void endThreads() __asm__("FUN_09359250");
};

extern CGMapStatistics mapStatistics __asm__("d_09d8bb40");
extern CGMapTestTimers mapTestTimers __asm__("d_09d8bb34");
extern CGMapTestReport mapTestReport __asm__("d_09d8b7dc");

#endif
