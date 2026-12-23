/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN17SotWayPointMarkerC1Ei=0x08f35b32 _ZN14SotMostCommandC1EP17SotWayPointTracer=0x08f39438 memset=0x0804b7cc */
#include "SotTrace.h"
#include "SotMostCommand.h"

struct SotNotification {
    enum {
        WayPointsDeleted = 4008,
        MemoryUsed = 4010,
        LatestPoint = 4011,
        ModeChanged = 4041
    };

    int m_type;
    int m_id;
    int m_size;
    union {
        int m_values[226];
        SotWayPointRecord m_latest;
        SotUpdateNotification m_update;
        SotMemoryNotification m_memory;
        SotModeNotification m_mode;
    } m_data;
};

class SotRingQueue {
public:
    static SotRingQueue *instance() __asm__("FUN_081fca40");
    int readerCount() __asm__("FUN_08ea1d10");
    int put(const void *message, unsigned int size, int flags) __asm__("FUN_08ea1938");
};

extern const char s_nullPointer[] __asm__("s_09926378");
extern const char s_extracted[] __asm__("s_09926428");
extern const char s_ringFull[] __asm__("s_0992642c");
extern const char s_notWritten[] __asm__("s_09926474");
extern const char s_noPoint[] __asm__("s_099264ac");
extern const char s_info[] __asm__("s_09926538");

const int &longerOf(const int &left, const int &right) __asm__("FUN_082c44f8");

int SotWayPointTracer::reorganize(int kind)
{
    switch (kind) {
    case 0:
        return keepAll();
    case 1:
        return reduceByLength();
    case 2:
        return reduceByTime();
    }
    return 0;
}

void SotWayPointTracer::markExtract()
{
    const SotWayPoint *previous = 0;
    SotWayPointMarker marker(isMarking());
    if (!isMarking())
        return;
    int count = m_extract.count();
    for (int i = 0; i < count; i++) {
        SotWayPoint *point = m_extract.at(i);
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 98);
            return;
        }
        if (point->isExtracted()) {
            if (point->isMarked())
                marker.markText(point, s_extracted, 4);
            else
                marker.markPoint(point, 4);
            if (previous)
                marker.markLine(point, previous, 4);
            previous = point;
        }
    }
}

int SotWayPointTracer::notify(int kind)
{
    SotMostCommand command(this);
    SotNotification notification;
    memset(&notification, 0, sizeof(notification));
    notification.m_type = 0;
    switch (kind) {
    case 0:
        notification.m_id = SotNotification::LatestPoint;
        if (!command.notifyLatest(&notification.m_data.m_latest))
            return 0;
        break;
    case 1:
        notification.m_id = SotNotification::WayPointsDeleted;
        if (!command.notifyUpdate(&notification.m_data.m_update))
            return 0;
        break;
    case 2:
        notification.m_id = SotNotification::MemoryUsed;
        if (!command.notifyMemory(&notification.m_data.m_memory))
            return 0;
        break;
    case 3:
        notification.m_id = SotNotification::ModeChanged;
        if (!command.notifyMode(&notification.m_data.m_mode))
            return 0;
        break;
    }
    SotRingQueue *queue = SotRingQueue::instance();
    if (!queue || queue->readerCount() <= 0) {
        sotTrace(&sotWarning, s_ringFull, notification.m_id, 71);
        return 0;
    }
    if (queue->put(&notification, sizeof(notification), 0)) {
        sotTrace(&sotWarning, s_notWritten, 78);
        return 0;
    }
    return 1;
}

int SotWayPointTracer::publish(int first, int last)
{
    int isLatestSent = 1;
    int isUpdateSent = 1;
    if (last)
        isLatestSent = notify(0);
    if (first)
        isUpdateSent = notify(1);
    int isSent = 0;
    if (isLatestSent) {
        if (isUpdateSent)
            isSent = 1;
    }
    return isSent;
}

void SotWayPointTracer::traceInfo()
{
    int lengthReduced;
    int timeReduced;
    int marked;
    int reducedTime;
    int reducedDistance;
    int time;
    int distance;
    int count = m_points.count();
    int capacity = m_points.capacity();
    marked = lengthReduced = timeReduced = reducedTime = reducedDistance = time = distance = 0;
    if (!m_points.isEmpty()) {
        int i = 0;
        SotWayPoint *point = m_points.first();
        if (!point) {
            sotTrace(&sotError, s_noPoint, 155);
            return;
        }
        while (point->isMarked() && i < count - 1) {
            i++;
            point = m_points.at(i);
            if (!point) {
                sotTrace(&sotError, s_noPoint, 159);
                return;
            }
        }
        marked = i;
        if (i > 0) {
            point = m_points.first();
            i = 0;
        }
        while (point->isLengthReduced() && i < count - 1) {
            i++;
            point = m_points.at(i);
            if (!point) {
                sotTrace(&sotError, s_noPoint, 171);
                return;
            }
        }
        lengthReduced = i;
        if (i > 0) {
            point = m_points.first();
            i = 0;
        }
        while (point->isTimeReduced() && i < count - 1) {
            i++;
            point = m_points.at(i);
            if (!point) {
                sotTrace(&sotError, s_noPoint, 183);
                return;
            }
        }
        timeReduced = i;
        int reduced = longerOf(lengthReduced, timeReduced);
        if (reduced > 0) {
            for (i = marked; i < reduced; i++) {
                point = m_points.at(i);
                if (!point) {
                    sotTrace(&sotError, s_noPoint, 193);
                    return;
                }
                reducedDistance += point->distance();
                if (i == marked)
                    reducedTime = point->time();
            }
            point = m_points.at(reduced);
            if (!point) {
                sotTrace(&sotError, s_noPoint, 201);
                return;
            }
            reducedTime = point->time() - reducedTime;
        }
        for (i = reduced; i < count; i++) {
            point = m_points.at(i);
            if (!point) {
                sotTrace(&sotError, s_noPoint, 208);
                return;
            }
            distance += point->distance();
            if (i == reduced)
                time = point->time();
        }
        point = m_points.last();
        if (!point) {
            sotTrace(&sotError, s_noPoint, 216);
            return;
        }
        time = point->time() - time;
    }
    sotTrace(&sotDebug, s_info, capacity, count, marked, lengthReduced, timeReduced, distance, time, reducedDistance, reducedTime);
}
