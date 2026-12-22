/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: strlen=0x0804cc08 */

extern "C" unsigned strlen(const char *text);

int countWords(const char *text) __asm__("FUN_082f1d64");
int checkBuffer(const void *buffer, int size) __asm__("FUN_082f1dd4");

int countWords(const char *text)
{
    int index = 0;
    int count = 0;
    if (!text)
        return -1;
    int length = strlen(text);
    if (length) {
        count = 1;
        while (index < length && text[index] != ' ')
            index++;
        while (index < length) {
            if (text[index] == ' ')
                count++;
            index++;
        }
    }
    return count;
}

int checkBuffer(const void *buffer, int size)
{
    int isInvalid = !buffer | (0 >= size);
    return isInvalid ? -1 : 0;
}
