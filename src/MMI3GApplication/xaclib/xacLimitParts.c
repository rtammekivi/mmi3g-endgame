/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -fno-builtin */
/* asmtree-syms: strlen=0x0804cc08 memmove=0x0804929c */

typedef unsigned size_t;
size_t strlen(const char *string);
void *memmove(void *destination, const void *source, size_t length);

enum { CHARACTER_LETTER = 3, CHARACTER_DIGIT_SHIFT = 2 };

extern const unsigned char g_characterTypes[] __asm__("d_098758f5");

int xacLimitParts(char *name, int separator) __asm__("FUN_0828837c");

#define IS_DIGIT(character) (g_characterTypes[(unsigned char)(character)] >> CHARACTER_DIGIT_SHIFT & 1)

int xacLimitParts(char *name, int separator)
{
    int hasLetter = 0;
    int hasDigit = 0;
    int i;
    int length = strlen(name);

    for (i = 0; i < length; i++) {
        unsigned char type = g_characterTypes[(unsigned char)name[i]];

        if (type & CHARACTER_LETTER)
            hasLetter = 1;
        if (type >> CHARACTER_DIGIT_SHIFT & 1)
            hasDigit = 1;
        if (name[i] == separator)
            if (hasLetter)
                if (hasDigit) {
                    if (i < length - 1 && i > 0) {
                        if (name[i - 1] == ' ' || name[i + 1] == ' ')
                            return 0;
                        if (IS_DIGIT(name[i - 1]) && IS_DIGIT(name[i + 1]))
                            return 0;
                    }
                    i++;
                    memmove(name, name + i, strlen(name));
                    return i;
                }
    }
    return 0;
}
