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
    int next_id;
    char *msg;
    int msgsize;
    char *buf;
    unsigned int bufsize;
    unsigned int npho;
    char **pho_list;
    unsigned int npse;
    char **pse_list;
    void *ids;
} TEF;

extern int StarRecSCF_CheckNextLine(void *scf);
extern int StarRecSCF_GetColumnDataByIndex(void *scf, int col, char **data, int *len);
extern int StarRecSCF_GetState(void *scf, int *a, int *line);
extern const char *StarRecSCF_GetErrorMessage(void *scf);
extern void *internStarRec_PAL_realloc(void *p, unsigned int n);
extern int StarRec_PAL_atoi32(const char *s);
extern char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
extern char *StarRec_PAL_strcpy(char *d, const char *s);
extern char *StarRec_PAL_strcat(char *d, const char *s);
extern int StarRec_PAL_sprintf(char *d, const char *fmt, ...);
extern char *hash_num_get(void *t, unsigned int key) __asm__("FUN_00017588");
extern int hash_num_name(void *t, unsigned int key, unsigned int *id) __asm__("FUN_000175c0");
extern const char s_not_enough_memory[] __asm__("s_0003e574") __attribute__((visibility("hidden")));
extern const char s_no_valid_id_s_detected_in_li[] __asm__("s_0003e4b4") __attribute__((visibility("hidden")));
extern const char s_unable_to_get_id_in_line_d[] __asm__("s_0003e4dc") __attribute__((visibility("hidden")));
extern const char s_no_more_data_available[] __asm__("s_0003e4f8") __attribute__((visibility("hidden")));
extern const char s_no_orhography_detected_on_ne[] __asm__("s_0003e510") __attribute__((visibility("hidden")));
extern const char s_unable_to_get_ortographic_de[] __asm__("s_0003e540") __attribute__((visibility("hidden")));
extern const char s_unable_to_get_phonetic_descr[] __asm__("s_0003e588") __attribute__((visibility("hidden")));
extern const char s_unable_to_get_pseudo_phoneti[] __asm__("s_0003e5b8") __attribute__((visibility("hidden")));
extern const char s_missing_orthograpie[] __asm__("s_0003e5f0") __attribute__((visibility("hidden")));
extern const char s_or_phonetic_description[] __asm__("s_0003e608") __attribute__((visibility("hidden")));
extern const char s_or_pseudo_phonetic_descripti[] __asm__("s_0003e624") __attribute__((visibility("hidden")));
extern const char s_in_line[] __asm__("s_0003e644") __attribute__((visibility("hidden")));
extern const char s_d[] __asm__("s_0003e650") __attribute__((visibility("hidden")));
extern const char s_unable_to_get_data_in_this_s[] __asm__("s_0003e654") __attribute__((visibility("hidden")));

int tef_get(TEF *h, unsigned int *id, char **ortho, unsigned int *npho, char ***pho, unsigned int *npse, char ***pse, unsigned char raw) __asm__("FUN_00014f94");
int tef_get(TEF *h, unsigned int *id, char **ortho, unsigned int *npho, char ***pho, unsigned int *npse, char ***pse, unsigned char raw)
{
    char num[12];
    char *text;
    int len;
    int state;
    int line;
    int rc = 3;
    int r;

    if (h != 0) {
        if (npho != 0)
            *npho = 0;
        if (npse != 0)
            *npse = 0;
        rc = 2;
        if (h->mode == 2 || h->mode == 3) {
            r = 0;
            if (h->mode == 3)
                r = StarRecSCF_CheckNextLine(h->scf);
            else
                h->mode = 3;
            rc = 6;
            if (r == 0) {
                len = -1;
                if (h->col_id == 100000)
                    *id = h->next_id++;
                else {
                    r = StarRecSCF_GetColumnDataByIndex(h->scf, h->col_id, &text, &len);
                    if (r == 0) {
                        if (text != 0 && *(unsigned char *)text > 47 && *(unsigned char *)text <= 57) {
                            *id = StarRec_PAL_atoi32(text);
                            h->next_id = *id + 1;
                        } else if (text == 0 || *text == 0) {
                            *id = h->next_id++;
                        } else {
                            line = 0;
                            StarRecSCF_GetState(h->scf, &state, &line);
                            r = 4;
                            StarRec_PAL_sprintf(h->msg, s_no_valid_id_s_detected_in_li, text, line);
                        }
                    } else {
                        line = 0;
                        r = StarRecSCF_GetState(h->scf, &state, &line);
                        StarRec_PAL_sprintf(h->msg, s_unable_to_get_id_in_line_d, line);
                    }
                }
            } else if (r == 1) {
                StarRec_PAL_strcpy(h->msg, s_no_more_data_available);
                rc = 1;
            } else {
                char *dst = h->msg;

                StarRec_PAL_strncpy(dst, StarRecSCF_GetErrorMessage(h->scf), h->msgsize - 1);
            }
            if (ortho != 0 && r == 0 && h->col_ortho != 100000) {
                len = -1;
                r = StarRecSCF_GetColumnDataByIndex(h->scf, h->col_ortho, &text, &len);
                if (r == 0) {
                    *ortho = text;
                    if (text != 0 && *text != 0) {
                        if (hash_num_get(h->ids, *id) == 0)
                            hash_num_name(h->ids, *id, id);
                    }
                    if (*ortho == 0 || **ortho == 0) {
                        if (hash_num_get(h->ids, *id) == 0) {
                            line = 0;
                            StarRecSCF_GetState(h->scf, &state, &line);
                            StarRec_PAL_sprintf(h->msg, s_no_orhography_detected_on_ne, *id, line);
                            r = 4;
                        }
                    }
                } else {
                    line = 0;
                    StarRecSCF_GetState(h->scf, &state, &line);
                    StarRec_PAL_sprintf(h->msg, s_unable_to_get_ortographic_de, line);
                    r = 4;
                }
            }
            if (pho != 0 && npho != 0 && r == 0 && h->col_pho != 100000) {
                len = -1;
                r = StarRecSCF_GetColumnDataByIndex(h->scf, h->col_pho, &text, &len);
                if (r == 0) {
                    if (raw == 0) {
                        char *p;

                        if (text == 0) {
                            *pho = 0;
                            *npho = 0;
                        } else {
                            p = text;
                            *pho = h->pho_list;
                            while (*p != 0) {
                                ++*npho;
                                if (*npho >= h->npho) {
                                    h->npho *= 2;
                                    h->pho_list = internStarRec_PAL_realloc(h->pho_list, h->npho * 4);
                                    if (h->pho_list == 0) {
                                        rc = 4;
                                        StarRec_PAL_strcpy(h->msg, s_not_enough_memory);
                                        break;
                                    }
                                    *pho = h->pho_list;
                                }
                                h->pho_list[*npho - 1] = p;
                                while (*(unsigned char *)p != 0 && *(unsigned char *)p != ' ' && *(unsigned char *)p != 9)
                                    p++;
                                if (*p != 0) {
                                    *p = 0;
                                    p++;
                                    while (*(unsigned char *)p == ' ' || *(unsigned char *)p == 9)
                                        p++;
                                }
                            }
                        }
                        if (rc != 4)
                            rc = 0;
                    } else {
                        if (text == 0) {
                            *pho = 0;
                            *npho = 0;
                        } else {
                            h->pho_list[0] = text;
                            *pho = h->pho_list;
                            if (*text != 0)
                                *npho = 1;
                        }
                    }
                } else {
                    line = 0;
                    StarRecSCF_GetState(h->scf, &state, &line);
                    r = 4;
                    StarRec_PAL_sprintf(h->msg, s_unable_to_get_phonetic_descr, line);
                }
            }
            if (pse != 0 && npse != 0 && r == 0 && h->col_pseudo != 100000) {
                len = -1;
                r = StarRecSCF_GetColumnDataByIndex(h->scf, h->col_pseudo, &text, &len);
                if (r == 0) {
                    if (raw == 0) {
                        char *p;

                        if (text == 0) {
                            *pse = 0;
                            *npse = 0;
                        } else {
                            p = text;
                            *pse = h->pse_list;
                            while (*p != 0) {
                                ++*npse;
                                if (*npse >= h->npse) {
                                    h->npse *= 2;
                                    h->pse_list = internStarRec_PAL_realloc(h->pse_list, h->npse * 4);
                                    if (h->pse_list == 0) {
                                        rc = 4;
                                        StarRec_PAL_strcpy(h->msg, s_not_enough_memory);
                                        break;
                                    }
                                    *pse = h->pse_list;
                                }
                                h->pse_list[*npse - 1] = p;
                                while (*(unsigned char *)p != 0 && *(unsigned char *)p != ' ' && *(unsigned char *)p != 9)
                                    p++;
                                if (*p != 0) {
                                    *p = 0;
                                    p++;
                                    while (*(unsigned char *)p == ' ' || *(unsigned char *)p == 9)
                                        p++;
                                }
                            }
                        }
                        if (rc != 4)
                            rc = 0;
                    } else {
                        h->pse_list[0] = text;
                        *pse = h->pse_list;
                        if (*text != 0)
                            *npse = 1;
                    }
                } else {
                    line = 0;
                    StarRecSCF_GetState(h->scf, &state, &line);
                    r = 4;
                    StarRec_PAL_sprintf(h->msg, s_unable_to_get_pseudo_phoneti, line);
                }
            }
            if (r == 0) {
                if ((ortho != 0 && *ortho != 0 && *(unsigned char *)*ortho != 0) ||
                    (pho != 0 && *pho != 0 && npho != 0 && *npho != 0 && **pho != 0) ||
                    (pse != 0 && *pse != 0 && npse != 0 && *npse != 0 && **pse != 0))
                    rc = 0;
                else {
                    line = 0;
                    StarRecSCF_GetState(h->scf, &state, &line);
                    StarRec_PAL_sprintf(h->msg, s_missing_orthograpie);
                    if (pho != 0)
                        StarRec_PAL_strcat(h->msg, s_or_phonetic_description);
                    if (pse != 0)
                        StarRec_PAL_strcat(h->msg, s_or_pseudo_phonetic_descripti);
                    StarRec_PAL_strcat(h->msg, s_in_line);
                    StarRec_PAL_sprintf(num, s_d, line);
                    StarRec_PAL_strcat(h->msg, num);
                    rc = 6;
                }
            }
        } else {
            StarRec_PAL_strcpy(h->msg, s_unable_to_get_data_in_this_s);
            rc = 5;
        }
    }
    return rc;
}
