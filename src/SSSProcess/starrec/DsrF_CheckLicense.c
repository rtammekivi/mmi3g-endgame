/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

extern char s_0815ea0c[], s_08161018[], s_08161028[], s_0816103c[], s_0816104c[];

int TtsUtil_Return04(void *data) __asm__("FUN_080cd38c");
int TtsUtil_Return02(void *data, void *info) __asm__("FUN_080cd358");
int TtsUtil_Return03(void *data, void *info) __asm__("FUN_080cd368");
void Text_Invert(char *text, int size, const char *source) __asm__("FUN_080a8d7c");
void Text_JoinInverted(char *text, int size, ...) __asm__("FUN_080a8da0");
int DsrF_CheckLicense(void *data, char *text, int size, unsigned int kind, void *speaker, void *model)
    __asm__("FUN_080aae50");

int DsrF_CheckLicense(void *data, char *text, int size, unsigned int kind, void *speaker, void *model)
{
    int ret = 4;
    const char *name = 0;

    switch (kind) {
    case 1:
        name = s_08161018;
        ret = TtsUtil_Return04(data);
        break;
    case 2:
        name = s_08161028;
        ret = TtsUtil_Return02(data, model);
        break;
    case 3:
        name = s_0816103c;
        ret = TtsUtil_Return03(data, speaker);
        break;
    }
    if (ret != 0) {
        Text_Invert(text, size, s_0815ea0c);
        if (ret == 1)
            Text_JoinInverted(text, size, s_0816104c, name, 0);
    }
    return ret;
}
