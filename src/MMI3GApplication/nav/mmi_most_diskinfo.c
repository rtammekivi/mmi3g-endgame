/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
#include "mmiMostOrder.h"

typedef struct SMostDatabaseInfo {
    char m_name[16];
    char m_date[16];
    char m_version[68];
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
} SMostDatabaseInfo;

typedef struct SMostInstallState {
    short m_0;
    short m_error;
    int m_4[8];
} SMostInstallState;

enum { TEXT_SIZE = 100, INFO_RESULT = 3026, INCOMPATIBLE = -10 };
enum { TEXT_SOFTWARE = 138, TEXT_DATABASE, TEXT_LABEL, TEXT_CORNERS };
enum { FLAG_ERROR = 1, FLAG_LOADING = 2, FLAG_NO_DISK = 128 };
enum { CD_ACCEPTED = 8, CD_CHANGED = 13 };

extern const char s_state[] __asm__("s_09a1fee0");
extern const char s_text[] __asm__("s_09a1ff0c");
extern const char s_full[] __asm__("s_09a1ff78");
extern const char s_versionFormat[] __asm__("s_09a1ff90");
extern const char s_cornerFormat[] __asm__("s_09a1ffa4");
extern const char s_incompatible[] __asm__("s_09a1ffb8");
extern const char s_line[] __asm__("s_09a1ffc8");
extern const char s_amount[] __asm__("s_09a20040");

void getTaskState(int *state, short *error, int *time) __asm__("FUN_08ea9c48");
void setDatabaseState(int state) __asm__("FUN_093985f8");
void mostSendDiskState(SMostOwner *owner, int disk, int value) __asm__("FUN_08ef61d8");
const char *getSoftwareLabel(void) __asm__("FUN_08e99ea8");
const char *getDiscLabel(void) __asm__("FUN_08e99e7c");
int getDatabaseInfo(SMostDatabaseInfo *info) __asm__("FUN_08ec0e5c");
int formatText(char *buffer, unsigned size, const char *format, ...) __asm__("FUN_08e85840");
void toScreen(const STmcPosition *position, int *x, int *y) __asm__("FUN_08ed8134");
int getCdState(void) __asm__("FUN_08e8be80");
int isDiscSet(void) __asm__("FUN_08eb3b9c");
int getInstallState(SMostInstallState *state) __asm__("FUN_08eb2664");

int mostSendDatabaseState(SMostOwner *owner) __asm__("FUN_09394a64");
int mostSendDiskInfo(SMostOwner *owner, SMostEvent *event, int isAnswer) __asm__("FUN_09394b08");

int mostSendDatabaseState(SMostOwner *owner)
{
    short error;
    int state;
    int disk;
    int flags = 0;
    getTaskState(&state, &error, &disk);
    setDatabaseState(disk);
    if (state == 3)
        flags = FLAG_NO_DISK;
    if (disk == 6)
        flags |= FLAG_LOADING;
    if (error)
        flags |= FLAG_ERROR;
    if (disk != owner->m_context->m_diskState || flags != owner->m_context->m_diskValue) {
        navTrace(&mostInfo, s_state, owner->m_context->m_diskState, owner->m_context->m_diskValue, disk, flags);
        mostSendDiskState(owner, disk, flags);
    }
    return 0;
}

int mostSendDiskInfo(SMostOwner *owner, SMostEvent *event, int isAnswer)
{
    SMostDatabaseInfo info;
    char text[TEXT_SIZE];
    STmcPosition first;
    STmcPosition second;
    SMostInstallState install;
    int left;
    int top;
    int right;
    int bottom;
    SMostContext *context = owner->m_context;
    SMostText *previous = 0;
    int isAccepted = 0;
    int error = -1;
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_text, 165, s_full);
        return -4;
    }
    result->m_type = INFO_RESULT;
    result->m_id = isAnswer ? context->m_order->m_id : 0;
    SMostTextList *texts = &result->m_texts;
    const char *label = getSoftwareLabel();
    mostClearTexts(texts);
    if (label && *label)
        previous = mostAddText(texts, label, 0, TEXT_SOFTWARE, previous);
    if (getDatabaseInfo(&info)) {
        formatText(text, sizeof(text), s_versionFormat, info.m_version, info.m_name, info.m_date);
        if (text[0])
            previous = mostAddText(texts, text, 0, TEXT_DATABASE, previous);
        first.m_x = info.m_left;
        first.m_y = info.m_top;
        second.m_x = info.m_right;
        second.m_y = info.m_bottom;
        toScreen(&first, &left, &top);
        toScreen(&second, &right, &bottom);
        formatText(text, sizeof(text), s_cornerFormat, left, top, right, bottom);
        if (text[0])
            previous = mostAddText(texts, text, 0, TEXT_CORNERS, previous);
        error = 0;
    }
    int state = getCdState();
    if (!isDiscSet() && state == CD_CHANGED)
        isAccepted = 1;
    if (isAccepted || state == CD_ACCEPTED) {
        const char *disc = getDiscLabel();
        if (disc && *disc)
            mostAddText(texts, disc, 0, TEXT_LABEL, previous);
    } else if (context->m_state == 3) {
        getInstallState(&install);
        if (install.m_error == INCOMPATIBLE)
            mostAddText(texts, s_incompatible, 0, TEXT_LABEL, previous);
    }
    if (texts->m_amount < 0)
        navTrace(&mostWarning, s_line, 232, texts->m_amount);
    else
        navTrace(&mostInfo, s_amount, texts->m_amount);
    mostSendResult(owner);
    return error;
}
