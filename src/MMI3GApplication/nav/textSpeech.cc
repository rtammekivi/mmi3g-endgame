/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
class CSpeechJob {
public:
    void clear() __asm__("FUN_082d2d9c");
    int addText(const char *text, int length) __asm__("FUN_082d2dd0");
    int hasFailed() __asm__("FUN_082d2fb8");

    int m_0[132];
};

struct SSpeechOptions {
    char m_0[300];
    unsigned int m_flags;
};

struct SPhoneticSigns {
    int covers(unsigned char sign) const { return sign >= m_first; }

    char m_0[4];
    unsigned char m_first;
};

extern const SPhoneticSigns *phoneticSigns __asm__("d_09a32e48");

int textLength(const char *text) __asm__("FUN_0804cc08");
int addSign(CSpeechJob *job, int sign, SSpeechOptions *options, int isLast) __asm__("FUN_082ac000");
int addSpeechText(CSpeechJob *job, const char *text, SSpeechOptions *options, int isSuffixChecked) __asm__("FUN_082ac078");

static inline int isEither(int first, int second)
{
    return first | second;
}

int addSpeechText(CSpeechJob *job, const char *text, SSpeechOptions *options, int isSuffixChecked)
{
    CSpeechJob trial;
    if (isEither(!job, !text))
        return 0;
    if (options)
        options->m_flags &= ~0xf7f80000;
    int length = textLength(text);
    if (!length)
        return 1;
    const char *last = 0;
    if (isSuffixChecked) {
        const char *sign = text + length - 1;
        while (phoneticSigns->covers(*sign)) {
            trial.clear();
            if (options)
                options->m_flags |= 0x80000000;
            if (!addSign(&trial, (unsigned char)*sign, options, 1))
                return 0;
            if (trial.hasFailed()) {
                last = sign;
                break;
            }
            if (sign == text)
                return 1;
            sign--;
        }
    }
    do {
        while (*text == ' ')
            text++;
        if (!*text)
            break;
        if (phoneticSigns->covers(*text)) {
            if (options)
                options->m_flags |= 0x80000000;
            if (!addSign(job, (unsigned char)*text, options, last == text))
                return 0;
            text++;
        } else {
            const char *start = text;
            do {
                text++;
            } while (*text && !phoneticSigns->covers(*text) && *text != ' ');
            if (job->addText(start, text - start) < 0)
                return 0;
        }
    } while (*text);
    return 1;
}
