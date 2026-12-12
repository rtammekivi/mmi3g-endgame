typedef struct CTokenizer {
    char *mBuf;
    int mF4;
    int mPos;
    const char *mDelims;
    int mLenient;
    int mValid;
    int mCount;
    int mCaseSensitive;
} CTokenizer;

void skipDelims(CTokenizer *t) __asm__("FUN_08080f8c");
void tokSkip(CTokenizer *t) __asm__("FUN_08081000");
