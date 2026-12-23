/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: memset=0x0804b7cc __movstrSI12_i4=0x0804d180 strtol=0x0804a400 strncmp=0x0804b0cc */
#include "mmiMostOrder.h"

void *memset(void *target, int value, unsigned size);
long strtol(const char *text, char **end, int base);
int strncmp(const char *first, const char *second, unsigned size);

typedef struct SMostLocationCode {
    short m_type;
    unsigned short m_kind;
    int m_4[2];
    char m_name[32];
    int m_number;
    int m_48[4];
} SMostLocationCode;

extern const char s_file[] __asm__("s_09918bbc");
extern const char s_swupPage[] __asm__("s_09918c40");
extern const char s_canceled[] __asm__("s_09918c4c");
extern const char s_jobError[] __asm__("s_09918c6c");
extern const char s_mainPage[] __asm__("s_09918c7c");
extern const char s_shutdown[] __asm__("s_09918c88");
extern const char s_notDown[] __asm__("s_09918ca8");
extern const char s_noChange[] __asm__("s_09918cbc");
extern const char s_line[] __asm__("s_09918cdc");
extern const char s_full[] __asm__("s_09918d44");
extern const char s_two[] __asm__("s_09918d5c");
extern const char s_number[] __asm__("s_09918d64");
extern const char s_empty[] __asm__("s_09918d68");
extern const char s_charSet[] __asm__("s_09918d74");
extern const char s_dtiFailed[] __asm__("s_09918d84");
extern int nameCache[] __asm__("d_09d2e608");
extern int nameData[] __asm__("d_09d2ea0c");

void initNameCache(int *cache, int *data, int size) __asm__("FUN_0938ffa8");
int setUserState(int state) __asm__("FUN_08ef9fa0");
void showPage(SMostOwner *owner, short page, const char *name, int kind) __asm__("FUN_0938d5b8");
void logEvent(const char *text) __asm__("FUN_08ec9310");
int navSleep(int milliseconds) __asm__("FUN_08e880d8");
int clearTexts(SMostTextList *list) __asm__("FUN_08ef59a0");
void initCode(SMostLocationCode *code) __asm__("FUN_08edda90");
int parseCode(SMostLocationCode *code, const char *text) __asm__("FUN_08ede024");
int readCodePosition(const SMostLocationCode *code, STmcPosition *position) __asm__("FUN_08eddb94");
SMostLocationCode *buildCode(SMostLocationCode *code, unsigned short kind, const STmcPosition *position, const char *name, int number,
    int firstX, int firstY, int secondX, int secondY) __asm__("FUN_08eddabc");
int writeCode(const SMostLocationCode *code, char *buffer, int size) __asm__("FUN_08eddc3c");
int convertCoordinates(int format, int longitude, int latitude, int targetFormat, int *x, int *y) __asm__("FUN_08e81000");
int formatText(char *buffer, unsigned size, const char *format, ...) __asm__("FUN_08e85840");
void toScreen(const STmcPosition *position, int *x, int *y) __asm__("FUN_08ed8134");
int readTarget(int first, STmcPosition *position, int second, int count) __asm__("FUN_08eabf00");
int xacTextEncoding(void) __asm__("FUN_08277b88");

int mostInit(void *owner) __asm__("FUN_08ef1dbc");
int mostChangeState(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_08ef1f9c");
int mostSendDecodedLocation(SMostOwner *owner) __asm__("FUN_08ef2134");
int mostSendEncodedLocation(SMostOwner *owner) __asm__("FUN_08ef2334");
void mostSendCharSet(SMostOwner *owner) __asm__("FUN_08ef26e4");
void mostSendDestinationRequest(SMostOwner *owner, int type) __asm__("FUN_08ef27b0");

static inline int getKind(const SMostLocationCode *code) { return code->m_kind; }
static inline int getNumber(const SMostLocationCode *code)
{
    return code->m_type == 2 ? code->m_number : -1;
}

static inline const char *getName(const SMostLocationCode *code)
{
    return code->m_type == 2 ? code->m_name : 0;
}

int mostInit(void *owner)
{
    initNameCache(nameCache, nameData, 15340);
    mostGlobals.m_owner = owner;
    mostGlobals.m_memory = mostGetMemory(&mostGlobals.m_size);
    if (!mostGlobals.m_memory) {
        navTrace(&mostError, s_file, 164, 0);
        return -1;
    }
    mostGlobals.m_36 = 0;
    mostGlobals.m_40 = -1;
    return 0;
}

int mostCheckAnswer(SMostOwner *owner, SMostEvent *event)
{
    if (event->m_kind != 15) {
        navTrace(&mostError, s_file, 278, event->m_kind);
        return 0;
    }
    switch (event->m_state) {
    case 0:
        if (!strncmp(owner->m_pages[owner->m_page - 1].m_name, s_swupPage, 16))
            mostSetState(owner, 0, 4, 100);
        mostSetState(owner, 0, 2, 0);
        return 0;
    case 1:
        if (!strncmp(owner->m_pages[owner->m_page - 1].m_name, s_swupPage, 16))
            mostSetState(owner, 0, 4, 0);
        else
            mostSetState(owner, 0, 131, 0);
        return 1;
    case 2:
        mostSetState(owner, 0, 130, event->m_value);
        return 2;
    case 3:
        navTrace(&mostInfo, s_canceled);
        mostSetState(owner, 0, 2, 0);
        return 3;
    case -1:
        navTrace(&mostWarning, s_jobError);
        mostSetState(owner, 0, 2, 0);
        return -1;
    default:
        navTrace(&mostError, s_file, 310, event->m_state);
        mostSetState(owner, 0, 2, 0);
        return -1;
    }
}

int mostChangeState(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
    SMostOrder *order = owner->m_context->m_order;
    int id = order->m_id;
    SMostState *state = &order->m_state;
    int previous = owner->m_context->m_state;
    if (answer->m_state != 1) {
        switch (state->m_state) {
        case 2:
            setUserState(2);
            openPage(owner, 1, s_mainPage);
            break;
        case 1:
            mostSetState(owner, id, 1, 0);
            logEvent(s_shutdown);
            navSleep(500);
            navTrace(&mostError, s_notDown);
            return 0;
        case 4:
            openPage(owner, 0, s_mainPage);
            showPage(owner, owner->m_page, s_swupPage, 0);
            return 0;
        case 130:
            mostSetState(owner, id, 130, state->m_value);
            return 0;
        default:
            mostSetState(owner, id, state->m_state, 0);
            id = 0;
            if ((short)state->m_value > 0)
                navSleep((unsigned short)state->m_value);
            else
                navSleep(300);
            break;
        }
    } else {
        switch (state->m_state) {
        case 1:
            mostSetState(owner, id, 1, 0);
            logEvent(s_shutdown);
            navSleep(500);
            navTrace(&mostError, s_notDown);
            return 0;
        case 4:
            openPage(owner, 0, s_mainPage);
            showPage(owner, owner->m_page, s_swupPage, 0);
            return 0;
        default:
            navTrace(&mostError, s_noChange, state->m_state, owner->m_context->m_state);
            break;
        }
    }
    mostSetState(owner, id, previous, 0);
    return 0;
}

int mostSendDecodedLocation(SMostOwner *owner)
{
    SMostLocationCode code;
    char buffer[100];
    STmcPosition position;
    int x;
    int y;
    SMostText *previous = 0;
    SMostContext *context = owner->m_context;
    SMostOrder *result = mostOpenResult(owner);
    const char *text = mostFindEntry(&owner->m_context->m_order->m_location, 121, 0, 0);
    SMostTextList *texts = &result->m_texts;
    initCode(&code);
    clearTexts(texts);
    if (!result) {
        navTrace(&mostError, s_line, 416, s_full);
        return -4;
    }
    result->m_type = 47;
    result->m_id = context->m_order->m_id;
    if (parseCode(&code, text) > 0 && code.m_type == 2) {
        readCodePosition(&code, &position);
        convertCoordinates(3, position.m_x, position.m_y, 5, &x, &y);
        formatText(buffer, 100, s_two, x, y);
        previous = mostAddText(texts, buffer, 124, 0, previous);
        switch (code.m_kind) {
        case 5:
            if (getNumber(&code) > 0)
                formatText(buffer, 100, s_number, getNumber(&code));
            else
                buffer[0] = 0;
            previous = mostAddText(texts, getName(&code), 3, 0, previous);
            mostAddText(texts, buffer, getKind(&code), 0, previous);
            break;
        case 4:
            previous = mostAddText(texts, getName(&code), 3, 0, previous);
            mostAddText(texts, s_empty, getKind(&code), 0, previous);
            break;
        case 124:
            break;
        default:
            mostAddText(texts, getName(&code), getKind(&code), 0, previous);
            break;
        }
    }
    mostSendResult(owner);
    return 0;
}

int mostSendEncodedLocation(SMostOwner *owner)
{
    STmcPosition target;
    STmcPosition position;
    STmcPosition first;
    STmcPosition second;
    char buffer[100];
    char text[100];
    SMostLocationCode code;
    int kind;
    int cornerKind;
    char *end;
    int x;
    int y;
    SMostTextList *texts;
    SMostContext *context = owner->m_context;
    const SMostLocation *location = &context->m_order->m_location;
    SMostText *previous = 0;
    int number = 0;
    position = tmcNoPosition;
    first = tmcNoPosition;
    second = tmcNoPosition;
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_line, 486, s_full);
        return -4;
    }
    texts = &result->m_texts;
    clearTexts(texts);
    result->m_type = 47;
    result->m_id = context->m_order->m_id;
    initCode(&code);
    if (!mostReadGeoPosition(&position, location) && (position.m_x || position.m_y)) {
        const char *name = (const char *)mostLastEntry(location, &kind, 0, 0);
        previous = mostAddText(texts, mostFindEntry(location, 124, 0, 0), 124, 0, previous);
        if (kind == 124) {
            name = 0;
        } else if (kind == 4 || kind == 5) {
            name = mostFindEntry(location, 3, 0, 0);
        } else if (kind == 385) {
            if (mostReadCorners(location, &cornerKind, &first, &second) == 2 && (first.m_x || first.m_y)
                && (second.m_x || second.m_y)) {
                name = mostFindEntry(location, 3, 0, 0);
                if (name) {
                    kind = 3;
                    const char *entry = mostFindEntry(location, 5, 0, 0);
                    if (entry) {
                        kind = 3;
                        number = strtol(entry, &end, 10);
                        if (end <= entry) {
                            navTrace(&mostWarning, s_file, 528, number);
                            number = 0;
                        }
                    }
                    if (!number) {
                        entry = mostFindEntry(location, 4, 0, 0);
                        if (entry) {
                            kind = 4;
                            number = (unsigned char)entry[0] | (unsigned char)entry[1] << 8 | (unsigned char)entry[2] << 16;
                        }
                    }
                }
            }
        }
        if (writeCode(buildCode(&code, kind, &position, name, number, first.m_x, first.m_y, second.m_x, second.m_y), buffer, 100) > 0)
            previous = mostAddText(texts, buffer, 121, 0, previous);
    }
    if (!position.m_x && !position.m_y && readTarget(0, &target, 0, 50)) {
        toScreen(&target, &x, &y);
        formatText(text, 100, s_two, x, y);
        previous = mostAddText(texts, text, 124, 0, previous);
        kind = 124;
        position = target;
        if (writeCode(buildCode(&code, kind, &position, s_empty, 0, 0, 0, 0, 0), buffer, 100) > 0)
            mostAddText(texts, buffer, 121, 0, previous);
    }
    mostSendResult(owner);
    return 0;
}

void mostSendCharSet(SMostOwner *owner)
{
    int value;
    int encoding = xacTextEncoding();
    navTrace(&mostDebug, s_charSet, encoding);
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_file, 620, 0);
        return;
    }
    result->m_id = 0;
    result->m_type = 10;
    value = 1;
    switch (encoding) {
    case -1:
        value = 1;
        break;
    case 0:
        value = 1;
        break;
    case 1:
        value = 1;
        break;
    case 2:
        value = 1;
        break;
    case 3:
        value = 1;
        break;
    case 4:
        value = 2;
        break;
    case 5:
        value = 0;
        break;
    case 6:
        value = 0;
        break;
    case 7:
        value = 0;
        break;
    case 8:
        value = 0;
        break;
    case 9:
        value = 1;
        break;
    }
    result->m_values[0] = value;
    mostSendResult(owner);
}

void mostSendDestinationRequest(SMostOwner *owner, int type)
{
    SMostOrder *request = mostOpenRequest(owner);
    if (request) {
        memset(request, 255, 40);
        request->m_id = 0;
        request->m_type = type;
        request->m_values[0] = 0;
        mostSendRequest(owner, request);
    } else {
        navTrace(&mostWarning, s_dtiFailed, type);
    }
}
