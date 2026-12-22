/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc _ZN16CKdvMetaArrayPosC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeaderP16SKdvMetaArrayPos=0x08ed69a6 _ZN16CKdvMetaArrayPosD1Ev=0x08ed6994 _ZN13CKdvMetaArrayC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeader=0x08ed7124 _ZN13CKdvMetaArrayC1EP16CKdvSubArrayPoolPK19SKdvMetaArrayHeader=0x08ed713a _ZN13CKdvMetaArrayD1Ev=0x08ed7150 _ZN21CKdvMetaArrayIteratorC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeaderi=0x08ed743c */
#include "kdvWay.h"

static inline int isSet(int value)
{
    int result;
    if (value)
        result = 1;
    else
        result = 0;
    return result;
}

void openWayPos(SKdvWayPos *pos, SKdvWay *way)
{
    pos->m_way = way;
    if (way) {
        pos->m_id = way->m_id;
        CKdvMetaArrayPos position(subArrayPool(), &pos->m_way->m_twids, &pos->m_position);
        position.toStart();
        CKdvMetaArrayPos saved(subArrayPool(), &pos->m_way->m_twids, &pos->m_savedPosition);
        saved.invalidate();
    } else
        pos->m_id = 0;
    pos->m_error = 0;
    pos->m_unknown20 = 0;
    pos->m_isValid = 0;
    pos->m_remaining = 0;
    pos->m_remainingCentimeters = 0;
    pos->m_start = 0;
    pos->m_startCentimeters = 0;
    clearWayInfo(&pos->m_infos[3]);
    pos->m_unknown52 = -2;
}

int isWayAtEnd(SKdvWayPos *pos)
{
    if (updateWay(pos))
        return 1;
    CKdvMetaArrayPos position(subArrayPool(), &pos->m_way->m_twids, &pos->m_position);
    return isSet(position.isLastIndex());
}

int isAtEnd(SKdvWayPos *pos)
{
    if (updateWayPos(pos))
        return 1;
    CKdvMetaArrayPos position(subArrayPool(), &pos->m_way->m_twids, &pos->m_position);
    return isSet(position.isLastIndex());
}

int isAtStart(SKdvWayPos *pos)
{
    if (updateWayPos(pos))
        return 1;
    CKdvMetaArrayPos position(subArrayPool(), &pos->m_way->m_twids, &pos->m_position);
    return isSet(position.isInFirst());
}

void setStart(SKdvWayPos *pos, int start)
{
    if (!checkWayPos(pos) || (pos && pos->m_isValid)) {
        pos->m_start = start;
        pos->m_startCentimeters = start * 100;
    }
}

void setRemaining(SKdvWayPos *pos, int remaining)
{
    if (!checkWayPos(pos) || (pos && pos->m_isValid)) {
        pos->m_remaining = remaining;
        pos->m_remainingCentimeters = remaining * 100;
    }
}

int remainingOf(SKdvWayPos *pos)
{
    if (checkWayPos(pos) && !(pos && pos->m_isValid))
        return -1;
    return pos->m_remaining;
}

int startOf(SKdvWayPos *pos)
{
    if (checkWayPos(pos) && !(pos && pos->m_isValid))
        return -1;
    return pos->m_start;
}

int lengthOf(SKdvWayPos *pos)
{
    if (checkWayPos(pos))
        return -1;
    return pos->m_infos[3].m_length;
}

int twidCountOf(SKdvWayPos *pos)
{
    if (updateWayPos(pos))
        return -1;
    return pos->m_way->m_info.m_count;
}
