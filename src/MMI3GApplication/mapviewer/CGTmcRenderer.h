#ifndef CGTMCRENDERER_H
#define CGTMCRENDERER_H

#pragma interface

#include "CGSyncMutex.h"
#include "CGTmcEvent.h"

struct CGTmcArea {
    CGTmcArea();
    CGTmcArea &unite(const CGTmcArea &other) __asm__("FUN_08cf9dd0");

    int m_values[4];
};

struct CGTmcTileInfo {
    unsigned m_id;
    int m_4[24];
    int m_isEmpty;
};

class CGTmcTileSource {
public:
    virtual void on0();
    virtual void on1();
    virtual void on2();
    virtual void on3();
    virtual void on4();
    virtual void on5();
    virtual void on6();
    virtual void on7();
    virtual void on8();
    virtual void on9();
    virtual void on10();
    virtual void on11();
    virtual void on12();
    virtual const CGTmcTileInfo *info() const;
};

struct CGTmcTile {
    int m_0;
    unsigned long long m_time;
    CGTmcTileSource *m_source;
    int m_16[2];
    CGTmcArea m_area;
};

extern CGTmcTile emptyTmcTile __asm__("d_09d838a0");

struct CGTmcTileHandle {
    int isValid() const { return m_tile != &emptyTmcTile; }

    CGTmcTile *m_tile;
};

struct CGTmcTileContent {
    int m_0[30];
    CGTmcTileHandle m_tile;
};

struct CGTmcTileContentList {
    CGTmcTileContent *&at(int index) __asm__("FUN_092d4d88");
    int count() const { return m_count; }

    int m_count;
};

struct CGTmcTileList {
    CGTmcTileList();
    CGTmcTileList(int capacity);
    ~CGTmcTileList();
    void swap(CGTmcTileList &other) __asm__("FUN_09332a24");
    void insert(int index, int n, const CGTmcTileHandle *tiles) __asm__("FUN_09333ff4");
    void append(const CGTmcTileHandle &tile) { insert(m_count, 1, &tile); }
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
    void resize(int n, const CGTmcStreetPart &fill) __asm__("FUN_09333510");
    void clear() { resize(0, CGTmcStreetPart()); }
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
    class CGTmcMarkerStyle *findMarker(const unsigned short *events, int count, int start, int end) const
        __asm__("FUN_0926e370");
    const class CGTmcRoadStyle *findStyle(const unsigned short *events, int count, int start, int end) const
        __asm__("FUN_0926e240");
};

class CGTmcSource {
public:
    int version() const __asm__("FUN_093496f4");
    int isEnabled() const __asm__("FUN_093496e0");
    void findRoads(const CGTmcTileList &tiles, const CGTmcStyles *styles, CGTmcRoadList &roads, CGTmcRoadFilter &filter)
        __asm__("FUN_0935162c");
    void findSigns(const CGTmcArea &area, const CGTmcStyles *styles, CGTmcSignList &signs) __asm__("FUN_0934ddd0");
};

class CGTmcJob {
public:
    CGTmcJob() : m_state(0), m_result(0) {}
    CGTmcJob(const CGTmcJob &other) : m_state(other.m_state), m_result(other.m_result) {}
    CGTmcJob &operator=(const CGTmcJob &other)
    {
        m_state = other.m_state;
        m_result = other.m_result;
        return *this;
    }

private:
    int m_state;
    int m_result;
};

class CGTmcUpdateJob {
public:
    CGTmcUpdateJob(class CGTmcRenderer *renderer);

private:
    int m_0[12];
};

class CGTmcWorkerThread {
public:
    CGTmcWorkerThread(const char *name, int priority);
    ~CGTmcWorkerThread();
    CGTmcJob add(CGTmcUpdateJob *job, int priority) __asm__("FUN_08c77c64");
    int isDone(const CGTmcJob &job) __asm__("FUN_08c77a40");
    int cancel(const CGTmcJob &job) __asm__("FUN_08c77aac");

private:
    int m_0[10];
};

void swapTileUses(CGTmcTileUseList &a, CGTmcTileUseList &b) __asm__("FUN_09332a50");

class CGTmcRendererBase {
public:
    CGTmcRendererBase();
    ~CGTmcRendererBase();

protected:
    void swapTiles(CGTmcTileUseList &tiles) { swapTileUses(m_tileUses, tiles); }

    CGTmcTileUseList m_tileUses;
};

class CGTmcRenderer : public CGTmcRendererBase {
public:
    CGTmcRenderer();
    ~CGTmcRenderer();
    int update(CGTmcTileContentList &contents, int isRefresh) __asm__("FUN_093342dc");
    int updateRoads(const int *isAborted) __asm__("FUN_09332ad4");
    int updateSigns(const int *isAborted) __asm__("FUN_09332c08");
    void drawRoads(class CGTmcRoadProjection *projection, int target, int state) __asm__("FUN_09333208");
    int takeSigns(CGTmcSignList &signs) __asm__("FUN_09334994");
    void draw(class CGDrawJobOwner *owner) __asm__("FUN_093337c4");

private:
    CGTmcTileList m_tiles;
    int m_version;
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
