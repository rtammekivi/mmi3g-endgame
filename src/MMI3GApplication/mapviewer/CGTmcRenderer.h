#ifndef CGTMCRENDERER_H
#define CGTMCRENDERER_H

#pragma interface

#include "CGSyncMutex.h"

struct CGTmcArea {
    CGTmcArea();
    CGTmcArea &unite(const CGTmcArea &other) __asm__("FUN_08cf9dd0");

    int m_values[4];
};

struct CGTmcTile {
    int m_0[6];
    CGTmcArea m_area;
};

struct CGTmcTileList {
    CGTmcTileList();
    ~CGTmcTileList();
    CGTmcTile *&at(int index) __asm__("FUN_09332bd4");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGTmcTile **m_data;
    CGTmcTile *m_default;
};

struct CGTmcRoadList {
    CGTmcRoadList();
    ~CGTmcRoadList();
    const struct CGTmcRoad &at(int index) const __asm__("FUN_09333020");
    void swap(CGTmcRoadList &other) __asm__("FUN_09332aa8");
    int count() const { return m_count; }

    int m_count;
    int m_values[22];
};

struct CGTmcSignList {
    CGTmcSignList();
    ~CGTmcSignList();
    void swap(CGTmcSignList &other) __asm__("FUN_09332a7c");
    int count() const { return m_count; }

    int m_count;
    int m_values[11];
};

CGTmcSignList &copySigns(CGTmcSignList &to, const CGTmcSignList &from) __asm__("FUN_09334954");

class CGTmcRoadFilter {
public:
    CGTmcRoadFilter();

private:
    int m_0[5];
};

class CGTmcStyles {
public:
    const class CGTmcRoadStyle *findStyle(const unsigned short *events, int count, int start, int end) const
        __asm__("FUN_0926e240");
};

class CGTmcSource {
public:
    int isEnabled() const __asm__("FUN_093496e0");
    void findRoads(const CGTmcTileList &tiles, const CGTmcStyles *styles, CGTmcRoadList &roads, CGTmcRoadFilter &filter)
        __asm__("FUN_0935162c");
    void findSigns(const CGTmcArea &area, const CGTmcStyles *styles, CGTmcSignList &signs) __asm__("FUN_0934ddd0");
};

class CGTmcWorkerThread {
public:
    CGTmcWorkerThread(const char *name, int priority);
    ~CGTmcWorkerThread();

private:
    int m_0[10];
};

class CGTmcJob {
public:
    CGTmcJob() : m_state(0), m_result(0) {}

private:
    int m_state;
    int m_result;
};

class CGTmcRendererBase {
public:
    CGTmcRendererBase();
    ~CGTmcRendererBase();

private:
    int m_0[6];
};

class CGTmcRenderer : public CGTmcRendererBase {
public:
    CGTmcRenderer();
    ~CGTmcRenderer();
    int updateRoads(const int *isAborted) __asm__("FUN_09332ad4");
    int updateSigns(const int *isAborted) __asm__("FUN_09332c08");
    void drawRoads(class CGTmcRoadProjection *projection, int target, int state) __asm__("FUN_09333208");
    int takeSigns(CGTmcSignList &signs) __asm__("FUN_09334994");

private:
    CGTmcTileList m_tiles;
    int m_40;
    CGTmcRoadList m_roads;
    int m_hasNewRoads;
    CGTmcSignList m_signs;
    int m_hasNewSigns;
    CGTmcWorkerThread m_thread;
    CGTmcJob m_job;
    CGTmcRoadFilter m_filter;
    const int *m_isAborted;
    int m_264[32];
    int m_isUpdated;
    CGTmcSource *m_source;
    const CGTmcStyles *m_styles;
    CGSyncMutex m_roadMutex;
    CGSyncMutex m_signMutex;
};

#endif
