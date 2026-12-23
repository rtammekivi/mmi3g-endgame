/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN20SotWayPointExtractorC1EP17SotWayPointTracerP15SotWayPointListS3_=0x08f3a348 memset=0x0804b7cc */
#include "SotTrace.h"
#include "SotWayPointExtractor.h"

extern const char s_nullPointer[] __asm__("s_09925370");

SotWayPointExtractor::SotWayPointExtractor(SotWayPointTracer *tracer, SotWayPointList *source, SotWayPointList *target)
{
    m_tracer = tracer;
    m_source = source;
    m_target = target;
    memset(&m_origin, 0, sizeof(m_origin));
    m_isUpright = 0;
    m_slope = 0.0;
    m_offset = 0.0;
    m_minX = -1;
    m_maxX = 0;
    m_minY = -1;
    m_maxY = 0;
    m_endX = 0;
    m_endY = 0;
    m_tolerance = 100;
    m_minLength = 300;
    m_isGeometric = 0;
    m_isMerging = 0;
    memset(&m_origin, 0, sizeof(m_origin));
}

void SotWayPointExtractor::setOrigin(int index)
{
    SotWayPoint *point = m_source->at(index);
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 50);
        return;
    }
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 52);
        return;
    }
    m_tracer->toPoint(point, &m_origin);
    m_endY = 0;
    m_endX = 0;
}

int SotWayPointExtractor::moveOrigin(int index, SotWayPoint *point)
{
    if (index > m_source->count())
        return 0;
    SotWayPoint *source = m_source->at(index);
    if (!source) {
        sotTrace(&sotError, s_nullPointer, 271);
        return 0;
    }
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 273);
        return 0;
    }
    *point = *source;
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 276);
        return 0;
    }
    SNavPoint end;
    m_tracer->toPoint(source, &end);
    m_endX = distanceX(&end, &m_origin);
    m_endY = distanceY(&end, &m_origin);
    return 1;
}
