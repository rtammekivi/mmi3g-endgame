/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CMostTrackpointDataC1Ev=0x08e30234 _ZN19CMostTrackpointDataD1Ev=0x08e30654 memcpy=0x08049910 */
#include "CGTrailController.h"

void sendLayerEvent(CGHydraServer *server) __asm__("FUN_080b0fe4");
int convertPosition(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08ca85c4");

extern const CGTraceInfo updatedInfo __asm__("d_0981516c");
extern const CGTraceInfo queueInfo __asm__("d_09815124");
extern const CGTraceInfo latestInfo __asm__("d_0981513c");
extern const char deletedText[] __asm__("s_09814e14");
extern const char insertedText[] __asm__("s_09814e18");
extern const char emptyText[] __asm__("s_09814c78");
extern const char updatedText[] __asm__("s_09814e1c");
extern const char noStampText[] __asm__("s_098147b4");
extern const char noBorderText[] __asm__("s_098147cc");
extern const char requestFailedText[] __asm__("s_098147ec");
extern const char tooOldText[] __asm__("s_098148a4");
extern const char tooEarlyText[] __asm__("s_098148dc");
extern const char latestText[] __asm__("s_09814920");
extern const char tooManyText[] __asm__("s_09814964");

inline int isEitherNull(unsigned first, unsigned second)
{
    return first == 0 | second == 0;
}

void CGTrailController::notifyTrackpointsUpdated(unsigned first, unsigned last, unsigned count, const int isDeleted, const int isInserted)
{
    CGTraceScope scope(&updatedInfo);
    if (last < m_startIndex)
        return;
    if (!m_tile.isValid())
        return;
    if (first == last) {
        if (m_first.m_stamp == first) {
            if (isInserted) {
                if (!m_192) {
                    m_192 = 1;
                    return;
                }
            }
        }
    }
    if (isEitherNull(first, last))
        return;
    if (m_tile->lastIndex() < 0)
        return;
    if (last < m_tile->list()[0].m_stamp)
        return;
    if (first > m_tile->list()[m_tile->lastIndex()].m_stamp)
        return;
    if (!isInserted) {
        if (!isDeleted)
            return;
    }
    unsigned start = first;
    if (start < m_startIndex)
        start = m_startIndex;
    if (start < m_tile->list()[0].m_stamp)
        start = m_tile->list()[0].m_stamp;
    unsigned end = last;
    if (end > m_tile->list()[m_tile->lastIndex()].m_stamp)
        end = m_tile->list()[m_tile->lastIndex()].m_stamp;
    CGTRACE(CGTRACE_CALL, &updatedInfo, (updatedText, first, start, last, end, count, isDeleted ? deletedText : emptyText, isInserted ? insertedText : emptyText));
    pushTrackpointUpdate(start, end, isDeleted, 0);
    doTrackpointUpdates(0);
}

void CGTrailController::doTrackpointUpdates(int isRepeat)
{
    CGTraceScope scope(&queueInfo);
    if (m_isUpdating)
        return;
    if (m_writePosition >= 10)
        return;
    if (!isRepeat && m_readPosition == m_writePosition)
        return;
    if (!m_tile.isValid())
        return;
    unsigned position = m_readPosition;
    if (!isRepeat) {
        position++;
        if (position >= 10)
            position = 0;
    }
    m_readPosition = position;
    if (!m_updates[m_readPosition].m_last) {
        CGTRACE(CGTRACE_WARNING, &queueInfo, (noStampText));
        return;
    }
    if (!isRepeat) {
        int first = -1;
        int last = -1;
        if (m_updates[m_readPosition].m_isSync) {
            cloneTrackpointBuffer();
            addUpdateBounds(1, 0, m_tile->lastIndex());
            first = 0;
            last = m_tileSize;
            if (m_tile->lastIndex() >= 0) {
                m_tile->list()[m_tileSize] = m_tile->list()[m_tile->lastIndex()];
            } else {
                m_tile->list()[m_tileSize].m_x = 0;
                m_tile->list()[m_tileSize].m_y = 0;
            }
            m_tile->setLastIndex(m_tileSize);
        } else {
            findRange(m_updates[m_readPosition].m_first, m_updates[m_readPosition].m_last, first, last);
        }
        m_updates[m_readPosition].m_firstIndex = first;
        m_updates[m_readPosition].m_lastIndex = last;
        if (m_updates[m_readPosition].m_firstIndex < 0 || m_updates[m_readPosition].m_lastIndex < 0) {
            CGTRACE(CGTRACE_WARNING, &queueInfo, (noBorderText, m_updates[m_readPosition].m_firstIndex, m_updates[m_readPosition].m_lastIndex));
            doTrackpointUpdates(0);
            return;
        }
    }
    if (m_updates[m_readPosition].m_kind) {
        CMostTrackpointData data;
        notifyTrackpointListArrived(data, 0);
    } else if (!requestTrackpoints(m_updates[m_readPosition].m_first, m_updates[m_readPosition].m_last)) {
        CGTRACE(CGTRACE_WARNING, &queueInfo, (requestFailedText));
        return;
    } else {
        m_isUpdating = 1;
    }
}

void CGTrailController::notifyNewLatestTrackpoint(const CMostTrackpoint &trackpoint)
{
    CGTraceScope scope(&latestInfo);
    if (!m_tile.isValid())
        return;
    if (!trackpoint.m_stamp || (!trackpoint.m_x && !trackpoint.m_y))
        return;
    m_latest = m_first;
    m_first = trackpoint;
    m_192 = 0;
    if (trackpoint.m_stamp < m_startIndex) {
        CGTRACE(CGTRACE_CALL, &latestInfo, (tooOldText, trackpoint.m_stamp, trackpoint.m_x, trackpoint.m_y, m_startIndex));
        return;
    }
    if (m_tile->lastIndex() >= 0 && trackpoint.m_stamp <= m_tile->list()[m_tile->lastIndex()].m_stamp) {
        CGTRACE(CGTRACE_WARNING, &latestInfo, (tooEarlyText, trackpoint.m_stamp, trackpoint.m_x, trackpoint.m_y, m_tile->list()[m_tile->lastIndex()].m_stamp, m_tile->lastIndex()));
        completeSyncWithNavi();
        return;
    }
    m_184 += trackpoint.m_distance;
    m_188++;
    if (m_184 >= m_56 || m_188 >= m_60)
        requestBufferCheck();
    if (!m_current.m_stamp || m_first.m_stamp < m_current.m_stamp)
        m_current = trackpoint;
    int isAdded = 0;
    if (m_tile->lastIndex() + 1 < m_tile->size()) {
        int x;
        int y;
        convertPosition(5, trackpoint.m_x, trackpoint.m_y, 3, &x, &y);
        int index = m_tile->lastIndex() + 1;
        m_tile->setLastIndex(index);
        m_tile->list()[index].m_stamp = trackpoint.m_stamp;
        m_tile->list()[index].m_x = x;
        m_tile->list()[index].m_y = y;
        m_tile->list()[index].m_course = trackpoint.m_course;
        m_tile->list()[index].m_distance = trackpoint.m_distance;
        m_tile->list()[index].m_16 = trackpoint.m_20;
        m_tile->list()[index].m_20 = trackpoint.m_28;
        extendBounds(x, y);
        isAdded = 1;
    }
    CGTRACE(CGTRACE_CALL, &latestInfo, (latestText, m_tile->list()[m_tile->lastIndex()].m_x, m_tile->list()[m_tile->lastIndex()].m_y, m_tile->list()[m_tile->lastIndex()].m_course, m_tile->list()[m_tile->lastIndex()].m_distance, m_tile->list()[m_tile->lastIndex()].m_stamp, m_tile->list()[m_tile->lastIndex()].m_16, m_tile->list()[m_tile->lastIndex()].m_20, m_tile->lastIndex(), isAdded));
    addUpdateBounds(1, m_tile->lastIndex() - 1, m_tile->lastIndex());
    if (!m_isOpen && m_tile->bounds().m_isValid) {
        sendLayerEvent(m_server);
        m_isOpen = 1;
    }
    int position = m_tile->bounds().m_length;
    m_tile->bounds().m_length++;
    int destination = m_tile->bounds().m_length;
    if (!m_204)
        notifyBounds(position, destination);
    int limit = m_count + (int)m_maximumDifference;
    if (m_tile->lastIndex() >= limit && !m_isUpdating) {
        CGTRACE(CGTRACE_CALL, &latestInfo, (tooManyText, m_tile->lastIndex(), limit));
        requestBufferCheck();
    }
}
