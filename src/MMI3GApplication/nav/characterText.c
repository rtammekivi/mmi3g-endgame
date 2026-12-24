/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: strncmp=0x0804b0cc */
typedef struct SDebprot SDebprot;

enum { MaximumBytes = 8, MaximumPrefix = 223 };

extern const SDebprot g_warning __asm__("d_09d2aa58");
extern const SDebprot g_error __asm__("d_09d2aa68");
extern const char g_file[] __asm__("s_09a1e5ec");

int strncmp(const char *first, const char *second, unsigned size);
int encodeCharacter(unsigned character, char *target) __asm__("FUN_08cd039e");
int readName(int name, char *target, int size) __asm__("FUN_08279acc");
void printDebprotLine(const SDebprot *config, const char *format, int line, ...) __asm__("FUN_08e832b0");

int copyCharacters(const unsigned short *source, int amount, char *target, int size) __asm__("FUN_0938c25c");
int copyLatinCharacters(const unsigned short *source, unsigned amount, char *target, unsigned size) __asm__("FUN_0938c2e4");
int isNamePrefix(int name, const char *text, int length) __asm__("FUN_0938c324");

int copyCharacters(const unsigned short *source, int amount, char *target, int size)
{
    int written = 0;
    if (size) {
        int left = size - 1;
        while (amount && left > 0) {
            char bytes[MaximumBytes];
            int count = encodeCharacter(*source, bytes);
            int i;
            if (count >= left)
                break;
            for (i = 0; i < count; i++) {
                *target++ = bytes[i];
                written++;
                left--;
            }
            amount--;
            source++;
        }
        *target = 0;
    }
    return written;
}

int copyLatinCharacters(const unsigned short *source, unsigned amount, char *target, unsigned size)
{
    unsigned i = 0;
    if (size) {
        size--;
        for (; i < amount && i < size; i++)
            *target++ = *source++;
        *target = 0;
    }
    return i;
}

int isNamePrefix(int name, const char *text, int length)
{
    char buffer[MaximumPrefix + 1];
    if (length >= MaximumPrefix) {
        printDebprotLine(&g_warning, g_file, 44, length);
        length = MaximumPrefix;
    }
    if (readName(name, buffer, length + 1)) {
        printDebprotLine(&g_error, g_file, 45, name);
        return 0;
    }
    return strncmp(text, buffer, length) == 0;
}
