/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
#include "SotTrace.h"
#include "CCISSotGpsMost.h"

extern const char s_sensorQueueFull[] __asm__("s_099282f8");
extern const char s_sensorData[] __asm__("s_0992832c");
extern const char s_dummyQueueFull[] __asm__("s_09928360");
extern const char s_positionQueueFull[] __asm__("s_09928394");
extern const char s_position[] __asm__("s_099283c4");

int convertCoordinates(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08e81000");

void CCISSotGpsMost::sendSensorData(const SNavPosition *const position)
{
    CGpsRingQueue *queue = CGpsRingQueue::instance();
    if (!queue || queue->readerCount() <= 0) {
        growQueue();
        sotTrace(&sotWarning, s_sensorQueueFull);
        return;
    }
    SGpsMessage message;
    memset(&message, 0, sizeof(message));
    message.m_type = 0;
    message.m_id = SGpsMessage::SensorData;
    message.m_size = 0;
    message.m_values[5] = position->m_ticks;
    message.m_values[6] = position->m_rightTicks;
    message.m_values[7] = position->m_leftTicks;
    message.m_values[8] = position->m_52;
    message.m_values[9] = position->m_country;
    message.m_values[10] = position->m_region;
    if (m_isLogging)
        sotTrace(&sotDebug, s_sensorData, message.m_values[5], message.m_values[6], message.m_values[7], message.m_values[9], message.m_values[10]);
    if (queue->put(&message, sizeof(message), 0))
        sotTrace(&sotWarning, s_sensorQueueFull);
}

void CCISSotGpsMost::sendDummyPosition()
{
    CGpsRingQueue *queue = CGpsRingQueue::instance();
    if (!queue || queue->readerCount() <= 0) {
        growQueue();
        sotTrace(&sotWarning, s_dummyQueueFull);
        return;
    }
    SGpsMessage message;
    memset(&message, 0, sizeof(message));
    message.m_type = 0;
    message.m_id = SGpsMessage::Position;
    message.m_size = 0;
    message.m_values[0] = m_reliability.property();
    if (queue->put(&message, sizeof(message), 0))
        sotTrace(&sotWarning, s_dummyQueueFull);
}

void CCISSotGpsMost::sendPosition(const SNavPosition *position)
{
    CGpsRingQueue *queue = CGpsRingQueue::instance();
    if (!queue || queue->readerCount() <= 0) {
        growQueue();
        sotTrace(&sotWarning, s_positionQueueFull);
        return;
    }
    SGpsMessage message;
    memset(&message, 0, sizeof(message));
    message.m_type = 0;
    message.m_id = SGpsMessage::Position;
    message.m_size = 0;
    message.m_values[0] = m_reliability.property();
    message.m_values[3] = (position->m_heading + 270) % 360 * 256 / 360;
    message.m_values[4] = position->m_speed * 1000 / 36;
    convertCoordinates(3, position->m_longitude, position->m_latitude, 5, &message.m_values[1], &message.m_values[2]);
    if (m_isLogging)
        sotTrace(&sotDebug, s_position, message.m_values[0], message.m_values[1], message.m_values[2], message.m_values[3], message.m_values[4]);
    if (queue->put(&message, sizeof(message), 0))
        sotTrace(&sotWarning, s_positionQueueFull);
}
