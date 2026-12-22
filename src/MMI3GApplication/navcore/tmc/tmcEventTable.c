/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: bsearch=0x08049600 */
#include "tmcData.h"

void *bsearch(const void *key, const void *base, unsigned count, unsigned size,
              int (*compare)(const void *left, const void *right));

enum { TMC_QUANTIFIER_MASK = 0x7c0000 };

typedef struct TmcQuantifier {
    int m_kind;
    short m_value;
    short m_reserved6;
} TmcQuantifier;

extern const TmcEventInfo s_eventCodes[2048] __asm__("d_0942a950");
extern const unsigned char s_combinedEvents[256] __asm__("d_0942a850");
extern const TmcEventPart s_eventParts[473][4] __asm__("d_09428ac0");
extern const TmcQuantifier s_directionalQuantifiers[] __asm__("d_0942c950");
extern const TmcQuantifier s_quantifiers[] __asm__("d_0942ca30");

int tmcCompareParts(const void *left, const void *right) __asm__("FUN_08255e00");

void tmcMessageClasses(const TmcMessageData *message, unsigned *classes)
{
    int i;
    *classes = 0;
    for (i = message->m_flags.m_eventIndex; i >= 0; i--)
        tmcAddEventClass(message->m_events[i].m_event, classes);
}

int tmcEventQuantifier(unsigned event, short *value, int combined, int number)
{
    int result = 0;
    if (event <= 0x7ff && value) {
        const TmcQuantifier *quantifiers;
        const TmcEventInfo *code = &s_eventCodes[event];
        switch (number) {
        case 1:
            quantifiers = s_quantifiers;
            break;
        case 2:
        case 3:
            quantifiers = s_directionalQuantifiers;
            break;
        default:
            return result;
        }
        result = quantifiers[code->m_quantifier].m_kind;
        *value = quantifiers[code->m_quantifier].m_value;
        code = tmcEventInfo(event);
        if (combined && *(const unsigned *)code & TMC_QUANTIFIER_MASK) {
            result = quantifiers[code->m_quantifier].m_kind;
            *value = quantifiers[code->m_quantifier].m_value;
        }
    }
    return result;
}

unsigned tmcEventKind(unsigned event)
{
    unsigned result = 0;
    if (event <= 0x7ff)
        result = s_eventCodes[event].m_kind;
    return result;
}

const TmcEventPart *tmcEventParts(unsigned event)
{
    TmcEventPart key;
    if (event <= 0x7ff) {
        const unsigned mask = s_combinedEvents[event >> 3];
        if (mask && mask & (1 << (event & 7))) {
            key.m_event = event;
            return bsearch(&key, s_eventParts, 473, sizeof(s_eventParts[0]), tmcCompareParts);
        }
    }
    return 0;
}
