#ifndef CGSURFACEDATA_H
#define CGSURFACEDATA_H

#pragma interface

struct CGSurfaceTile {
    int operator==(const CGSurfaceTile &other) const { return m_x == other.m_x && m_y == other.m_y; }

    int m_x;
    int m_y;
};

struct CGSurfaceTileSet {
    unsigned count() const __asm__("FUN_093487e8");
};

struct CGSurfaceRequest {
    unsigned long long container() const { return m_container; }

    unsigned m_layer;
    unsigned long long m_container;
};

struct CGSurfaceRequestList {
    CGSurfaceRequest &at(int index) __asm__("FUN_08d13678");
    void remove(int first, int last) __asm__("FUN_08d145a0");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGSurfaceRequest *m_data;
    CGSurfaceRequest m_default;
};

class CGSurfaceEvent;

struct CGSurfaceEventList {
    void insert(int index, int n, const void *const *events) __asm__("FUN_0805f480");
    void append(const void *const &event) { insert(m_count, 1, &event); }

    int m_count;
    int m_capacity;
    const void **m_data;
    const void *m_default;
};

class CGSurfaceTimer {
public:
    int isRunning() const { return m_id != 0; }
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[3];
    int m_id;
};

class CGSurfaceData {
public:
    bool checkTileLimit() __asm__("FUN_09346e50");
    void stopTimer() __asm__("FUN_0934701c");
    void cancelRequests(unsigned layer) __asm__("FUN_09347648");
    void processContainerRequestError(const CGSurfaceEvent *event) __asm__("FUN_093479f0");
    void processContainer(const CGSurfaceEvent *event) __asm__("FUN_09347ecc");
    void requestNext() __asm__("FUN_09347048");

private:
    int m_0[9];
    CGSurfaceRequestList m_requests;
    int m_60[6];
    int m_state;
    unsigned m_tileLimit;
    CGSurfaceTimer m_timer;
    char m_108[256];
    CGSurfaceEventList m_errors;
    CGSurfaceTileSet m_tiles;
};

int equalTiles(const CGSurfaceTile *a, const CGSurfaceTile *b, int n) __asm__("FUN_09347860");

class CGSurfaceEvent {
public:
    CGSurfaceEvent(void *data);
    virtual ~CGSurfaceEvent();
    const CGSurfaceRequest &request() const { return *(const CGSurfaceRequest *)&m_state; }

private:
    int m_state;
    unsigned long long m_request;
    void *m_data;
    int m_flags;
};

#endif
