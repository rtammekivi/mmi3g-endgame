/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "scoutLabel.h"

extern ScoutQueue s_queues[] __asm__("d_09c45728");
extern short s_firstQueue __asm__("d_09c45790");
extern short s_secondQueue __asm__("d_09c45804");
extern short s_sortSteps __asm__("d_09c42656");
extern short s_insertSteps __asm__("d_09c42658");
extern int s_searchError __asm__("d_09c4528c");
extern const char s_argumentError[] __asm__("s_09427874");
extern const char s_file[] __asm__("s_094278dc");

enum { SCOUT_QUEUE_STEPS = 1000, SCOUT_ERROR_QUEUED = 12, SCOUT_ERROR_QUEUE = 15, SCOUT_ERROR_SORT = 17 };

int scoutQueueLevel(int level, int isLocal, int isSlow) __asm__("FUN_0824587c");
void scoutFindFirst(ScoutQueue *queue, ScoutLabel **slot) __asm__("FUN_082458b4");
ScoutLabel **scoutQueueSlot(ScoutQueue *queue, const ScoutLabel *label) __asm__("FUN_082458f0");
void scoutClearQueue(ScoutQueue *queue) __asm__("FUN_0824593c");
ScoutQueue *scoutOpenQueue(int index) __asm__("FUN_0824599c");
ScoutLabel *scoutTakeLabel(ScoutQueue *queue) __asm__("FUN_08245a00");
void scoutSortQueue(ScoutQueue *queue) __asm__("FUN_08245dec");
int scoutLowestLevel(ScoutQueue *queue) __asm__("FUN_082460b8");
void scoutDropLabel(ScoutQueue *queue, ScoutLabel *label, ScoutLabel **link, ScoutLabel **slot) __asm__("FUN_082463e8");

int scoutQueueLevel(int level, int isLocal, int isSlow)
{
    int index = level;
    if (level > 7 || (level == 7 && isLocal))
        index = (short)(level + 1);
    return (short)(23 - (index * 2 + isSlow));
}

void scoutFindFirst(ScoutQueue *queue, ScoutLabel **slot)
{
    ScoutLabel **const end = &queue->m_labels[SCOUT_QUEUE_LEVELS];
    ScoutLabel **next = slot + 1;
    while (!*next && next < end)
        next++;
    queue->m_first = next;
}

ScoutLabel **scoutQueueSlot(ScoutQueue *queue, const ScoutLabel *label)
{
    const unsigned options = label->m_options;
    int level = (options >> 9) & 15;
    if (level > 7 || (level == 7 && (options & 7) <= 2))
        level = (short)(level + 1);
    return &queue->m_labels[(short)(23 - (level * 2 + ((label->m_options >> 13) & 1)))];
}

void scoutClearQueue(ScoutQueue *queue)
{
    short i;
    if (!queue) {
        tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_ARGUMENT, 448, errorText(SCOUT_ERROR_ARGUMENT));
        return;
    }
    for (i = 0; i <= SCOUT_QUEUE_LEVELS; i++)
        queue->m_labels[i] = 0;
    queue->m_first = &queue->m_labels[SCOUT_QUEUE_LEVELS];
    queue->m_waiting = 0;
    queue->m_count = 0;
}

ScoutQueue *scoutOpenQueue(int index)
{
    ScoutQueue *queue;
    switch (index) {
    case 0:
        s_firstQueue = index;
        break;
    case 1:
        s_secondQueue = index;
        break;
    }
    queue = &s_queues[index];
    scoutClearQueue(queue);
    return queue;
}

ScoutLabel *scoutTakeLabel(ScoutQueue *queue)
{
    ScoutLabel **slot;
    ScoutLabel *label;
    if (!queue) {
        tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_ARGUMENT, 476, errorText(SCOUT_ERROR_ARGUMENT));
        return 0;
    }
    slot = queue->m_first;
    label = *slot;
    if (label) {
        ScoutLabel *const next = label->m_next;
        *slot = next;
        if (!next)
            scoutFindFirst(queue, slot);
        label->m_flags &= ~SCOUT_LABEL_QUEUED;
        if ((label->m_options & SCOUT_LABEL_STATE) == SCOUT_LABEL_NEW && (int)(label->m_options & 7) <= s_roadLevel)
            queue->m_count--;
    }
    return label;
}

int scoutLowestLevel(ScoutQueue *queue)
{
    short i;
    short level = 7;
    if (!queue) {
        tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_ARGUMENT, 869, errorText(SCOUT_ERROR_ARGUMENT));
        return 0;
    }
    for (i = 0; i < SCOUT_QUEUE_LEVELS; i++) {
        const ScoutLabel *label = queue->m_labels[i];
        while (label) {
            const int current = label->m_options & 7;
            if (current < level)
                level = current;
            label = label->m_next;
        }
    }
    return level;
}

void scoutDropLabel(ScoutQueue *queue, ScoutLabel *label, ScoutLabel **link, ScoutLabel **slot)
{
    if (!queue) {
        tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_ARGUMENT, 1079, errorText(SCOUT_ERROR_ARGUMENT));
        return;
    }
    if (label) {
        *link = label->m_next;
        if ((label->m_options & SCOUT_LABEL_STATE) == SCOUT_LABEL_NEW && (int)(label->m_options & 7) <= s_roadLevel)
            queue->m_count--;
        scoutFreeLabel(label, 0);
        if (link == slot && !*link)
            scoutFindFirst(queue, &queue->m_labels[-1]);
    }
}

void scoutRemoveLabel(ScoutQueue *queue, ScoutLabel *label)
{
    ScoutLabel **slot;
    ScoutLabel *first;
    ScoutLabel *previous;
    if (!queue) {
        tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_ARGUMENT, 499, errorText(SCOUT_ERROR_ARGUMENT));
        return;
    }
    if (!label) {
        tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_ARGUMENT, 500, errorText(SCOUT_ERROR_ARGUMENT));
        return;
    }
    slot = scoutQueueSlot(queue, label);
    if (!hasOption(label->m_flags, SCOUT_LABEL_QUEUED))
        assertionFailed(0, s_file, 506);
    label->m_flags &= ~SCOUT_LABEL_QUEUED;
    first = *slot;
    if (first == label) {
        if ((label->m_options & SCOUT_LABEL_STATE) == SCOUT_LABEL_NEW && (int)(label->m_options & 7) <= s_roadLevel)
            queue->m_count--;
        *slot = label->m_next;
        if (!*slot)
            scoutFindFirst(queue, &queue->m_labels[-1]);
        return;
    }
    previous = first;
    while (previous) {
        ScoutLabel *const next = previous->m_next;
        if (next == label) {
            if ((next->m_options & SCOUT_LABEL_STATE) == SCOUT_LABEL_NEW && (int)(next->m_options & 7) <= s_roadLevel)
                queue->m_count--;
            previous->m_next = label->m_next;
            return;
        }
        previous = next;
    }
}

void scoutInsertLabel(ScoutQueue *queue, ScoutLabel *label)
{
    ScoutLabel **slot;
    ScoutLabel *first;
    ScoutLabel *previous;
    if (!queue) {
        tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_ARGUMENT, 565, errorText(SCOUT_ERROR_ARGUMENT));
        return;
    }
    if (!label) {
        tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_ARGUMENT, 566, errorText(SCOUT_ERROR_ARGUMENT));
        return;
    }
    if (queue->m_index != ((label->m_options >> 21) & 1))
        assertionFailed(0, s_file, 572);
    if (hasOption(label->m_flags, SCOUT_LABEL_QUEUED))
        longjmp(s_errorContext, SCOUT_ERROR_QUEUED);
    slot = scoutQueueSlot(queue, label);
    if ((label->m_options & SCOUT_LABEL_STATE) == SCOUT_LABEL_NEW && (int)(label->m_options & 7) <= s_roadLevel)
        queue->m_count++;
    label->m_flags |= SCOUT_LABEL_QUEUED;
    first = *slot;
    if (!first || label->m_priority <= first->m_priority) {
        label->m_next = first;
        *slot = label;
        if (!label->m_next && slot < queue->m_first)
            queue->m_first = slot;
        return;
    }
    previous = first;
    for (s_insertSteps = 1; s_insertSteps < SCOUT_QUEUE_STEPS; s_insertSteps++) {
        ScoutLabel *const next = previous->m_next;
        if (!next || label->m_priority <= next->m_priority) {
            previous->m_next = label;
            label->m_next = next;
            return;
        }
        previous = next;
    }
    longjmp(s_errorContext, SCOUT_ERROR_QUEUE);
}

void scoutSortQueue(ScoutQueue *queue)
{
    short i;
    ScoutLabel **slot = queue->m_labels;
    if (!queue) {
        tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_ARGUMENT, 709, errorText(SCOUT_ERROR_ARGUMENT));
        return;
    }
    for (i = 0; i < SCOUT_QUEUE_LEVELS; i++) {
        ScoutLabel *const head = *slot++;
        if (head) {
            ScoutLabel *label = head;
            s_sortSteps = 0;
            while (label->m_next) {
                ScoutLabel *next;
                if (++s_sortSteps > SCOUT_QUEUE_STEPS) {
                    s_searchError = SCOUT_ERROR_SORT;
                    return;
                }
                next = label->m_next;
                if (label->m_priority > next->m_priority) {
                    label->m_next = next->m_next;
                    next->m_flags &= ~SCOUT_LABEL_QUEUED;
                    if ((next->m_options & SCOUT_LABEL_STATE) == SCOUT_LABEL_NEW &&
                        (int)(next->m_options & 7) <= s_roadLevel)
                        queue->m_count--;
                    scoutInsertLabel(queue, next);
                } else {
                    label = next;
                }
            }
        }
    }
}
