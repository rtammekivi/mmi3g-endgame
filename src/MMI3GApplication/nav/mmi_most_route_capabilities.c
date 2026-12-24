/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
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

enum { CAPABILITIES_TYPE = 227, CAPABILITY_AMOUNT = 6 };

extern const char s_line[] __asm__("s_09a22c38");
extern const char s_full[] __asm__("s_09a22cac");

int mostSendCapabilities(SMostOwner *owner) __asm__("FUN_0939d480");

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
