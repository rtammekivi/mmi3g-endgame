/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strcmp=0x0804bcd4 */
#include "mmiMostOrder.h"

enum { VOICE_RESULT = 3043, NOT_IMPLEMENTED = -100, NOT_SUPPORTED = -1 };
enum { VOICE_GUIDANCE = 5, VOICE_SPECIAL = 6, VOICE_COMMAND = 256, VOICE_GROUP = 257, VOICE_LAST_GROUP = 259 };
enum { COMMAND_NO_ROUTE = 67, TOPIC_CALC_ROUTE = 2 };

typedef struct CSpeechRequest {
    int m_id;
    char m_text[256];
    int m_260;
} CSpeechRequest;

typedef struct SMostVoice {
    int m_id;
    int m_command;
    char m_text[128];
} SMostVoice;

extern const char s_file[] __asm__("s_09a20ecc");
extern const char s_noArgument[] __asm__("s_09a20f3c");
extern const char s_trigger[] __asm__("s_09a20f40");
extern const char s_noRoute[] __asm__("s_09a20f68");
extern const char s_noRouteFormat[] __asm__("s_09a20f80");
extern const char s_isSpeaking[] __asm__("s_09a20f88");
extern const char s_send[] __asm__("s_09a20fb4");
extern const char s_calcRoute[] __asm__("s_09a20fd0");
extern const char s_unknownText[] __asm__("s_09a20fdc");
extern const char s_isBusy[] __asm__("s_09a2100c");
extern const char s_textFormat[] __asm__("s_09a21048");
extern const char s_commandFormat[] __asm__("s_09a2104c");
extern const char s_groupFormat[] __asm__("s_09a21054");
extern const char s_supported[] __asm__("s_09a21060");
extern const char s_implemented[] __asm__("s_09a2106c");
extern const char s_notHandled[] __asm__("s_09a21074");
extern const char s_noResult[] __asm__("s_09a210a4");

int strcmp(const char *first, const char *second);
int formatText(char *buffer, unsigned size, const char *format, ...) __asm__("FUN_08e85840");
int runCommand(const char *command) __asm__("FUN_082f6aa4");
int isSpeaking(void) __asm__("FUN_082f1d28");
void speechInit(CSpeechRequest *request) __asm__("FUN_082ba9c8");
int speechBegin(CSpeechRequest *request) __asm__("FUN_082baa14");
int speechFinish(CSpeechRequest *request, int id) __asm__("FUN_082bab28");
int speechPlay(CSpeechRequest *request, int id) __asm__("FUN_082bab4c");
int speechIsBusy(CSpeechRequest *request) __asm__("FUN_082bab8c");
int speechAddTopic(CSpeechRequest *request, int id, int kind, int topic) __asm__("FUN_082bac30");

int mostTriggerVoice(SMostOwner *owner, void *event, void *data) __asm__("FUN_09397f50");

static inline int isDone(int result)
{
    int done = NOT_SUPPORTED;
    if (result)
        done = 1;
    else
        done = 0;
    return done;
}

static inline int sendCommand(const char *command)
{
    navTrace(&mostInfo, s_send, command);
    return runCommand(command);
}

static inline int speakText(char *command, const char *text)
{
    int result = 0;
    if (!strcmp(text, s_noRoute)) {
        formatText(command, 100, s_noRouteFormat, COMMAND_NO_ROUTE);
        if (isSpeaking())
            navTrace(&mostWarning, s_isSpeaking, command);
        else
            result = sendCommand(command);
        return isDone(result);
    }
    CSpeechRequest request;
    speechInit(&request);
    int id = speechBegin(&request);
    if (strcmp(text, s_calcRoute)) {
        navTrace(&mostWarning, s_unknownText, text);
        speechFinish(&request, id);
        return 0;
    }
    speechAddTopic(&request, id, TOPIC_CALC_ROUTE, 1);
    if (speechIsBusy(&request)) {
        navTrace(&mostWarning, s_isBusy, text);
        speechFinish(&request, id);
        return 0;
    }
    speechPlay(&request, id);
    return 1;
}

int mostTriggerVoice(SMostOwner *owner, void *event, void *data)
{
    char command[100];
    if (!owner || !event || !data) {
        navTrace(&mostError, s_file, 56, s_noArgument);
        return -4;
    }
    const SMostOrder *order = owner->m_context->m_order;
    const SMostVoice *voice = (const SMostVoice *)order->m_data;
    navTrace(&mostInfo, s_trigger, voice->m_command, voice->m_id, voice->m_text);
    int result = NOT_SUPPORTED;
    switch (voice->m_command) {
    case 0:
        result = NOT_IMPLEMENTED;
        break;
    case 1:
        result = NOT_IMPLEMENTED;
        break;
    case 2:
        result = NOT_IMPLEMENTED;
        break;
    case 3:
        result = NOT_IMPLEMENTED;
        break;
    case 4:
        result = NOT_IMPLEMENTED;
        break;
    case VOICE_GUIDANCE:
        result = isDone(runCommand(voice->m_text));
        break;
    case VOICE_SPECIAL:
        result = speakText(command, voice->m_text);
        break;
    case VOICE_COMMAND:
        if (voice->m_text[0] == ' ')
            formatText(command, sizeof(command), s_textFormat, &voice->m_text[1]);
        else
            formatText(command, sizeof(command), s_commandFormat, voice->m_text);
        result = isDone(sendCommand(command));
        break;
    case VOICE_GROUP:
    case VOICE_GROUP + 1:
    case VOICE_LAST_GROUP:
        formatText(command, sizeof(command), s_groupFormat, voice->m_command - VOICE_COMMAND, voice->m_text);
        result = isDone(sendCommand(command));
        break;
    }
    if (result < 0) {
        navTrace(&mostWarning, s_notHandled, voice->m_command, result == NOT_SUPPORTED ? s_supported : s_implemented);
        result = 0;
    }
    SMostOrder *answer = mostOpenResult(owner);
    if (!answer) {
        navTrace(&mostError, s_file, 106, s_noResult);
        return -4;
    }
    answer->m_id = owner->m_context->m_order->m_id;
    answer->m_type = VOICE_RESULT;
    answer->m_values[0] = result;
    mostSendResult(owner);
    return 0;
}
