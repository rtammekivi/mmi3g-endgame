#ifndef CGRAIZMANDESCGENERATOR_H
#define CGRAIZMANDESCGENERATOR_H

#include "CGraIZCollector.h"
#include "CGraIZServer.h"

extern "C" void *memset(void *data, int value, unsigned int size);

struct SGraIZRequest {
    int m_client;
    unsigned short m_id;
    unsigned char m_count;
    unsigned char m_7;
    int m_8;
    SGraIZPosition m_corners[4];
    short m_isUpdate;
};

struct SGraIZLanes {
    int m_0[2];
    unsigned char m_count;
    unsigned int m_lanes[19];
};

class CGraIZClearRoute : public CGraIZRoute {
public:
    CGraIZClearRoute() { memset(this, 0, sizeof(*this)); }
};

class CGraIZManDescGenerator : public CGraIZMessageBuffer {
public:
    enum { MaxManeuvers = 4 };
    enum {
        NoError,
        BufferTooSmall,
        NoRoute,
        UnknownManeuver,
        IncompleteDescription = 9,
        TooManyManeuvers,
        LogicalError
    };
    enum { HeaderChunk = 3, PointChunk = 1, VectorChunk, LaneChunk = 4, DescriptionChunk };

    CGraIZManDescGenerator(CGraIZServer *server) __asm__("FUN_08f2dc14");
    const char *errorText() __asm__("FUN_08f2dcf0");
    int expandRoute() __asm__("FUN_08f2ddb0");
    int buildHeader(unsigned short chunks) __asm__("FUN_08f2de64");
    int sendError(int client) __asm__("FUN_08f2defc");
    int buildPointChunk() __asm__("FUN_08f2dfb4");
    unsigned int vectorAttributes(const CGraIZVector *vector) __asm__("FUN_08f2e074");
    int buildVectorChunk() __asm__("FUN_08f2e23c");
    unsigned int laneAttributes(unsigned int lane) __asm__("FUN_08f2e564");
    void simulateLanes(SGraIZLanes *lanes) __asm__("FUN_08f2e5d8");
    int buildLaneChunk() __asm__("FUN_08f2e620");
    int buildDescriptionChunk() __asm__("FUN_08f2e7f4");
    int build() __asm__("FUN_08f2e97c");
    int send(int client) __asm__("FUN_08f2eab8");
    int generate(const SGraIZRequest *request) __asm__("FUN_08f2eb50");

private:
    CGraIZServer *m_server;
    CGraIZRouteExpander *m_expander;
    CGraIZArea m_area;
    CGraIZPointList m_points;
    CGraIZVectorList m_vectors;
    CGraIZClearRoute m_route;
    CGraIZCollector m_collector;
    unsigned short m_id;
    unsigned char m_count;
    unsigned char m_1215;
    int m_1216;
    int m_error;
    int m_isUpdate;
    int m_lastId;
};

#endif
