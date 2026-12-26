/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strnicmp=0x0804c2bc strcmp=0x0804bcd4 strncpy=0x0804b1ac */
#include "mmiMostOrder.h"

enum { ORDER_TEXT = 2, RESULT_TEXT = 3, RESULT_SIZE = 512 };

extern SMostEvent *debugEvent __asm__("d_09da0bd4");
extern const char s_text[] __asm__("s_09a20160");
extern const char s_wrongOrder[] __asm__("s_09a201d0");
extern const char s_acline[] __asm__("s_09a201dc");
extern const char s_noResult[] __asm__("s_09a201e4");
extern const char s_aclineTrace[] __asm__("s_09a201f0");
extern const char s_ackey[] __asm__("s_09a20204");
extern const char s_ackeyTrace[] __asm__("s_09a2020c");
extern const char s_mtc[] __asm__("s_09a20220");
extern const char s_mtcFormat[] __asm__("s_09a20228");
extern const char s_mtcTrace[] __asm__("s_09a20234");
extern const char s_unknownTrace[] __asm__("s_09a20248");
extern const char s_unknown[] __asm__("s_09a2025c");
extern const char s_silent[] __asm__("s_09a20268");
extern const char s_full[] __asm__("s_09a2026c");

int strnicmp(const char *first, const char *second, unsigned size);
int strcmp(const char *first, const char *second);
char *strncpy(char *target, const char *source, unsigned size);
int formatText(char *buffer, unsigned size, const char *format, ...) __asm__("FUN_08e85840");
const char *runCommand(const char *text, int key) __asm__("FUN_08e8542c");

int mostHandleDebugText(SMostOwner *owner, SMostEvent *event) __asm__("FUN_09395040");

int mostHandleDebugText(SMostOwner *owner, SMostEvent *event)
{
    char line[128];
    SMostContext *context = owner->m_context;
    const char *answer;
    debugEvent = event;
    SMostOrder *order = context->m_order;
    if (order->m_type != ORDER_TEXT) {
        navTrace(&mostError, s_text, 71, s_wrongOrder);
        return -1;
    }
    const char *text = order->m_data;
    if (!strnicmp(text, s_acline, 6)) {
        text += 6;
        while (*text == ' ')
            text++;
        answer = runCommand(text, 0);
        navTrace(&mostInfo, s_aclineTrace, text, answer ? answer : s_noResult);
    } else if (!strnicmp(text, s_ackey, 5)) {
        text += 5;
        while (*text == ' ')
            text++;
        char key = *text;
        answer = runCommand(0, key);
        navTrace(&mostInfo, s_ackeyTrace, key, answer ? answer : s_noResult);
    } else if (!strnicmp(text, s_mtc, 4)) {
        formatText(line, sizeof(line), s_mtcFormat, context->m_order->m_id, order->m_data + 4);
        answer = runCommand(line, 0);
        navTrace(&mostInfo, s_mtcTrace, text, answer ? answer : s_noResult);
    } else {
        navTrace(&mostNotice, s_unknownTrace, text);
        answer = s_unknown;
    }
    if (!answer)
        answer = s_noResult;
    if (!strcmp(answer, s_silent))
        return 0;
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_text, 121, s_full);
        return -4;
    }
    result->m_type = RESULT_TEXT;
    result->m_id = context->m_order->m_id;
    strncpy(result->m_data, answer, RESULT_SIZE);
    result->m_data[RESULT_SIZE - 1] = 0;
    for (;;) {
        mostSendResult(owner);
        return 0;
    }
}
