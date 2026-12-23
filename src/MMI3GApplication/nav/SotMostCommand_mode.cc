/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c */
#include "SotTrace.h"
#include "SotMostCommand.h"

extern const char s_nullPointer[] __asm__("s_09927fc0");
extern const char s_utilization[] __asm__("s_09928048");
extern const char s_automatic[] __asm__("s_09928084");
extern const char s_equidistant[] __asm__("s_099280ac");
extern const char s_unknownMode[] __asm__("s_099280dc");
extern const char s_active[] __asm__("s_09928104");
extern const char s_inactive[] __asm__("s_0992812c");

int SotMostCommand::getUtilization(const SotUtilizationRequest *request, SotUtilization *reply)
{
    int time = 0;
    int distance = 0;
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 41);
        return 0;
    }
    SotWayPointList *points = m_tracer->points();
    if (!request) {
        sotTrace(&sotError, s_nullPointer, 44);
        return 0;
    }
    if (!reply) {
        sotTrace(&sotError, s_nullPointer, 45);
        return 0;
    }
    reply->m_time = request->m_time;
    reply->m_usage = 0;
    reply->m_distance = 0;
    reply->m_count = 0;
    reply->m_remainingDistance = 0xffff;
    reply->m_remainingTime = 0xffff;
    if (!points->isEmpty() && request->m_time != -1) {
        int position;
        int marked = m_tracer->countMarked();
        time = request->m_time;
        points->rewind();
        SotWayPoint *point;
        do {
            position = points->position();
            point = points->next();
        } while (point && point->time() < time);
        if (point) {
            time = point->time();
            point = points->next();
            while (point) {
                distance += point->distance();
                point = points->next();
            }
            int count = points->count() - position;
            if (count > 1) {
                int remaining = points->usedCount() - marked;
                if (remaining <= 0)
                    remaining = 0;
                point = points->last();
                if (!point) {
                    sotTrace(&sotError, s_nullPointer, 93);
                    return 0;
                }
                int duration = point->time() - time;
                reply->m_count = count;
                int remainingDistance = distance * remaining / (count - 1);
                int remainingTime = duration * remaining / (count - 1);
                reply->m_usage = count * 255 / (count + remaining);
                reply->m_distance = distance / 100;
                if (reply->m_distance > 0xffff)
                    reply->m_distance = 0xffff;
                reply->m_remainingDistance = remainingDistance / 100;
                if (reply->m_remainingDistance > 0xffff)
                    reply->m_remainingDistance = 0xffff;
                reply->m_remainingTime = remainingTime / 60;
                if (reply->m_remainingTime > 0xffff)
                    reply->m_remainingTime = 0xffff;
            }
        }
    }
    sotTrace(&sotDebug, s_utilization, request->m_time, time, reply->m_usage, reply->m_distance,
             reply->m_remainingDistance, reply->m_remainingTime, reply->m_count);
    return 1;
}

int SotMostCommand::setMode(const SotModeRequest *request, int *mode)
{
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 135);
        return 0;
    }
    if (!request) {
        sotTrace(&sotError, s_nullPointer, 136);
        return 0;
    }
    if (!mode) {
        sotTrace(&sotError, s_nullPointer, 137);
        return 0;
    }
    switch (request->m_mode) {
    case SotOperatingMode::Automatic:
        m_tracer->mode().setAutomatic();
        *mode = SotOperatingMode::Automatic;
        sotTrace(&sotDebug, s_automatic);
        break;
    case SotOperatingMode::Equidistant:
        m_tracer->mode().setEquidistant(request->m_spacing * 100);
        *mode = SotOperatingMode::Equidistant;
        sotTrace(&sotDebug, s_equidistant, m_tracer->mode().spacing(0));
        break;
    default:
        sotTrace(&sotError, s_unknownMode);
        return 0;
    }
    m_tracer->notifyAll();
    return 1;
}

int SotMostCommand::setActive(const int *mode, int *time)
{
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 208);
        return 0;
    }
    if (!mode) {
        sotTrace(&sotError, s_nullPointer, 209);
        return 0;
    }
    if (!time) {
        sotTrace(&sotError, s_nullPointer, 210);
        return 0;
    }
    SotWayPointList *points = m_tracer->points();
    SotWayPoint *point;
    switch (*mode) {
    case 1:
        m_tracer->mode().resume();
        point = points->first();
        if (point)
            *time = point->time();
        sotTrace(&sotDebug, s_active);
        return 1;
    case 2:
        m_tracer->mode().suspend();
        point = points->last();
        if (point)
            *time = point->time();
        sotTrace(&sotDebug, s_inactive);
        return 1;
    default:
        sotTrace(&sotError, s_unknownMode);
        return 0;
    }
}
