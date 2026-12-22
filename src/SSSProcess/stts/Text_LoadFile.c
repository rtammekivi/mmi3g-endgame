/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08164b5c[];

char *Text_LoadFile(const char *path)
{
    void *file;
    int size;
    char *text;

    file = StarRec_PAL_fopen(path, s_08164b5c);
    if (file == 0)
        return 0;
    StarRec_PAL_fseek(file, 0, 2);
    size = StarRec_PAL_ftell(file);
    StarRec_PAL_fseek(file, 0, 0);
    if (size == -1)
        return 0;
    text = internStarRec_PAL_malloc(size + 10);
    if (text != 0) {
        StarRec_PAL_fread(text, 1, size, file);
        text[size] = 0;
        if (size > 1 && text[0] == (char)0xef && text[1] == (char)0xbb && text[2] == (char)0xbf) {
            text[2] = ' ';
            text[1] = ' ';
            text[0] = ' ';
        }
    }
    StarRec_PAL_fclose(file);
    return text;
}
