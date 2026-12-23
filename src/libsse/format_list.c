typedef struct {
    int a0;
    int a4;
    int a8;
    int a12;
    short s16;
    short s18;
    short s20;
    short pad22;
    int a24;
    short s28;
} List;

extern char *StarRec_PAL_strcat(char *dst, const char *src);
extern unsigned int StarRec_PAL_strlen(const char *s);
extern int int_to_text(char *dst, int v, int m);

static const char sep[] = " ";

int format_list(List *o, unsigned short flag, char *buf)
{
    int_to_text(buf, o->a0, 0);
    StarRec_PAL_strcat(buf, sep);
    int_to_text(buf + StarRec_PAL_strlen(buf), o->a4, 0);
    StarRec_PAL_strcat(buf, sep);
    int_to_text(buf + StarRec_PAL_strlen(buf), o->a8, 0);
    StarRec_PAL_strcat(buf, sep);
    int_to_text(buf + StarRec_PAL_strlen(buf), o->a12, 1);
    StarRec_PAL_strcat(buf, sep);
    int_to_text(buf + StarRec_PAL_strlen(buf), o->s16, 1);
    StarRec_PAL_strcat(buf, sep);
    int_to_text(buf + StarRec_PAL_strlen(buf), o->s18, 1);
    StarRec_PAL_strcat(buf, sep);
    int_to_text(buf + StarRec_PAL_strlen(buf), o->s20, 1);
    StarRec_PAL_strcat(buf, sep);
    int_to_text(buf + StarRec_PAL_strlen(buf), o->a24, 1);
    if (flag != 1) {
        StarRec_PAL_strcat(buf, sep);
        return int_to_text(buf + StarRec_PAL_strlen(buf), o->s28, 1);
    }
}
