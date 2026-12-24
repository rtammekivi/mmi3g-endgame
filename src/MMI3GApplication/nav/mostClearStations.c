/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
#include "mmiMostOrder.h"

void mostClearStations(SMostOwner *owner) __asm__("FUN_09396214");

void mostClearStations(SMostOwner *owner)
{
    owner->m_context->m_stationAmount = 0;
    for (int i = 0; i < 16; i++)
        owner->m_context->m_stations[i] = -1;
    owner->m_context->m_9354 = 0;
    owner->m_context->m_9356 = 0;
}
