/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
#include "SotTrace.h"
#include "CCISSotGpsMost.h"

struct SSegmentShape {
    int m_firstX;
    int m_firstY;
    int m_8[2];
    int m_lastX;
    int m_lastY;
    int m_24[11];
};

struct SCarPosition {
    int m_x;
    int m_y;
    int m_heading;
    unsigned int m_segment;
    char m_isOffRoad;
    int m_firstX;
    int m_firstY;
    int m_lastX;
    int m_lastY;
    int m_36[12];
};

struct SCarPositionMessage {
    int m_type;
    int m_id;
    int m_size;
    SCarPosition m_position;
};

extern const char s_carQueueFull[] __asm__("s_099283fc");
extern const char s_carPosition[] __asm__("s_09928430");

int isInvalidPoint(const void *point) __asm__("FUN_0827c2f0");
int readShape(int segment, int isReverse, SSegmentShape *shape) __asm__("FUN_082731a4");

void CCISSotGpsMost::sendCarPosition(const SNavPosition *const position)
{
    SCarPositionMessage message;
    SCarPosition *const car = &message.m_position;
    SSegmentShape shape;
    CGpsRingQueue *queue = CGpsRingQueue::instance();
    if (!queue || queue->readerCount() <= 0)
        return;
    memset(&message, 0, sizeof(message));
    message.m_type = 0;
    message.m_id = SGpsMessage::CarPosition;
    message.m_size = 0;
    if (isInvalidPoint(position))
        return;
    if (position->isSimulated()) {
        car->m_x = position->m_longitude;
        car->m_y = position->m_latitude;
    } else if (!isInvalidPoint(&position->m_matched)) {
        car->m_x = position->m_matched.m_x;
        car->m_y = position->m_matched.m_y;
        int segment = position->m_matchedSegment;
        if (segment) {
            car->m_segment = segment;
            if (!readShape(segment & 0xffff7ffe, segment & 1, &shape)) {
                car->m_firstX = shape.m_firstX;
                car->m_firstY = shape.m_firstY;
                car->m_lastX = shape.m_lastX;
                car->m_lastY = shape.m_lastY;
            }
        }
    } else {
        car->m_x = position->m_longitude;
        car->m_y = position->m_latitude;
        int segment = position->m_segment;
        if (segment) {
            car->m_segment = segment | (position->m_isReverse == 1);
            if (!readShape(segment, position->m_isReverse, &shape)) {
                car->m_firstX = shape.m_firstX;
                car->m_firstY = shape.m_firstY;
                car->m_lastX = shape.m_lastX;
                car->m_lastY = shape.m_lastY;
            }
        }
    }
    if (position->isSimulated() || (~position->m_flags & 1))
        car->m_isOffRoad = 1;
    else
        car->m_isOffRoad = 0;
    car->m_heading = position->m_heading;
    if (queue->put((SGpsMessage *)&message, sizeof(message), 0))
        sotTrace(&sotWarning, s_carQueueFull);
    m_carPositions++;
    if (m_isLogging)
        sotTrace(&sotWarning, s_carPosition, car->m_x, car->m_y, car->m_isOffRoad, car->m_heading, car->m_segment, car->m_firstX, car->m_firstY, car->m_lastX, car->m_lastY);
}
