/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: memset=0x0804b7cc */
#include "CRGManeuver.h"

void rgTrace(void *ctx, const char *format, ...) __asm__("FUN_08e832b0");
extern const char s_0945bb98[] __asm__("s_0945bb98");
extern const char s_0945bbd4[] __asm__("s_0945bbd4");
void *memset(void *s, int c, unsigned int n) __asm__("FUN_0804b7cc");

class CRGRouteList {
public:
    static CRGRouteList *instance() __asm__("FUN_0829908c");
    int offsetOf(int index) __asm__("FUN_0829899c");
};

void CRGManeuver::getManInfoKombiAndAction(int &kombi, int &action)
{
    switch (m_junctionType) {
    case 10:
    case 11:
        kombi = 3;
        break;
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 26:
        kombi = 4;
        rgTrace((void *)0x09cb7b44, s_0945bb98, m_id);
        break;
    default:
        if (m_kombiArrow > 0) {
            kombi = m_kombiArrowAlt ? 2 : 1;
            rgTrace((void *)0x09cb7b44, s_0945bbd4, m_id, kombi);
        } else {
            kombi = 0;
        }
        break;
    }
    action = 0;
    switch (m_actionType) {
    case 0:
        action = 0;
        break;
    case 1:
    case 2:
    case 5:
    case 6:
    case 17:
    case 18:
        action = 1;
        break;
    case 3:
        action = 6;
        break;
    case 7:
    case 11:
    case 22:
        action = 4;
        break;
    case 9:
    case 10:
        action = 5;
        break;
    case 12:
    case 13:
    case 16:
    case 19:
        action = 7;
        break;
    case 8:
    case 14:
    case 15:
        action = 2;
        break;
    case 20:
    case 21:
        action = 3;
        break;
    case 23:
        action = 8;
        break;
    case 4:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
        action = 0;
        break;
    }
}

void CRGManeuver::getManInfo(int &position, CRGManInfo &info)
{
    memset(&info, 0, sizeof(info));
    int start = CRGRouteList::instance()->offsetOf(m_way.m_offset);
    info.m_distance = position - start;
    int end = m_wayEnd == 1;
    info.m_flags = m_wayFlags | end;
    info.m_32 = m_way.m_44;
    if (isLast()) {
        position = start;
        info.m_nextFlags = 0;
    } else {
        position = CRGRouteList::instance()->offsetOf(m_nextWay.m_index) + m_nextWay.m_offset;
        int nextEnd = m_nextWayEnd == 1;
        info.m_nextFlags = m_nextWay.m_flags | nextEnd;
    }
    info.m_length = start - position;
    info.m_pair = m_pos.m_pair;
    int kombi, action;
    getManInfoKombiAndAction(kombi, action);
    info.m_kombi = kombi;
    info.m_action = action;
}
