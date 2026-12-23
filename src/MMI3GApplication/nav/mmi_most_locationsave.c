/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strcpy=0x08048cd0 */
#include "mmiMostOrder.h"

char *strcpy(char *target, const char *source);

extern const char s_noLocation[] __asm__("s_099194bc");
extern const char s_wrongOrder[] __asm__("s_099194f0");

const SMostLocation *mostGetOrderLocation(const SMostContext *context) __asm__("FUN_08ef4f30");
int mostCopyLocation(SMostLocation *target, const SMostLocation *source) __asm__("FUN_08ef4fd0");
int mostSaveLocation(SMostContext *context) __asm__("FUN_08ef505c");

const SMostLocation *mostGetOrderLocation(const SMostContext *context)
{
    switch (context->m_order->m_type) {
    case 42:
        return &context->m_order->m_location;
    case 34:
        return &context->m_order->m_location;
    case 31:
        return (const SMostLocation *)&context->m_order->m_data[20];
    case 38:
        return &context->m_order->m_location;
    case 48:
        return &context->m_order->m_location;
    case 45:
        return &context->m_order->m_location;
    case 128:
        return (const SMostLocation *)context->m_order->m_data;
    case 2300:
        return &context->m_order->m_location;
    }
    navTrace(&mostNotice, s_noLocation, context->m_order->m_type);
    return 0;
}

int mostCopyLocation(SMostLocation *target, const SMostLocation *source)
{
    int count;
    target->m_1088 = source->m_1088;
    target->m_1092 = source->m_1092;
    for (count = 0; count < 8 && source->m_entries[count].m_kind > 0; count++) {
        SMostLocationEntry *entry = &target->m_entries[count];
        const SMostLocationEntry *from = &source->m_entries[count];
        entry->m_value = from->m_value;
        entry->m_kind = from->m_kind;
        strcpy(entry->m_text, from->m_text);
    }
    if (count < 8)
        target->m_entries[count].m_kind = 0;
    return count;
}

int mostSaveLocation(SMostContext *context)
{
    const SMostLocation *location = mostGetOrderLocation(context);
    if (location)
        return mostCopyLocation(&context->m_location, location);
    navTrace(&mostError, s_wrongOrder, context->m_order->m_type);
    return -1;
}
