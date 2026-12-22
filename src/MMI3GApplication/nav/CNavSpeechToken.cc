/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -fno-optimize-sibling-calls */
/* asmtree-syms: strcmp=0x0804bcd4 */
extern "C" int strcmp(const char *left, const char *right);

struct SSpeechRequest {
    int m_0;
    short m_kind;
};


extern const char emptyText[] __asm__("s_0946c274");
extern const char argumentText[] __asm__("s_0946c2d0");
extern const char rusGetTokenText[] __asm__("s_0946c300");

int currentToken() __asm__("FUN_082cc91c");
void *findToken(int token) __asm__("FUN_082d5008");
const char *tokenText(void *token, int isShort, int gender, int number) __asm__("FUN_082ee8e4");
int setSpeech(SSpeechRequest *request, const char *text) __asm__("FUN_082ac340");
void logMissing(int level, const char *name) __asm__("FUN_082aba08");

void speakToken(SSpeechRequest *request, int gender, int number) __asm__("FUN_082d5170");

void speakToken(SSpeechRequest *request, int gender, int number)
{
    void *token = findToken(currentToken());
    if (token) {
        const char *text = tokenText(token, request->m_kind == 1, gender, number);
        if (strcmp(text, argumentText)) {
            setSpeech(request, text);
            return;
        }
    }
    logMissing(2, rusGetTokenText);
    setSpeech(request, emptyText);
}
