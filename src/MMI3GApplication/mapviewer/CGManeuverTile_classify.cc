/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGManeuverTile.h"

enum { NO_STREET = 0xffff };

enum {
    NODE_JUNCTION = 1,
    NODE_FORK_LEFT = 2,
    NODE_FORK_RIGHT = 3,
    NODE_SPLIT_LEFT = 4,
    NODE_SPLIT_RIGHT = 5,
    NODE_FORK = 6,
    NODE_CROSSING = 7,
    NODE_RESTRICTED = 8,
    NODE_TURN = 9,
    NODE_EXIT = 10
};

enum {
    SYMBOL_EXIT = 11,
    SYMBOL_JUNCTION = 13,
    SYMBOL_FORK_LEFT = 15,
    SYMBOL_FORK_RIGHT = 16,
    SYMBOL_SPLIT_LEFT = 17,
    SYMBOL_SPLIT_RIGHT = 18,
    SYMBOL_FORK = 19
};

void CGManeuverTile::classifyNode(unsigned short street, int direction)
{
    CGManeuverConnections connections;
    if (!m_streets || !m_nodes)
        return;
    const unsigned char amount = connectionAmount(street, direction, &connections, 0) + 1;
    const unsigned node = startNode(street, direction);
    if (node < m_nodeAmount && !m_nodes[node].m_kind)
        m_nodes[node].m_kind = NODE_JUNCTION;
    if (amount <= 2 || node >= m_nodeAmount)
        return;
    switch (amount) {
    case 3:
        if (m_nodes[node].m_kind == NODE_JUNCTION && connections.m_amounts[0] > 1) {
            if (restrictionAmount(street, direction, node) == 1) {
                int restrictedDirection = direction;
                const unsigned short start = street;
                street = restrictedStreet(street, &restrictedDirection);
                int widestDirection = restrictedDirection;
                int narrowestDirection = restrictedDirection;
                const int narrowest = narrowestTurn(start, &narrowestDirection);
                const int widest = widestTurn(start, &widestDirection);
                if (narrowest != NO_STREET)
                    m_nodes[node].m_kind = m_streets[(unsigned short)narrowest].type() == 0 ? NODE_FORK_RIGHT : NODE_FORK_LEFT;
                if (m_streets[narrowest].m_isDivided || m_streets[widest].m_isDivided)
                    m_nodes[node].m_kind = NODE_FORK;
            } else if (node < m_nodeAmount) {
                m_nodes[node].m_kind = NODE_RESTRICTED;
            }
        }
        if (m_nodes[node].m_kind != NODE_JUNCTION)
            return;
        if (connections.m_amount == 3) {
            const unsigned char restrictions = restrictionAmount(street, direction, node);
            if (node < m_nodeAmount) {
                if (restrictions == 1) {
                    m_nodes[node].m_kind = NODE_FORK;
                    int restrictedDirection = direction;
                    street = restrictedStreet(street, &restrictedDirection);
                    switch (forkSymbol(street, restrictedDirection, &connections)) {
                    case SYMBOL_EXIT:
                        m_nodes[node].m_kind = NODE_EXIT;
                        break;
                    case SYMBOL_FORK_LEFT:
                        m_nodes[node].m_kind = NODE_FORK_LEFT;
                        break;
                    case SYMBOL_FORK_RIGHT:
                        m_nodes[node].m_kind = NODE_FORK_RIGHT;
                        break;
                    case SYMBOL_SPLIT_LEFT:
                        m_nodes[node].m_kind = NODE_SPLIT_LEFT;
                        break;
                    case SYMBOL_SPLIT_RIGHT:
                        m_nodes[node].m_kind = NODE_SPLIT_RIGHT;
                        break;
                    case SYMBOL_FORK:
                        m_nodes[node].m_kind = NODE_FORK;
                        break;
                    case SYMBOL_JUNCTION:
                        m_nodes[node].m_kind = NODE_TURN;
                        break;
                    }
                } else {
                    m_nodes[node].m_kind = NODE_RESTRICTED;
                }
            }
        }
        break;
    case 4:
        if (connections.m_amounts[0] == 4)
            m_nodes[node].m_kind = NODE_CROSSING;
        break;
    }
    if (m_nodes[node].m_kind == NODE_JUNCTION && !connections.m_amounts[0])
        classifyFork(node, street, direction);
}
