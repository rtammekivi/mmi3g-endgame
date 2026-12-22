/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
enum { CodeLength = 3 };

int isCountryCode(const char *text) __asm__("FUN_08e85974");
int matchesCountryCode(const char *pattern, const char *code) __asm__("FUN_08e859ca");

int isCountryCode(const char *text)
{
    int hasEnded;
    int i;
    if (!text)
        return 0;
    hasEnded = 0;
    for (i = 0; i < CodeLength; i++) {
        if (hasEnded || text[i] < 'A' || text[i] > 'Z') {
            if (i > 0 && text[i] == ' ') {
                hasEnded = 1;
                continue;
            }
            if (i > 0 && text[i] == 0)
                break;
            return 0;
        }
    }
    return 1;
}

int matchesCountryCode(const char *pattern, const char *code)
{
    int hasEnded = 0;
    int i;
    for (i = 0; i < CodeLength; i++) {
        char expected;
        char character = ' ';
        if (!hasEnded) {
            character = code[i];
            hasEnded = character == 0;
            if (hasEnded)
                character = ' ';
        }
        expected = *pattern;
        switch (expected) {
        case '*':
            continue;
        case '?':
            pattern++;
            continue;
        case 0:
            if (i > 0)
                expected = ' ';
            break;
        default:
            pattern++;
            break;
        }
        if (expected != character)
            return 0;
    }
    return 1;
}
