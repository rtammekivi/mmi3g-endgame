/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: memset=0x0804b7cc */
#include "mmiMostOrder.h"

void *memset(void *target, int value, unsigned size);

extern const char s_file[] __asm__("s_09919520");

int mostGetLanguageId(int kind) __asm__("FUN_08ef7b1c");
void initDestination(SMostDestination *destination) __asm__("FUN_08ef2aa0");
int openStore(void) __asm__("FUN_081fcc00");
void *openResults(void) __asm__("FUN_081fcbe4");
void *openRequests(void) __asm__("FUN_081fcb74");

void mostInitContext(SMostContext *context) __asm__("FUN_08ef50b8");

void mostInitContext(SMostContext *context)
{
    memset(context, 0, sizeof(*context));
    context->m_0 = mostGetLanguageId(0);
    if (!context->m_0) {
        navTrace(&mostError, s_file, 159, 0);
        context->m_0 = 1;
    }
    initDestination(&context->m_destination);
    context->m_updates = openStore();
    context->m_results = openResults();
    context->m_requests = openRequests();
    if (!context->m_updates)
        navTrace(&mostError, s_file, 167, 0);
    if (!context->m_results)
        navTrace(&mostError, s_file, 168, 0);
    if (!context->m_requests)
        navTrace(&mostError, s_file, 169, 0);
}
