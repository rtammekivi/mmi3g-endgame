/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_0816522c[], s_08165244[], s_0816524c[], s_08165254[], s_08165260[], s_081652a0[], s_081652a8[];
extern char s_081652b0[], s_081652b8[], s_081652c0[];

enum TagKind { TAG_NONE, TAG_STARREC_PHO, TAG_PHONEME, TAG_BREAK };

int dynstring_append(struct DynString *s, const char *fmt, ...);
int Tag_SkipSpace(const char **pos) __asm__("FUN_080e06a0");
int Tag_Match(const char *tag, const char **pos) __asm__("FUN_080e06d8");
int Tag_ReadPhoneme(char *alphabet, char *ph, char *body, const char **pos) __asm__("FUN_080e0cfc");
int Tag_ReadBreak(char *strength, char *time, const char **pos) __asm__("FUN_080e0efc");

static inline int Tag_GetKind(const char *text, int size, enum TagKind *kind)
{
    int ret = 0;

    if (text == 0)
        ret = 1;
    else if (size == 0)
        ret = 1;
    else if (StarRec_PAL_strncmp(text, s_08165260, size) == 0)
        *kind = TAG_STARREC_PHO;
    else if (StarRec_PAL_strncmp(text, s_0816524c, size) == 0)
        *kind = TAG_PHONEME;
    else if (StarRec_PAL_strncmp(text, s_08165254, size) == 0)
        *kind = TAG_BREAK;
    else
        *kind = TAG_NONE;
    return ret;
}

static inline void Text_HideTags(const char *text, char *out)
{
    const char *pos;
    char c;

    if (text != 0 && out != 0) {
        while (*text != 0) {
            c = *text++;
            if (c == '<') {
                pos = text;
                Tag_SkipSpace(&pos);
                if (Tag_Match(s_081652a0, &pos) == 0 || Tag_Match(s_081652a8, &pos) == 0
                    || Tag_Match(s_081652b0, &pos) == 0 || Tag_Match(s_081652b8, &pos) == 0)
                    c = '(';
            }
            *out++ = c;
        }
        *out = 0;
    }
}

int STTS_ConvertText(struct Stts *stts, const char *text, struct DynString *out)
{
    const char *found = text;
    int ret = 0;
    char *alphabet = 0;
    char *value = 0;
    char *escaped = 0;
    int size = 0;
    const char *pos = found;
    int len;
    char *copy = 0;
    enum TagKind kind = TAG_NONE;
    char *body;
    char *phonemes;

    if (found == 0 || out == 0 || stts == 0 || dynstring_reset(out) != 0) {
        ret = 1;
    } else {
        len = StarRec_PAL_strlen(found);
        if (len != 0) {
            copy = internStarRec_PAL_malloc(len + 1);
            if (copy != 0) {
                Text_HideTags(pos, copy);
                pos = copy;
            }
            value = internStarRec_PAL_malloc(len);
            alphabet = internStarRec_PAL_malloc(len);
            while (*pos != 0 && ret == 0) {
                found = StarRec_PAL_strstr(pos, s_08165244);
                if (found != 0) {
                    if (pos != found && dynstring_nappend(out, pos, found - pos) != 0)
                        ret = 1;
                    pos = found;
                    if (*found == '<') {
                        pos = ++found;
                        if (Tag_SkipSpace(&pos) == 0 && Tag_FindSpace(pos, &size) == 0
                            && (ret = Tag_GetKind(pos, size, &kind)) == 0) {
                            switch (kind) {
                            case TAG_STARREC_PHO:
                                body = internStarRec_PAL_calloc(1, len);
                                if (body == 0) {
                                    ret = 1;
                                } else if (Tag_ReadElement(s_08165260, s_0816522c, value, body, &pos) == 0) {
                                    if (stts->f556[0] > 0 && *value != 0) {
                                        escaped = internStarRec_PAL_malloc(len);
                                        Text_Escape(value, escaped, (struct EscapeMap *)stts->f556);
                                        phonemes = escaped;
                                    } else {
                                        phonemes = value;
                                    }
                                    switch (stts->type) {
                                    case STTS_TYPE_SVOX:
                                        if (Tag_AppendPhoneme(out, 0, phonemes, body) != 0)
                                            ret = 1;
                                        break;
                                    default:
                                        ret = 2;
                                        break;
                                    }
                                } else if (dynstring_nappend(out, s_08165244, 1) != 0) {
                                    ret = 1;
                                }
                                if (escaped != 0) {
                                    internStarRec_PAL_free(escaped);
                                    escaped = 0;
                                }
                                internStarRec_PAL_free(body);
                                continue;
                            case TAG_PHONEME:
                                body = internStarRec_PAL_calloc(1, len);
                                if (body == 0) {
                                    ret = 1;
                                } else if (Tag_ReadPhoneme(alphabet, value, body, &pos) == 0) {
                                    if (stts->f556[0] > 0 && *value != 0) {
                                        escaped = internStarRec_PAL_malloc(len);
                                        Text_Escape(value, escaped, (struct EscapeMap *)stts->f556);
                                        phonemes = escaped;
                                    } else {
                                        phonemes = value;
                                    }
                                    SttsConfig_Translate(stts->queue, alphabet, stts->f572);
                                    switch (stts->type) {
                                    case STTS_TYPE_SVOX:
                                        if (Tag_AppendPhoneme(out, stts->f572, phonemes, body) != 0)
                                            ret = 1;
                                        break;
                                    default:
                                        ret = 2;
                                        break;
                                    }
                                } else if (dynstring_nappend(out, s_08165244, 1) != 0) {
                                    ret = 1;
                                }
                                if (escaped != 0) {
                                    internStarRec_PAL_free(escaped);
                                    escaped = 0;
                                }
                                internStarRec_PAL_free(body);
                                continue;
                            case TAG_BREAK:
                                if (Tag_ReadBreak(alphabet, value, &pos) == 0) {
                                    if (dynstring_append(out, s_081652c0, value) != 0)
                                        ret = 1;
                                    continue;
                                }
                                break;
                            }
                        }
                        if (dynstring_nappend(out, s_08165244, 1) != 0)
                            ret = 1;
                    }
                } else {
                    if (dynstring_nappend(out, pos, StarRec_PAL_strlen(pos)) != 0)
                        ret = 1;
                    *(char *)pos = 0;
                }
            }
        }
    }
    if (copy != 0)
        internStarRec_PAL_free(copy);
    if (value != 0)
        internStarRec_PAL_free(value);
    if (alphabet != 0)
        internStarRec_PAL_free(alphabet);
    return ret;
}
