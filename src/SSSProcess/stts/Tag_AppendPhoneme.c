/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_0816536c[], s_08165398[];

int Tag_AppendPhoneme(struct DynString *s, const char *alphabet, const char *phonemes, const char *text)
{
    int ret = 0;
    int isDefault = 1;
    int err;

    if (s == 0 || phonemes == 0 || text == 0) {
        ret = 1;
    } else {
        if (alphabet != 0)
            isDefault = *alphabet == 0;
        if (isDefault)
            err = dynstring_append(s, s_0816536c, s_08165398, phonemes,
                text);
        else
            err = dynstring_append(s, s_0816536c, alphabet, phonemes,
                text);
        if (err != 0)
            ret = 1;
    }
    return ret;
}

