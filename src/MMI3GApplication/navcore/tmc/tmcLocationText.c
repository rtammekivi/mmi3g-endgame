/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin-strlen */
/* asmtree-syms: strlen=0x0804cc08 strncpy=0x0804b1ac strcat=0x0804a8ec */
#include "tmcLocations.h"

extern unsigned strlen(const char *text);
extern char *strncpy(char *text, const char *source, unsigned size);
extern char *strcat(char *text, const char *source);

unsigned tmcAppendText(char *text, unsigned size, unsigned *length, const char *source) __asm__("FUN_0824f158");
int tmcAppendName(char *text, unsigned size, unsigned *length, unsigned country, unsigned table, unsigned name,
                  const char *separator) __asm__("FUN_0824f1b8");
int tmcAppendRoadNumber(int number, char *text, int size, int *length, const char *separator) __asm__("FUN_0824f244");
int formatRoadNumber(int number, char *text, int size, int options) __asm__("FUN_082640e8");

unsigned tmcAppendText(char *text, unsigned size, unsigned *length, const char *source)
{
    unsigned count = strlen(source);
    size -= *length;
    if (count >= size)
        count = size - 1;
    strncpy(text + *length, source, count);
    *length += count;
    text[*length] = 0;
    return count;
}

int tmcAppendName(char *text, unsigned size, unsigned *length, unsigned country, unsigned table, unsigned name,
                  const char *separator)
{
    int count = 0;
    if (name) {
        if (separator && *separator && *length)
            count = tmcAppendText(text, size, length, separator);
        if (tmcReadText(country, table, name, text + *length, size - *length) == 0) {
            const unsigned added = strlen(text + *length);
            count += added;
            *length += added;
        }
    }
    return count;
}

int tmcAppendRoadNumber(int number, char *text, int size, int *length, const char *separator)
{
    int result = -1;
    char *end = text + *length;
    int left;
    if (separator) {
        strcat(end, separator);
        end += strlen(separator);
    }
    left = size - (end - text);
    if (left > 1) {
        const int added = formatRoadNumber(number, end, left, 0);
        if (added > 0) {
            end += added;
            *length = end - text;
            result = 0;
        } else if (added == 0) {
            result = 0;

        }
    }
    text[*length] = 0;
    return result;
}
