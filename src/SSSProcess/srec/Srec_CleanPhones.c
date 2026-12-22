/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

unsigned int StarRec_PAL_strlen(const char *text);
char *StarRec_PAL_strcpy(char *to, const char *from);
void *internStarRec_PAL_realloc(void *data, unsigned int size);
int Srec_CleanPhones(struct Srec *srec, const char *text) __asm__("FUN_080bc83c");

int Srec_CleanPhones(struct Srec *srec, const char *text)
{
    char **buffer = &srec->text;
    int *size = &srec->textSize;
    int length = StarRec_PAL_strlen(text);
    unsigned int pos = 0;
    int max = 1023;
    char *to = 0;
    int hyphens = 0;
    char c;

    if (!length)
        return -14;
    if (*size < length) {
        int grown = length * 5 / 4 + 20;
        char *data = internStarRec_PAL_realloc(*buffer, grown);

        if (!data)
            return -3;
        *buffer = data;
        *size = grown;
    }
    StarRec_PAL_strcpy(*buffer, text);
    to = *buffer;
    do {
        c = (*buffer)[pos];
        pos++;
        if (c == '-' && hyphens % 2 == 1) {
            hyphens++;
            *to++ = '-';
        } else if (c == '-' && hyphens % 2 == 0) {
            hyphens++;
        } else if (c == '|' && hyphens == 0) {
            if (pos > 1 || (*buffer)[pos] != '-')
                *to++ = c;
        } else if (c == '|' && hyphens > 0) {
            if ((*buffer)[pos] != '-' && (*buffer)[pos] != '|') {
                *to++ = c;
                hyphens = 0;
            }
        } else {
            *to++ = c;
            hyphens = 0;
        }
    } while (c);
    if (StarRec_PAL_strlen(*buffer) > max)
        (*buffer)[max] = 0;
    return 0;
}
