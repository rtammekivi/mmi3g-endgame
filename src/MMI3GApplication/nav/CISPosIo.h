#ifndef CISPOSIO_H
#define CISPOSIO_H

#pragma interface

#include "CISPos.h"

class CISPosIo {
public:
    void writeSatellites(SPosSatelliteMessage *message) __asm__("FUN_08ee0ebc");
    void writeSummary() __asm__("FUN_08ee11b0");
    void write() __asm__("FUN_08ee1368");
    void clear() __asm__("FUN_08ee1dd4");
    void save() __asm__("FUN_08ee1e18");
    void load() __asm__("FUN_08ee1ec0");
    void start() __asm__("FUN_08ee1fd0");
    void traceStart() __asm__("FUN_08ee1d94");

    SPosResult m_result;
    SPosSummary m_summary;
    SStartPosition m_start;
};

#endif
