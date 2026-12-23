#ifndef CGRAIZCOLLECTOR_H
#define CGRAIZCOLLECTOR_H

#include "CGraIZExpander.h"

struct SGraIZVectLink {
    int m_id;
    SGraIZPointKey m_end;
    int m_ways[2];
    int m_24[7];
    short m_52;
    signed char m_isReverse;
};

struct SGraIZVectNode {
    SGraIZPointKey m_point;
    SGraIZVectLink m_link;
};

struct SGraIZVectTree {
    SGraIZVectNode m_node;
    short m_count;
    SGraIZVectLink m_links[12];
};

struct SGraIZAdjacent {
    short m_angle;
    CGraIZVector *m_vector;
};

struct SGraIZManeuver {
    int m_from;
    int m_to;
};

class CGraIZServer;

int copyWays(const CGraIZServer *server, int from, int to, unsigned short count, SGraIZManeuver *maneuvers) __asm__("FUN_08f302c8");

class CGraIZCollector {
public:
    enum { NoError = 0, MissingShape = 6, InvalidData = 11 };
    enum { MaxAdjacent = 11, MaxLinks = 12 };

    CGraIZCollector(CGraIZPointList *points, CGraIZVectorList *vectors, CGraIZRouteExpander *expander);
    int checkLinking() __asm__("FUN_08f3049c");
    CGraIZVector *findOnRoute(const CGraIZVector *vector) __asm__("FUN_08f305f4");
    CGraIZPoint *findConnected(const SGraIZPointKey *key, const SGraIZVectTree *tree) __asm__("FUN_08f3062c");
    int addSecondVector(const CGraIZVector *vector, unsigned int point, unsigned int second) __asm__("FUN_08f306dc");
    void sortAdjacent() __asm__("FUN_08f30794");
    short headingTo(int x, int y, unsigned short point) __asm__("FUN_08f30810");
    int linkPoint(CGraIZPoint *point, unsigned int index) __asm__("FUN_08f308a8");
    int linkAllPoints() __asm__("FUN_08f30b6c");
    int getVectTree(int way, int direction, SGraIZVectTree *const tree, int isReplaced) __asm__("FUN_08f30bcc");
    int insertVector(CGraIZVector *vector, unsigned short index, int isEnd, int isReplaced) __asm__("FUN_08f30c8c");
    int insertRoute() __asm__("FUN_08f31424");
    int collect(const CGraIZArea *area) __asm__("FUN_08f316f8");
    SGraIZManeuver *maneuvers() { return m_maneuvers; }
    void setManeuverCount(unsigned short count) { m_maneuverCount = count; }

private:
    CGraIZPointList *m_points;
    CGraIZVectorList *m_vectors;
    CGraIZRouteExpander *m_expander;
    const CGraIZArea *m_area;
    SGraIZManeuver m_maneuvers[4];
    unsigned short m_maneuverCount;
    unsigned int m_routeCount;
    SGraIZAdjacent m_adjacent[13];
    unsigned short m_adjacentCount;
    int m_error;
    int m_isInserting;
    int m_isComplete;
    int m_isIgnoring;
};

#endif
