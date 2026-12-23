/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
int getCharacterLength(const char *text) __asm__("FUN_08e7e2a4");

int checkText(const char *text, const char **position) __asm__("FUN_08e7e2c4");

int checkText(const char *text, const char **position)
{
    if (!text) {
        if (position)
            *position = text;
        return -3;
    }
    for (;;) {
        int length;
        if (position)
            *position = text;
        length = getCharacterLength(text);
        if (length <= 0)
            return length;
        if (!*text)
            return 0;
        switch (length) {
        case 2:
            if (!(*text & 0x1e))
                return -5;
            break;
        case 3:
            if (!(*text & 0x0f) && !(text[1] & 0x20))
                return -5;
            break;
        case 4:
            if (!(*text & 0x07) && !(text[1] & 0x30))
                return -5;
            break;
        case 5:
            if (!(*text & 0x03) && !(text[1] & 0x38))
                return -5;
            break;
        case 6:
            if (!(*text & 0x01) && !(text[1] & 0x3c))
                return -5;
            break;
        }
        for (text++; length > 1; text++) {
            if (getCharacterLength(text) != -1) {
                if (position)
                    *position = text;
                return -4;
            }
            length--;
        }
    }
}
