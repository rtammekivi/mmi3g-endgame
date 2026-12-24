/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
class CTaggedText {
public:
    void getLine(const char *text, int tag, char *line) __asm__("FUN_0938a3f4");
};

static inline int isInLine(int character)
{
    return character != 0 && character != '\n';
}

void CTaggedText::getLine(const char *text, int tag, char *line)
{
    while (*text) {
        if (*text == tag) {
            text++;
            while (isInLine(*text)) {
                *line++ = *text++;
                if (!isInLine(*text))
                    break;
            }
            break;
        }
        while (isInLine(*text))
            text++;
        if (*text)
            text++;
    }
    *line = 0;
}
