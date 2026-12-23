extern int TE_Realloc(char **p, unsigned *size, unsigned need);
extern void internStarRec_PAL_free(void *p);
extern int StarRec_PAL_fgetc(void *f);
extern int StarRec_PAL_ferror(void *f);
extern void CS_Trim(char *s);

int TF_Read_Line_Malloc(void *f, char **out)
{
    unsigned size = 0;
    unsigned n = 0;
    int rc;
    int stop;
    int c;

    *out = 0;
    for (;;) {
        rc = TE_Realloc(out, &size, n + 1);
        if (rc != 0) {
            internStarRec_PAL_free(*out);
            *out = 0;
            return 1296;
        }
        c = StarRec_PAL_fgetc(f);
        if (c == -1 && StarRec_PAL_ferror(f) != 0) {
            internStarRec_PAL_free(*out);
            *out = 0;
            return 1285;
        }
        rc = c == -1;
        if (((c == '\n') | (c == -1)) || c == 0) {
            (*out)[n] = 0;
            CS_Trim(*out);
            stop = (**out != 0) | rc;
            if (stop)
                return 0;
            n = 0;
        } else {
            (*out)[n] = c;
            n++;
        }
    }
}
