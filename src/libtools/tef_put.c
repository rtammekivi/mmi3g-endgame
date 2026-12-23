typedef struct TEF {
    void *scf;
    int w4;
    int mode;
    unsigned char pho;
    unsigned char pseudo;
    int col_ortho;
    int col_pho;
    int col_id;
    int col_pseudo;
    unsigned int cols;
    int w36;
    char *msg;
    int msgsize;
    char *buf;
    unsigned int bufsize;
} TEF;

extern int StarRecSCF_GetState(void *scf, int *a, int *line);
extern int StarRecSCF_SetColumnDataByIndex(void *scf, int col, const char *data);
extern int StarRecSCF_WriteDataLine(void *scf);
extern const char *StarRecSCF_GetErrorMessage(void *scf);
extern void *internStarRec_PAL_realloc(void *p, unsigned int n);
extern char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
extern char *StarRec_PAL_strcpy(char *d, const char *s);
extern char *StarRec_PAL_strcat(char *d, const char *s);
extern char *StarRec_PAL_strchr(const char *s, int c);
extern unsigned int StarRec_PAL_strlen(const char *s);
extern int StarRec_PAL_sprintf(char *d, const char *fmt, ...);
extern const char s_nomem[] __asm__("s_0003e574") __attribute__((visibility("hidden")));
extern const char s_fmt_d[] __asm__("s_0003e650") __attribute__((visibility("hidden")));
extern const char s_space[] __asm__("s_0003e678") __attribute__((visibility("hidden")));
extern const char s_illegal[] __asm__("s_0003e67c") __attribute__((visibility("hidden")));
extern const char s_none[] __asm__("s_0003e6b4") __attribute__((visibility("hidden")));
extern const char s_missing[] __asm__("s_0003e6b8") __attribute__((visibility("hidden")));
extern const char s_state[] __asm__("s_0003e6f0") __attribute__((visibility("hidden")));

int tef_put(TEF *h, unsigned int id, const unsigned char *ortho, unsigned int npho, const char **pho, unsigned int npse, const char **pse, unsigned char raw) __asm__("FUN_00015644");
int tef_put(TEF *h, unsigned int id, const unsigned char *ortho, unsigned int npho, const char **pho, unsigned int npse, const char **pse, unsigned char raw)
{
    int state;
    int line;
    int rc = 2;
    unsigned int i;
    unsigned int len;
    int r;

    if (h != 0) {
        if (h->mode == 4) {
            if ((npho != 0 && pho != 0 && *pho[0] != 0) || (npse != 0 && pse != 0 && *pse[0] != 0) || *ortho != 0) {
                StarRec_PAL_sprintf(h->buf, s_fmt_d, id);
                r = StarRecSCF_SetColumnDataByIndex(h->scf, h->col_id, h->buf);
                if (r == 0) {
                    r = StarRecSCF_SetColumnDataByIndex(h->scf, h->col_ortho, (const char *)ortho);
                    if (r == 0) {
                        if (pho != 0 && npho != 0) {
                            len = 0;
                            h->buf[0] = 0;
                            for (i = 0; pho != 0 && i < npho; i++) {
                                const char *bad;

                                if (raw != 0)
                                    bad = 0;
                                else {
                                    bad = StarRec_PAL_strchr(pho[i], ' ');
                                    if (bad == 0)
                                        bad = StarRec_PAL_strchr(pho[i], 9);
                                }
                                if (bad == 0) {
                                    unsigned int n = StarRec_PAL_strlen(pho[i]) + 2;

                                    if (len + n > h->bufsize) {
                                        h->bufsize = (len + n) * 2;
                                        h->buf = internStarRec_PAL_realloc(h->buf, h->bufsize);
                                        if (h->buf == 0) {
                                            StarRec_PAL_strcpy(h->msg, s_nomem);
                                            rc = 4;
                                            StarRecSCF_WriteDataLine(h->scf);
                                            break;
                                        }
                                    }
                                    if (i != 0)
                                        StarRec_PAL_strcat(h->buf, s_space);
                                    StarRec_PAL_strcat(h->buf, pho[i]);
                                    len += n - 1;
                                } else {
                                    StarRec_PAL_sprintf(h->msg, s_illegal, i + 1, pho[i]);
                                    rc = 7;
                                    StarRecSCF_WriteDataLine(h->scf);
                                    break;
                                }
                            }
                            if (rc == 2)
                                r = StarRecSCF_SetColumnDataByIndex(h->scf, h->col_pho, h->buf);
                        } else
                            r = StarRecSCF_SetColumnDataByIndex(h->scf, h->col_pho, s_none);
                        if (pse != 0 && npse != 0 && r == 0) {
                            len = 0;
                            h->buf[0] = 0;
                            for (i = 0; pse != 0 && i < npse; i++) {
                                const char *bad;

                                if (raw != 0)
                                    bad = 0;
                                else {
                                    bad = StarRec_PAL_strchr(pse[i], ' ');
                                    if (bad == 0)
                                        bad = StarRec_PAL_strchr(pse[i], 9);
                                }
                                if (bad == 0) {
                                    unsigned int n = StarRec_PAL_strlen(pse[i]) + 2;

                                    if (len + n > h->bufsize) {
                                        h->bufsize = (len + n) * 2;
                                        h->buf = internStarRec_PAL_realloc(h->buf, h->bufsize);
                                        if (h->buf == 0) {
                                            StarRec_PAL_strcpy(h->msg, s_nomem);
                                            rc = 4;
                                            StarRecSCF_WriteDataLine(h->scf);
                                            break;
                                        }
                                    }
                                    if (i != 0)
                                        StarRec_PAL_strcat(h->buf, s_space);
                                    StarRec_PAL_strcat(h->buf, pse[i]);
                                    len += n - 1;
                                } else {
                                    StarRec_PAL_sprintf(h->msg, s_illegal, i + 1, pse[i]);
                                    rc = 7;
                                    StarRecSCF_WriteDataLine(h->scf);
                                    break;
                                }
                            }
                            if (rc == 2)
                                r = StarRecSCF_SetColumnDataByIndex(h->scf, h->col_pseudo, h->buf);
                        } else if (h->cols > 2)
                            r = StarRecSCF_SetColumnDataByIndex(h->scf, h->col_pseudo, s_none);
                        if (r == 0 && rc == 2) {
                            r = StarRecSCF_WriteDataLine(h->scf);
                            if (r == 0)
                                rc = 0;
                        }
                    }
                }
                if (r != 0) {
                    char *dst;

                    StarRecSCF_WriteDataLine(h->scf);
                    dst = h->msg;
                    StarRec_PAL_strncpy(dst, StarRecSCF_GetErrorMessage(h->scf), h->msgsize - 1);
                }
            } else {
                line = 0;
                StarRecSCF_GetState(h->scf, &state, &line);
                StarRec_PAL_sprintf(h->msg, s_missing, line);
                rc = 6;
            }
        } else {
            StarRec_PAL_strcpy(h->msg, s_state);
            rc = 5;
        }
    } else
        rc = 3;
    return rc;
}
