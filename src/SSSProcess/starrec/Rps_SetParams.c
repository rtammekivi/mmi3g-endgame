/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

extern const char s_08179f50[], s_08179f54[], s_08179f58[], s_08179f5c[], s_08179fa0[], s_08179fe0[], s_0817a014[];
extern const char s_0817a03c[], s_0817a058[], s_0817a05c[], s_0817a068[], s_0817a0e4[], s_0817a10c[], s_0817a118[];
extern const char s_0817a134[], s_0817a14c[], s_0817a154[], s_0817a168[], s_0817a17c[], s_0817a19c[], s_0817a1ac[];
extern const char s_0817a1bc[];
extern const short *_Tolotab;

void *memset(void *p, int c, unsigned int size);
int StarRec_PAL_strcspn(const char *s, const char *set);
int dezstr2int(const char *text);
unsigned int hexstr2uint(const char *text);
int Rps_CopyText(void *value, const char *text, int len) __asm__("FUN_08104598");
void Rps_Concat(struct Rps *rps, const char *text, ...) __asm__("FUN_081047b4");
int Rps_SetParams(struct Rps *rps, const char *text) __asm__("FUN_08104c0c");

static __inline__ void clearText(char *text, int size)
{
    text[0] = s_08179fa0[0];
    memset(text + 1, 0, size - 1);
}

int Rps_SetParams(struct Rps *rps, const char *text)
{
    struct RpsItem *param;
    char name[256];
    char value[256];
    char *pos;
    int len;
    int i;
    char c;
    char *end;

    while (c = *text, Rps_IsSpace(c))
        text++;
    if (c == 0) {
        StarRec_PAL_strcpy(rps->buf, s_08179fe0);
        return -2;
    }
    for (i = 0; i < rps->count; i++)
        rps->items[i].f16 = 0;
    while (*text != 0) {
        int err;
        unsigned char last;

        name[0] = s_08179fa0[0];
        memset(name + 1, 0, 255);
        clearText(value, sizeof(value));
        pos = 0;
        len = StarRec_PAL_strcspn(text, s_0817a14c);
        if (len < 1 || len > 255) {
            StarRec_PAL_strcpy(rps->buf, s_0817a014);
            return -2;
        }
        StarRec_PAL_strncpy(name, text, len);
        name[len] = 0;
        text += len;
        while (c = *text, Rps_IsSpace(c))
            text++;
        text++;
        if (c != '=') {
            StarRec_PAL_strcpy(rps->buf, s_0817a0e4);
            StarRec_PAL_strcat(rps->buf, name);
            StarRec_PAL_strcat(rps->buf, s_0817a10c);
            return -2;
        }
        while (Rps_IsSpace(*text))
            text++;
        param = Rps_Find(rps, name, -1);
        if (param == 0) {
            Rps_Concat(rps, s_0817a03c, name, s_0817a058, 0);
            return -6;
        }
        if (param->f16 != 0) {
            StarRec_PAL_strcpy(rps->buf, s_0817a05c);
            StarRec_PAL_strcat(rps->buf, name);
            StarRec_PAL_strcat(rps->buf, s_0817a068);
            return -3;
        }
        param->f16 = 1;
        pos = (char *)text;
        i = StarRec_PAL_strcspn(text, s_08179f58);
        text += i;
        len = i;
        if (StarRec_PAL_strlen(text) != 0)
            text++;
        while (Rps_IsSpace(*text))
            text++;
        end = pos + i - 1;
        while (i > 0 && (last = *end--, Rps_IsSpace(last))) {
            len--;
            i--;
        }
        if ((param->type & 0xff) != 7) {
            if ((unsigned int)len > 255) {
                StarRec_PAL_strcpy(rps->buf, s_0817a05c);
                StarRec_PAL_strcat(rps->buf, name);
                StarRec_PAL_strcat(rps->buf, s_0817a118);
                return -2;
            }
            pos = StarRec_PAL_strncpy(value, pos, len);
            pos[len] = 0;
        }
        if (param != 0) {
            if (((unsigned int)param->type >> 29) & 1) {
                StarRec_PAL_strcpy(rps->buf, s_0817a05c);
                StarRec_PAL_strcat(rps->buf, name);
                StarRec_PAL_strcat(rps->buf, s_0817a134);
                return -6;
            }
            switch (param->type & 0xff) {
            case 0:
                break;
            case 1:
                StarRec_PAL_strcpy(param->value, pos);
                break;
            case 7:
                err = Rps_CopyText(param->value, pos, len);
                if (err != 0) {
                    char *buf = StarRec_PAL_strcpy(rps->buf, s_0817a154);

                    StarRec_PAL_strcat(buf, err == -5 ? s_0817a168 : s_0817a17c);
                    return -6;
                }
                break;
            case 2:
                *(int *)param->value = dezstr2int(pos);
                break;
            case 3:
                {
                    unsigned int *dst = (unsigned int *)param->value;

                    *dst = hexstr2uint(pos);
                }
                break;
            case 6:
                *(unsigned short *)param->value = hexstr2uint(pos);
                break;
            case 5:
                *(unsigned char *)param->value = hexstr2uint(pos);
                break;
            case 4:
                for (i = 0; pos[i] != 0; i++)
                    pos[i] = _Tolotab[pos[i]];
                if (StarRec_PAL_strcmp(pos, s_08179f54) == 0) {
                    *(int *)param->value = 1;
                } else if (StarRec_PAL_strcmp(pos, s_08179f50) == 0) {
                    *(int *)param->value = 0;
                } else if (StarRec_PAL_strcmp(pos, s_08179f5c) != 0) {
                    StarRec_PAL_strcpy(rps->buf, s_0817a19c);
                    StarRec_PAL_strcat(rps->buf, pos);
                    StarRec_PAL_strcat(rps->buf, s_0817a1ac);
                    StarRec_PAL_strcat(rps->buf, name);
                    return -2;
                }
                break;
            case 8:
                for (i = 0; pos[i] != 0; i++)
                    pos[i] = _Tolotab[pos[i]];
                if (StarRec_PAL_strcmp(pos, s_08179f50) == 0) {
                    *(int *)param->value = 0;
                } else {
                    StarRec_PAL_strcpy(rps->buf, s_0817a19c);
                    StarRec_PAL_strcat(rps->buf, pos);
                    StarRec_PAL_strcat(rps->buf, s_0817a1ac);
                    StarRec_PAL_strcat(rps->buf, name);
                    return -2;
                }
                break;
            default:
                StarRec_PAL_strcpy(rps->buf, s_0817a1bc);
                StarRec_PAL_strcat(rps->buf, name);
                return -2;
            }
        }
    }
    return 0;
}
