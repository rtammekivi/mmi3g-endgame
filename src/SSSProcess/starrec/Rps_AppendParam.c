/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
char *int2dezstr(int value, char *dest);
char *uint2hexstr(unsigned int value, char *dest);
int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *dst, const char *src);
char *StarRec_PAL_strcat(char *dst, const char *src);

void *memset(void *p, int c, unsigned int size);

struct RpsParam {
    const char *name;
    int f4;
    int type;
    void *value;
};

int Rps_AppendParam(char *text, unsigned int size, struct RpsParam *param) __asm__("FUN_08104684");

extern char s_08179f50[], s_08179f54[], s_08179f58[], s_08179fa0[];

int Rps_AppendParam(char *text, unsigned int size, struct RpsParam *param)
{
    int ret = 0;
    char number[15];
    const char *value = 0;

    number[0] = s_08179fa0[0];
    memset(number + 1, 0, 14);
    switch ((unsigned char)param->type) {
    case 1:
        value = param->value;
        break;
    case 7:
        value = *(const char **)param->value;
        break;
    case 2:
        value = int2dezstr(*(int *)param->value, number);
        break;
    case 5:
        value = uint2hexstr(*(unsigned char *)param->value, number);
        break;
    case 6:
        value = uint2hexstr(*(unsigned short *)param->value, number);
        break;
    case 3:
        value = uint2hexstr(*(unsigned int *)param->value, number);
        break;
    case 4:
    case 8:
        value = s_08179f50;
        if (*(int *)param->value != 0)
            value = s_08179f54;
        break;
    }
    if (value != 0) {
        char equal[] = "=";

        if (StarRec_PAL_strlen(text) + StarRec_PAL_strlen(param->name) + StarRec_PAL_strlen(equal)
                + StarRec_PAL_strlen(value) + StarRec_PAL_strlen(s_08179f58) >= size)
            ret = -4;
        else
            StarRec_PAL_strcat(StarRec_PAL_strcat(StarRec_PAL_strcat(StarRec_PAL_strcpy(text, param->name), equal),
                                                  value), s_08179f58);
    }
    return ret;
}
