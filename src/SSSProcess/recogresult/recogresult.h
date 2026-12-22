typedef unsigned short u16;

struct DynString {
    const char *text;
};

struct Recog {
    void *router;
    int f4;
    int f8;
    int handle;
    int snr;
    int energy;
    int hasResult;
    int f28;
    int wordCount;
    int f36[45];
    int active;
};

struct TimeSpan {
    int start;
    int end;
};

int dynstring_init(struct DynString **s);
int dynstring_deInit(struct DynString **s);
int dynstring_append(struct DynString *s, const char *fmt, ...);
int CDispatcher_SendInfo2Router(void *router, const char *text);
int SSDsr_SetErrorMsg(struct Recog *recog, const char *prefix, const char *text) __asm__("FUN_080e6480");
int DsrResult_Get(int handle, int index, int param, void *value) __asm__("FUN_080ae600");
const char *DsrResult_GetWordText(int handle, int word) __asm__("FUN_080aed48");
const char *Dsr_GetErrorText(int handle) __asm__("FUN_080aee48");
int RecogResult_SendSnr(struct Recog *recog, int count) __asm__("FUN_080efbf4");
int RecogResult_SendEnergy(struct Recog *recog, int count) __asm__("FUN_080efc84");
int RecogResult_SendSignalInfo(struct Recog *recog, int count) __asm__("FUN_080efd14");
int RecogResult_SendUtteranceScore(struct Recog *recog, int count) __asm__("FUN_080eeec8");
int RecogResult_SendWordCount(struct Recog *recog, int count) __asm__("FUN_080ef09c");
int RecogResult_SendOrtho(struct Recog *recog, int count) __asm__("FUN_080ef32c");
int RecogResult_SendTimes(struct Recog *recog, int count) __asm__("FUN_080ef5c8");
int RecogResult_SendWordScores(struct Recog *recog, int count) __asm__("FUN_080ef84c");
int RecogResult_SendWordConfs(struct Recog *recog, int count) __asm__("FUN_080efad0");
int RecogResult_AddUtteranceScore(struct Recog *recog, int index, struct DynString *text, int brackets)
    __asm__("FUN_080eee18");
int RecogResult_AddWordCount(struct Recog *recog, int index, struct DynString *text, int brackets)
    __asm__("FUN_080eefec");
int RecogResult_AddOrtho(struct Recog *recog, int index, struct DynString *text, int brackets)
    __asm__("FUN_080ef1c0");
int RecogResult_AddWordScores(struct Recog *recog, int index, struct DynString *text, int brackets)
    __asm__("FUN_080ef6ec");
int RecogResult_AddWordConfs(struct Recog *recog, int index, struct DynString *text, int brackets)
    __asm__("FUN_080ef970");
int RecogResult_AddTimes(struct Recog *recog, int index, struct DynString *text, int brackets)
    __asm__("FUN_080ef450");

#define RECOG_ERROR 3
