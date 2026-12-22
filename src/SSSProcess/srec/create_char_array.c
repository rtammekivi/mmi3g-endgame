/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void *internStarRec_PAL_realloc(void *data, unsigned int size);
int StarRec_PAL_strlen(const char *text);
int create_char_array(char *text, int count, char ***array) __asm__("FUN_080bf600");

int create_char_array(char *text, int count, char ***array)
{
    char name[] = "create_char_array";
    int error = count < 0;
    char **list;
    int i;

    if (!text)
        error = 1;
    if (!error) {
        list = internStarRec_PAL_realloc(*array, (count + 1) * sizeof(char *));
        error = list == 0;
        if (!error) {
            for (i = 0; i < count; i++) {
                list[i] = text;
                text += StarRec_PAL_strlen(text) + 1;
            }
            list[count] = 0;
            *array = list;
        } else {
            error = 1;
        }
    }
    return error;
}
