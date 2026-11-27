/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

int MPlayer_enumFromStr(const char *s, int *out, const struct enumtab *t) __asm__("FUN_081fd0f8");
int MPlayer_enumToStr(int v, const char **out, const struct enumtab *t) __asm__("FUN_081fd158");

extern const struct enumtab mediaResultTab[] __asm__("d_0838b730");
extern const struct enumtab mediaStateTab[] __asm__("d_0838b6f8");
extern const struct enumtab mediaCommandTab[] __asm__("d_0838b690");
extern const struct enumtab connStateTab[] __asm__("d_0838b678");
extern const struct enumtab bssAvrcpResultTab[] __asm__("d_0838b660");
extern const struct enumtab bssAvrcpReasonTab[] __asm__("d_0838b618");
extern const struct enumtab bssAvrcpKeyTab[] __asm__("d_0838b5b8");
extern const struct enumtab keyActionTab[] __asm__("d_0838b590");
extern const struct enumtab mediaCodingTab[] __asm__("d_0838b578");
extern const struct enumtab mediaTypeTab[] __asm__("d_0838b560");
extern const struct enumtab bssAvrcpMediaStateTab[] __asm__("d_0838b530");

int MPlayer_MediaResult_toStr(int v, const char **out) __asm__("FUN_081fd190");
int MPlayer_MediaState_toStr(int v, const char **out) __asm__("FUN_081fd1ac");
int MediaPlayer_MediaPlayerCommandID(const char *s, int *out) __asm__("FUN_081fd1c8");
int MPlayer_MediaCommand_toStr(int v, const char **out) __asm__("FUN_081fd1e4");
int MPlayer_ConnState_toStr(int v, const char **out) __asm__("FUN_081fd200");
int MPlayer_BssAvrcpResult_fromStr(const char *s, int *out) __asm__("FUN_081fd21c");
int MPlayer_BssAvrcpReason_fromStr(const char *s, int *out) __asm__("FUN_081fd238");
int MPlayer_BssAvrcpKey_fromStr(const char *s, int *out) __asm__("FUN_081fd278");
int MPlayer_BssAvrcpKey_toStr(int v, const char **out) __asm__("FUN_081fd294");
int MPlayer_KeyAction_fromStr(const char *s, int *out) __asm__("FUN_081fd2b0");
int MPlayer_KeyAction_toStr(int v, const char **out) __asm__("FUN_081fd2cc");
int MPlayer_MediaCoding_fromStr(const char *s, int *out) __asm__("FUN_081fd2e8");
int MPlayer_MediaCoding_toStr(int v, const char **out) __asm__("FUN_081fd304");
int MPlayer_MediaType_fromStr(const char *s, int *out) __asm__("FUN_081fd320");
int MPlayer_BssAvrcpMediaState_fromStr(const char *s, int *out) __asm__("FUN_081fd33c");

int MPlayer_MediaResult_toStr(int v, const char **out)
{
    return MPlayer_enumToStr(v, out, mediaResultTab);
}

int MPlayer_MediaState_toStr(int v, const char **out)
{
    return MPlayer_enumToStr(v, out, mediaStateTab);
}

int MediaPlayer_MediaPlayerCommandID(const char *s, int *out)
{
    return MPlayer_enumFromStr(s, out, mediaCommandTab);
}

int MPlayer_MediaCommand_toStr(int v, const char **out)
{
    return MPlayer_enumToStr(v, out, mediaCommandTab);
}

int MPlayer_ConnState_toStr(int v, const char **out)
{
    return MPlayer_enumToStr(v, out, connStateTab);
}

int MPlayer_BssAvrcpResult_fromStr(const char *s, int *out)
{
    return MPlayer_enumFromStr(s, out, bssAvrcpResultTab);
}

int MPlayer_BssAvrcpReason_fromStr(const char *s, int *out)
{
    int ret = 0;

    if (s == 0)
        ret = 1;
    else if (out == 0)
        ret = 1;
    else if (MPlayer_enumFromStr(s, out, bssAvrcpReasonTab) != 0)
        *out = 0;
    return ret;
}

int MPlayer_BssAvrcpKey_fromStr(const char *s, int *out)
{
    return MPlayer_enumFromStr(s, out, bssAvrcpKeyTab);
}

int MPlayer_BssAvrcpKey_toStr(int v, const char **out)
{
    return MPlayer_enumToStr(v, out, bssAvrcpKeyTab);
}

int MPlayer_KeyAction_fromStr(const char *s, int *out)
{
    return MPlayer_enumFromStr(s, out, keyActionTab);
}

int MPlayer_KeyAction_toStr(int v, const char **out)
{
    return MPlayer_enumToStr(v, out, keyActionTab);
}

int MPlayer_MediaCoding_fromStr(const char *s, int *out)
{
    return MPlayer_enumFromStr(s, out, mediaCodingTab);
}

int MPlayer_MediaCoding_toStr(int v, const char **out)
{
    return MPlayer_enumToStr(v, out, mediaCodingTab);
}

int MPlayer_MediaType_fromStr(const char *s, int *out)
{
    return MPlayer_enumFromStr(s, out, mediaTypeTab);
}

int MPlayer_BssAvrcpMediaState_fromStr(const char *s, int *out)
{
    return MPlayer_enumFromStr(s, out, bssAvrcpMediaStateTab);
}
