/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strlen=0x0804cc08 strcpy=0x08048cd0 */
#include "mmiMostOrder.h"

typedef struct SMostDeviation {
    unsigned short m_size;
    unsigned short m_previous;
    int m_length;
    int m_segment;
    int m_kind;
    int m_direction;
    char m_text[1];
} SMostDeviation;

typedef struct SMostDeviationResult {
    int m_first;
    int m_flags;
    SMostTextList m_list;
} SMostDeviationResult;

enum { LIST_SIZE = 896, TEXT_OFFSET = 20, TEXT_SIZE = 100, DEVIATION_RESULT = 97, DEVIATION_LENGTH = 1, LENGTH_FLAGS = 19 };

extern const char s_line[] __asm__("s_09a20050");
extern const char s_text[] __asm__("s_09a200c4");
extern const char s_full[] __asm__("s_09a2012c");
extern const char s_number[] __asm__("s_09a20144");
extern const char s_unknown[] __asm__("s_09a20148");

unsigned strlen(const char *text);
char *strcpy(char *target, const char *source);
int formatText(char *buffer, unsigned size, const char *format, ...) __asm__("FUN_08e85840");
const char *mostSendText(SMostOwner *owner, int value, int id, int kind, const char *text) __asm__("FUN_08ef5d3c");

SMostDeviation *mostAddDeviation(SMostTextList *list, int segment, int kind, const char *text, int direction, int length,
    SMostDeviation *previous) __asm__("FUN_09394de0");
int mostSendDeviations(SMostOwner *owner) __asm__("FUN_09394ec4");

SMostDeviation *mostAddDeviation(SMostTextList *list, int segment, int kind, const char *text, int direction, int length,
    SMostDeviation *entry)
{
    SMostDeviation *previous;
    int space;
    if (!entry) {
        space = LIST_SIZE;
        entry = (SMostDeviation *)list->m_data;
        previous = 0;
        list->m_amount = 0;
        list->m_flags = 0;
    } else {
        previous = entry;
        entry = (SMostDeviation *)((char *)entry + entry->m_size);
        space = (char *)list + sizeof(SMostTextList) - (char *)entry;
    }
    entry->m_size = 0;
    entry->m_previous = previous ? previous->m_size : 0;
    entry->m_segment = segment;
    entry->m_kind = kind;
    entry->m_text[0] = 0;
    entry->m_direction = direction;
    entry->m_length = length;
    if (space <= TEXT_OFFSET) {
        navTrace(&mostError, s_line, 89, space);
        return previous;
    }
    if (!text)
        return previous;
    int size = (strlen(text) + TEXT_OFFSET + 4) & ~3;
    if (size > space) {
        navTrace(&mostError, s_line, 94, size);
        return previous;
    }
    strcpy(entry->m_text, text);
    entry->m_size = size;
    list->m_amount++;
    return entry;
}

static inline void sendError(SMostOwner *owner, int type, int id, const char *text)
{
    mostSendText(owner, type, id, -1, text);
}

int mostSendDeviations(SMostOwner *owner)
{
    char text[TEXT_SIZE];
    SMostContext *context = owner->m_context;
    const SMostOrder *order = context->m_order;
    if (order->m_values[3] == DEVIATION_LENGTH) {
        int amount = order->m_values[1];
        int id = order->m_values[0];
        int first = order->m_values[2];
        int skipped = 0;
        SMostDeviation *previous = 0;
        SMostOrder *result = mostOpenResult(owner);
        if (!result) {
            navTrace(&mostError, s_text, 126, s_full);
            return -4;
        }
        result->m_type = DEVIATION_RESULT;
        result->m_id = context->m_order->m_id;
        SMostDeviationResult *deviations = (SMostDeviationResult *)result->m_data;
        SMostTextList *list = &deviations->m_list;
        deviations->m_first = id;
        deviations->m_flags = LENGTH_FLAGS;
        list->m_amount = 0;
        list->m_flags = 0;
        int i;
        for (i = 1; i < 10 && list->m_amount < amount; i++) {
            if (skipped >= first) {
                formatText(text, sizeof(text), s_number, i * 10);
                previous = mostAddDeviation(list, 0, 1, text, 0, 0, previous);
            } else {
 skipped++;
 }
        }
        for (i = 1; i <= 10 && list->m_amount < amount; i++) {
            if (skipped >= first) {
                formatText(text, sizeof(text), s_number, i * 100);
                previous = mostAddDeviation(list, 0, 1, text, 0, 0, previous);
            } else {
 skipped++;
 }
        }
        mostSendResult(owner);
        return 0;
    }
    sendError(owner, order->m_type, order->m_id, s_unknown);
    return 0;
}
