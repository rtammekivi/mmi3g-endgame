/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int WideText_Length(const int *text) __asm__("FUN_080d2cdc");
int Spellm_UnpackLanguage(unsigned int id, int *text, int *version, int *variant) __asm__("FUN_080d2aa8");

int Spellm_CheckLanguage(struct Spellm *spellm, int lang, int id, int *found)
{
    int text[7];
    int name[7];
    int version, variant;
    int ret, n, i;

    ret = Spellm_UnpackLanguage(lang, text, &version, &variant);
    if (ret != 0)
        return ret;
    ret = Text_ToWide((void *)id, (unsigned int *)name, spellm->charset, 6);
    if (ret != 0)
        return ret;
    n = WideText_Length(name);
    if (n != 2 && n != 3) {
        if (name[2] == '_') {
            if (n != 5)
                return 13;
        } else if (name[3] == '_') {
            if (n != 6)
                return 13;
        } else {
            if (n != 4 && n != 5)
                return 13;
            name[n + 1] = 0;
            name[n] = name[n - 1];
            name[n - 1] = name[n - 2];
            name[n - 2] = '_';
        }
    }
    for (i = 0; i < 7; i++) {
        if (name[i] >= 'A' && name[i] <= 'Z')
            name[i] += 'a' - 'A';
    }
    for (i = 0; i < 7; i++) {
        if (text[i] >= 'A' && text[i] <= 'Z')
            text[i] += 'a' - 'A';
    }
    for (i = 0;; i++) {
        if (name[i] == 0 && (text[i] == 0 || text[i] == '_')) {
            *found = 1;
            return 0;
        }
        if (name[i] != text[i]) {
            *found = 0;
            return 0;
        }
    }
}
