/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
#include "xacHouse.h"


int xacHasHouseNumber(const SXacHouse *house, int number)
{
    if (!house) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 867);
        return -1;
    }
    if (number > 0xffff && house->m_version <= 4)
        number = (number & 1) ? 0xffff : 0xfffe;
    switch (house->m_leftKind) {
    case 1:
    case 5:
        if (number == house->m_leftFirst)
            return 1;
        break;
    case 2:
    case 6:
    case 8:
    case 10:
    case 14:
        if (house->m_leftFirst <= house->m_leftLast) {
            if (number >= house->m_leftFirst && number <= house->m_leftLast)
                return 1;
        } else {
            if (number >= house->m_leftLast && number <= house->m_leftFirst)
                return 1;
        }
        break;
    case 3:
    case 7:
    case 9:
    case 11:
    case 15:
        if ((number & 1) == (house->m_leftFirst & 1)) {
            if (house->m_leftFirst <= house->m_leftLast) {
                if (number >= house->m_leftFirst && number <= house->m_leftLast)
                    return 1;
            } else {
                if (number >= house->m_leftLast && number <= house->m_leftFirst)
                    return 1;
            }
        }
        break;
    }
    switch (house->m_rightKind) {
    case 1:
    case 5:
        if (number == house->m_rightFirst)
            return 1;
        break;
    case 2:
    case 6:
    case 8:
    case 10:
    case 12:
    case 14:
        if (house->m_rightFirst <= house->m_rightLast) {
            if (number >= house->m_rightFirst && number <= house->m_rightLast)
                return 1;
        } else {
            if (number >= house->m_rightLast && number <= house->m_rightFirst)
                return 1;
        }
        break;
    case 3:
    case 7:
    case 9:
    case 11:
    case 13:
    case 15:
        if ((number & 1) == (house->m_rightFirst & 1)) {
            if (house->m_rightFirst <= house->m_rightLast) {
                if (number >= house->m_rightFirst && number <= house->m_rightLast)
                    return 1;
            } else {
                if (number >= house->m_rightLast && number <= house->m_rightFirst)
                    return 1;
            }
        }
        break;
    }
    return 0;
}
