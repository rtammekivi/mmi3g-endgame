/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: memset=0x0804b7cc */
#include "mmiMostOrder.h"

typedef struct SMostCapability {
    int m_number;
    int m_amount;
} SMostCapability;

typedef struct SMostCapabilities {
    int m_id;
    int m_type;
    int m_amount;
    SMostCapability m_capabilities[16];
} SMostCapabilities;

typedef struct SMostRouteOptions {
    int m_amount;
    unsigned char m_flags[32];
} SMostRouteOptions;

enum { CAPABILITIES_TYPE = 227, OPTIONS_TYPE = 229, CAPABILITY_AMOUNT = 6 };

extern const char s_line[] __asm__("s_09a22c38");
extern const char s_full[] __asm__("s_09a22cac");
extern const char s_file[] __asm__("s_09a22cc4");

void *memset(void *data, int value, unsigned size);

int mostSendCapabilities(SMostOwner *owner) __asm__("FUN_0939d480");
int mostSendRouteOptions(SMostOwner *owner) __asm__("FUN_0939d564");

static inline int hasEntry(const SMostContext *context, int kind)
{
    return mostFindEntry(&context->m_order->m_goal, kind, 0, 0);
}

int mostSendCapabilities(SMostOwner *owner)
{
    int i = 0;
    SMostContext *context = owner->m_context;
    SMostCapabilities *result = (SMostCapabilities *)mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_line, 44, s_full);
        return -4;
    }
    result->m_type = CAPABILITIES_TYPE;
    result->m_id = context->m_order->m_id;
    SMostCapability *capabilities = result->m_capabilities;
    for (i = 0; i < 16; i++) {
        capabilities[i].m_number = i;
        capabilities[i].m_amount = 0;
    }
    for (i = 0; i < 16; i++) {
        capabilities[i].m_number = i;
        switch (i) {
        case 1:
            capabilities[i].m_amount = 30;
            break;
        case 2:
            capabilities[i].m_amount = 1;
            break;
        case 3:
            capabilities[i].m_amount = 8;
            break;
        case 4:
            capabilities[i].m_amount = 1;
            break;
        case 5:
            capabilities[i].m_amount = 1;
            break;
        case 6:
            capabilities[i].m_amount = 1;
            break;
        }
    }
    result->m_amount = CAPABILITY_AMOUNT;
    mostSendResult(owner);
    return 0;
}

int mostSendRouteOptions(SMostOwner *owner)
{
    int kind;
    SMostContext *context = owner->m_context;
    const SMostLocation *location = &context->m_order->m_goal ? &context->m_order->m_goal : 0;
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_line, 92, s_full);
        return -4;
    }
    result->m_type = OPTIONS_TYPE;
    result->m_id = context->m_order->m_id;
    SMostRouteOptions *options = (SMostRouteOptions *)result->m_values;
    options->m_amount = 2;
    memset(options->m_flags, 0, sizeof(options->m_flags));
    if (!location)
        navTrace(&mostError, s_file, 100, 0);
    mostLastEntry(location, &kind, 0, 0);
    if (mostFindEntry(&context->m_order->m_goal, 260, 0, 0) || mostFindEntry(&context->m_order->m_goal, 384, 0, 0))
        options->m_flags[0] |= 4;
    if ((kind == 2 && hasEntry(context, 1)) || (((unsigned)(kind - 17) <= 80 || (unsigned)(kind - 1281) <= 2814) && hasEntry(context, 1))
        || (kind == 3 && hasEntry(context, 1) && hasEntry(context, 2))
        || (kind == 16 && hasEntry(context, 1) && hasEntry(context, 2))
        || (kind == 5 && hasEntry(context, 1) && hasEntry(context, 2) && hasEntry(context, 3))
        || (kind == 4 && hasEntry(context, 1) && hasEntry(context, 2) && hasEntry(context, 3)))
        options->m_flags[0] |= 2;
    if (context->m_order->m_goalId) {
        options->m_flags[0] |= 2;
        options->m_flags[0] &= ~4;
    }
    mostSendResult(owner);
    return 0;
}
