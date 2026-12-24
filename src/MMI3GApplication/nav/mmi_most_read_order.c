/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strncpy=0x0804b1ac */
#include "mmiMostOrder.h"

enum { ORDER_EVENT = 19, NAME_SIZE = 16 };
enum { NO_ORDER = 1, ORDER_DROPPED };

typedef struct SMostOrderEvent {
    short m_kind;
    short m_2;
    char m_name[NAME_SIZE];
    char m_message[NAME_SIZE];
    int m_type;
    int m_id;
} SMostOrderEvent;

extern const char s_file[] __asm__("s_09a22fa0");
extern const char s_noName[] __asm__("s_09a23038");
extern const char s_debugString[] __asm__("s_09a2303c");
extern const char s_state[] __asm__("s_09a23048");
extern const char s_diskInfo[] __asm__("s_09a23054");
extern const char s_versionInfo[] __asm__("s_09a23060");
extern const char s_update[] __asm__("s_09a2306c");
extern const char s_loadFile[] __asm__("s_09a23078");
extern const char s_queryVersions[] __asm__("s_09a23084");
extern const char s_mediaBase[] __asm__("s_09a23094");
extern const char s_unknownMessage[] __asm__("s_09a230a0");
extern const char s_unknown[] __asm__("s_09a230c4");

char *strncpy(char *target, const char *source, unsigned size);
const SMostOrder *peekRing(void *ring, int a, int b) __asm__("FUN_09389334");
int removeRingItem(void *ring) __asm__("FUN_08ea1958");
void mostDumpOrder(const SMostOrder *order, CTmcTraceLevel *level) __asm__("FUN_08ef88b8");

int mostReadOrder(SMostOwner *owner, const SMostOrder *order, SMostOrderEvent *event) __asm__("FUN_0939df7c");

int mostReadOrder(SMostOwner *owner, const SMostOrder *order, SMostOrderEvent *event)
{
    if (!owner || !event) {
        navTrace(&mostError, s_file, 351, -2);
        return -2;
    }
    int result = NO_ORDER;
    const SMostOrder *current;
    if (order)
        current = order;
    else
        current = peekRing(owner->m_context->m_updates, 0, 0);
    if (current) {
        owner->m_context->m_order = (SMostOrder *)current;
        mostDumpOrder(current, &mostInfo);
        event->m_kind = ORDER_EVENT;
        event->m_type = current->m_type;
        event->m_id = current->m_id;
        event->m_2 = 1;
        result = 0;
        strncpy(event->m_name, s_noName, NAME_SIZE);
        switch (current->m_type) {
        case 2:
            strncpy(event->m_message, s_debugString, NAME_SIZE);
            break;
        case 4:
            event->m_type = 1;
            strncpy(event->m_message, s_state, NAME_SIZE);
            break;
        case 3025:
            strncpy(event->m_message, s_diskInfo, NAME_SIZE);
            break;
        case 16:
            strncpy(event->m_message, s_versionInfo, NAME_SIZE);
            break;
        case 14:
            strncpy(event->m_message, s_update, NAME_SIZE);
            break;
        case 2302:
            strncpy(event->m_message, s_loadFile, NAME_SIZE);
            break;
        case 2304:
            strncpy(event->m_message, s_queryVersions, NAME_SIZE);
            break;
        case 3901:
            result = ORDER_DROPPED;
            owner->m_context->m_9380 = current->m_values[0];
            removeRingItem(owner->m_context->m_updates);
            break;
        case 3039:
            strncpy(event->m_message, s_mediaBase, NAME_SIZE);
            break;
        default:
            navTrace(&mostNotice, s_unknownMessage, current->m_type);
            strncpy(event->m_message, s_unknown, NAME_SIZE);
            break;
        }
    }
    return result;
}
