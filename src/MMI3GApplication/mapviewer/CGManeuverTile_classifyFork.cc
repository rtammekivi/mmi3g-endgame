/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGManeuverTile.h"

enum {
    MAX_STEPS = 30,
    NO_ROAD_CLASS = 8,
    NODE_TURN = 9,
    STRAIGHT_ANGLE = 14
};

void CGManeuverTile::classifyFork(int node, int street, int direction)
{
    if (!m_nodes || !m_streets)
        return;
    int lowest = NO_ROAD_CLASS;
    int current = street;
    unsigned short steps = MAX_STEPS;
    unsigned short streets[2] = { 0, 0 };
    int nextDirection = direction;
    unsigned short amount = 0;
    do {
        if (this->street(current).roadClass() < (unsigned short)lowest) {
            lowest = this->street(current).roadClass();
            amount = 1;
            streets[0] = current;
        } else if (this->street(current).roadClass() == (unsigned short)lowest &&
                   streetType(current) == streetType(streets[0]) &&
                   this->street(current).type() == this->street(streets[0]).type()) {
            streets[1] = current;
            amount++;
        }
        current = narrowestTurn(current, &nextDirection);
    } while (current != street && --steps);
    if (amount == 2) {
        m_nodes[node].m_c = streets[0];
        m_nodes[node].m_e = streets[1];
        m_nodes[node].m_kind = NODE_TURN;
    }
    if (m_nodes[node].m_kind == NODE_TURN)
        return;
    current = street;
    steps = MAX_STEPS;
    lowest = NO_ROAD_CLASS;
    nextDirection = direction;
    do {
        int otherDirection = nextDirection;
        int other = narrowestTurn(current, &otherDirection);
        unsigned short otherSteps = MAX_STEPS;
        while (other != street && --otherSteps) {
            if (this->street(current).roadClass() < (unsigned short)lowest ||
                this->street(other).roadClass() < (unsigned short)lowest) {
                short angle = angleBetween(current, this->street(current).m_firstNode == node,
                                           other, this->street(other).m_lastNode == node);
                if (angle < 0)
                    angle = -angle;
                if (angle > 180)
                    angle = 360 - angle;
                if (angle <= STRAIGHT_ANGLE) {
                    lowest = this->street(current).roadClass();
                    if (this->street(other).roadClass() < lowest)
                        lowest = this->street(other).roadClass();
                    m_nodes[node].m_c = current;
                    m_nodes[node].m_e = other;
                    m_nodes[node].m_kind = NODE_TURN;
                }
            }
            other = narrowestTurn(other, &otherDirection);
        }
        current = narrowestTurn(current, &nextDirection);
    } while (current != street && --steps);
}
