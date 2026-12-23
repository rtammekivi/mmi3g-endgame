/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CGTrailController.h"

int convertPosition(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08ca85c4");
void sendLayerEvent(CGHydraServer *server) __asm__("FUN_080b0fe4");

extern const CGTraceInfo listInfo __asm__("d_09815160");
extern const char tooNewText[] __asm__("s_09814ba0");
extern const char tooOldText[] __asm__("s_09814be0");
extern const char tooSmallText[] __asm__("s_09814c20");
extern const char moreText[] __asm__("s_09814c70");
extern const char emptyText[] __asm__("s_09814c78");
extern const char ignoredText[] __asm__("s_09814c7c");
extern const char finishedText[] __asm__("s_09814c88");
extern const char updatingText[] __asm__("s_09814c94");
extern const char arrivedText[] __asm__("s_09814ca0");
extern const char negativeText[] __asm__("s_09814cc8");
extern const char deletedText[] __asm__("s_09814cd8");
extern const char replacedText[] __asm__("s_09814ce0");
extern const char rangeText[] __asm__("s_09814ce8");
extern const char insideText[] __asm__("s_09814d08");
extern const char outsideText[] __asm__("s_09814d0c");
extern const char oldText[] __asm__("s_09814d10");
extern const char beforeText[] __asm__("s_09814d28");
extern const char afterText[] __asm__("s_09814d48");
extern const char indexText[] __asm__("s_09814d68");
extern const char indexCondition[] __asm__("s_09814d90");
extern const char newText[] __asm__("s_09814db0");

void CGTrailController::notifyTrackpointListArrived(const CMostTrackpointData &data, const int hasMore)
{
    CGTraceScope scope(&listInfo);
    if (!m_tile.isValid())
        return;
    int isIgnored = 0;
    if (m_readPosition >= 10)
        isIgnored = 1;
    if (!m_updates[m_readPosition].m_kind && !m_isUpdating)
        return;
    m_isUpdating = 0;
    if (data.count() > 0) {
        if (data.at(0).m_stamp > m_updates[m_readPosition].m_last) {
            CGTRACE(CGTRACE_CALL, &listInfo, (tooNewText));
            isIgnored = 1;
        }
        if (data.at(data.count() - 1).m_stamp < m_updates[m_readPosition].m_first) {
            CGTRACE(CGTRACE_CALL, &listInfo, (tooOldText));
            isIgnored = 1;
        }
        int end = m_updates[m_readPosition].m_firstIndex + m_updates[m_readPosition].m_added + data.count() - 1;
        if (end > m_updates[m_readPosition].m_lastIndex) {
            CGTRACE(CGTRACE_CALL, &listInfo, (tooSmallText));
            return;
        }
    }
    int isFinished = 0;
    if (!hasMore || !data.count() || isIgnored)
        isFinished = 1;
    CGTRACE(CGTRACE_CALL, &listInfo, (arrivedText, data.count(), hasMore ? moreText : emptyText, isIgnored ? ignoredText : emptyText, isFinished ? finishedText : emptyText, m_204 ? updatingText : emptyText));
    if (isIgnored) {
        completeSyncWithNavi();
        return;
    }
    if (m_updates[m_readPosition].m_lastIndex < 0) {
        CGTRACE(CGTRACE_WARNING, &listInfo, (negativeText));
        doTrackpointUpdates(0);
        return;
    }
    if (!m_updates[m_readPosition].m_added) {
        m_204 = 1;
        if (!m_updates[m_readPosition].m_isSync) {
            addUpdateBounds(1, m_updates[m_readPosition].m_firstIndex, m_updates[m_readPosition].m_lastIndex);
            cloneTrackpointBuffer();
            CGTRACE(CGTRACE_CALL, &listInfo, (rangeText, m_updates[m_readPosition].m_firstIndex, m_updates[m_readPosition].m_lastIndex, m_updates[m_readPosition].m_kind ? deletedText : replacedText));
            for (int i = m_updates[m_readPosition].m_firstIndex - 3; i <= m_updates[m_readPosition].m_lastIndex + 5; i++) {
                if (i >= 0 && i <= m_tile->lastIndex() && m_tile->list()[i].m_stamp) {
                    int isInside = 0;
                    if (i >= m_updates[m_readPosition].m_firstIndex && i <= m_updates[m_readPosition].m_lastIndex)
                        isInside = 1;
                    CGTRACE(CGTRACE_CALL, &listInfo, (oldText, isInside ? insideText : outsideText, i, m_tile->list()[i].m_stamp, m_tile->list()[i].m_x, m_tile->list()[i].m_y));
                }
            }
        }
    }
    int index = m_updates[m_readPosition].m_lastIndex - m_updates[m_readPosition].m_added;
    int added = 0;
    for (int i = 0; i < data.count(); i++) {
        if (data.at(i).m_stamp < m_startIndex) {
            CGTRACE(CGTRACE_CALL, &listInfo, (beforeText, i, index, data.at(i).m_stamp, data.at(i).m_x, data.at(i).m_y));
            continue;
        }
        if (m_tile->lastIndex() >= 0 && data.at(i).m_stamp >= m_tile->list()[m_tile->lastIndex()].m_stamp && index != m_tile->lastIndex()) {
            CGTRACE(CGTRACE_CALL, &listInfo, (afterText, i, index, data.at(i).m_stamp, data.at(i).m_x, data.at(i).m_y));
            continue;
        }
        if (index < 0) {
            CGCHECK(2, &listInfo, 1074, indexCondition, (indexText));
            break;
        }
        int x;
        int y;
        convertPosition(5, data.at(i).m_x, data.at(i).m_y, 3, &x, &y);
        m_tile->list()[index].m_stamp = data.at(i).m_stamp;
        m_tile->list()[index].m_x = x;
        m_tile->list()[index].m_y = y;
        m_tile->list()[index].m_course = data.at(i).m_course;
        m_tile->list()[index].m_distance = data.at(i).m_distance;
        m_tile->list()[index].m_16 = data.at(i).m_20;
        m_tile->list()[index].m_20 = data.at(i).m_28;
        extendBounds(x, y);
        CGTRACE(CGTRACE_CALL, &listInfo, (newText, i, index, data.at(i).m_stamp, data.at(i).m_x, data.at(i).m_y, x, y));
        index--;
        added++;
    }
    if (!isFinished) {
        m_updates[m_readPosition].m_last = data.at(data.count() - 1).m_stamp - 1;
        m_updates[m_readPosition].m_added += added;
        doTrackpointUpdates(1);
        return;
    }
    if (m_updates[m_readPosition].m_added)
        addUpdateBounds(0, m_updates[m_readPosition].m_firstIndex, m_updates[m_readPosition].m_lastIndex);
    if (!m_isOpen && m_tile->bounds().m_isValid) {
        sendLayerEvent(m_server);
        m_isOpen = 1;
    }
    int position = m_tile->bounds().m_length;
    m_tile->bounds().m_length++;
    int destination = m_tile->bounds().m_length;
    clearPoints(m_updates[m_readPosition].m_firstIndex, index);
    if (m_tile->lastIndex() < 0)
        invalidateBounds();
    m_204 = 0;
    m_nextTile->bounds().m_length++;
    m_nextTile = m_tile;
    notifyBounds(position, destination);
    m_updates[m_readPosition].m_first = 0;
    m_updates[m_readPosition].m_last = 0;
    m_updates[m_readPosition].m_firstIndex = 0;
    m_updates[m_readPosition].m_lastIndex = 0;
    m_updates[m_readPosition].m_added = 0;
    m_updates[m_readPosition].m_kind = 0;
    doTrackpointUpdates(0);
}
