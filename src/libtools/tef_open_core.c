typedef struct TEF {
    void *scf;
    int iomode;
    int mode;
    unsigned char pho;
    unsigned char pseudo;
    int col_ortho;
    int col_pho;
    int col_id;
    int col_pseudo;
    unsigned int version;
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

extern void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
extern void *new_hash_b(unsigned int n, unsigned char flag) __asm__("FUN_000178b8");
extern int StarRecSCF_OpenWithErrorMessage2(TEF *h, void *io, int c, int d, char *msg, int msgsize, int flags);
extern int StarRec_IoModeGet(void *io, int *mode);
extern int StarRecSCF_GetHeaderInformation(void *scf, char **name, int *major, int *minor, int *a, int *b, int *c);
extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
extern int StarRec_PAL_sprintf(char *d, const char *fmt, ...);
extern int StarRecSCF_RegisterKey(void *scf, const char *key);
extern int StarRecSCF_CheckNextLine(void *scf);
extern const char *StarRecSCF_GetErrorMessage(void *scf);
extern int StarRecSCF_GetColumnDefinitionByName(void *scf, const char *name, int *index, int *type);
extern int StarRecSCF_GetKeyInfo(void *scf, const char *key, char **text, int *len);
extern int StarRecTEF_Close(TEF *h);
extern int scf_charset_id(const char *name) __asm__("FUN_00014ed4");
extern char *str_ncopy(char *dst, const char *src, unsigned int n);
extern char *str_ncat(char *dst, const char *src, unsigned int n);
extern const char s_d[] __asm__("s_0003e650") __attribute__((visibility("hidden")));
extern const char s_tef[] __asm__("s_0003e714") __attribute__((visibility("hidden")));
extern const char s_id[] __asm__("s_0003e718") __attribute__((visibility("hidden")));
extern const char s_ortho[] __asm__("s_0003e71c") __attribute__((visibility("hidden")));
extern const char s_pho[] __asm__("s_0003e724") __attribute__((visibility("hidden")));
extern const char s_pseudo[] __asm__("s_0003e728") __attribute__((visibility("hidden")));
extern const char s_phonetic_alphabet_pho[] __asm__("s_0003e730") __attribute__((visibility("hidden")));
extern const char s_phonetic_alphabet[] __asm__("s_0003e748") __attribute__((visibility("hidden")));
extern const char s_phonetic_alphabet_pseudo[] __asm__("s_0003e75c") __attribute__((visibility("hidden")));
extern const char s_pseudo_phonetic_alphabet[] __asm__("s_0003e774") __attribute__((visibility("hidden")));
extern const char s_bad_header[] __asm__("s_0003e808") __attribute__((visibility("hidden")));
extern const char s_key_any[] __asm__("s_0003e84c") __attribute__((visibility("hidden")));
extern const char s_column_prefix[] __asm__("s_0003e850") __attribute__((visibility("hidden")));
extern const char s_column[] __asm__("s_0003e86c") __attribute__((visibility("hidden")));
extern const char s_id_type[] __asm__("s_0003e874") __attribute__((visibility("hidden")));
extern const char s_id_missing[] __asm__("s_0003e888") __attribute__((visibility("hidden")));
extern const char s_open_quote[] __asm__("s_0003e8a0") __attribute__((visibility("hidden")));
extern const char s_close_quote[] __asm__("s_0003e8a4") __attribute__((visibility("hidden")));
extern const char s_text_type[] __asm__("s_0003e8a8") __attribute__((visibility("hidden")));
extern const char s_text_missing[] __asm__("s_0003e8bc") __attribute__((visibility("hidden")));
extern const char s_bad_pho_alphabet[] __asm__("s_0003e8d8") __attribute__((visibility("hidden")));
extern const char s_alphabet_end[] __asm__("s_0003e914") __attribute__((visibility("hidden")));
extern const char s_bad_pseudo_alphabet[] __asm__("s_0003e918") __attribute__((visibility("hidden")));

int tef_open(TEF **out, void *io, int c, int d, char *msg, int msgsize, unsigned char strict, int flags)
    __asm__("FUN_00015e00");
int tef_open(TEF **out, void *io, int c, int d, char *msg, int msgsize, unsigned char strict, int flags)
{
    char num[12];
    int h1;
    int h2;
    int h3;
    char *name;
    int index;
    int type;
    char *text;
    int pho_len;
    int pseudo_len;
    TEF *h = 0;
    int rc;
    int r;

    if (io == 0)
        rc = 3;
    else {
        h = (TEF *)internStarRec_PAL_calloc(1, 76);
        if (h == 0)
            rc = 4;
        else {
            h->next_id = 0;
            h->col_id = 100000;
            h->col_ortho = 100000;
            h->col_pho = 100000;
            h->col_pseudo = 100000;
            h->msgsize = 1024;
            h->msg = (char *)internStarRec_PAL_calloc(1024, 1);
            if (h->msg == 0)
                rc = 4;
            else {
                h->bufsize = 1024;
                h->buf = (char *)internStarRec_PAL_calloc(1024, 1);
                if (h->buf == 0)
                    rc = 4;
                else {
                    rc = 0;
                    h->npho = 10;
                    h->pho_list = (char **)internStarRec_PAL_calloc(10, 4);
                    if (h->pho_list == 0)
                        rc = 4;
                    h->npse = 10;
                    h->pse_list = (char **)internStarRec_PAL_calloc(10, 4);
                    if (h->pse_list == 0)
                        rc = 4;
                    if (rc == 0) {
                        h->ids = new_hash_b(100, 1);
                        if (h->ids == 0)
                            rc = 4;
                        else {
                            rc = 8;
                            if (StarRecSCF_OpenWithErrorMessage2(h, io, c, d, msg, msgsize, flags) == 0) {
                                rc = 6;
                                if (StarRec_IoModeGet(io, &h->iomode) == 0 && (h->iomode == 1 || h->iomode == 4)) {
                                    rc = 10;
                                    h->mode = 1;
                                    if (h->iomode == 1) {
                                        r = StarRecSCF_GetHeaderInformation(h->scf, &name, &index, &type, &h1, &h2,
                                                                            &h3);
                                        if (r == 0) {
                                            if (strict == 0 || (StarRec_PAL_strcmp(name, s_tef) == 0 && index == 3 &&
                                                                (unsigned int)(type - 2) < 3)) {
                                                rc = 9;
                                                h->version = type;
                                            } else {
                                                r = 4;
                                                if (msg != 0 && msgsize != 0) {
                                                    str_ncopy(msg, s_bad_header, msgsize);
                                                    msg[msgsize - 1] = 0;
                                                }
                                            }
                                            if (h->version > 3) {
                                                if (r == 0)
                                                    r = StarRecSCF_RegisterKey(h->scf, s_key_any);
                                            } else {
                                                if (r == 0)
                                                    r = StarRecSCF_RegisterKey(h->scf, s_phonetic_alphabet_pho);
                                                if (r == 0)
                                                    r = StarRecSCF_RegisterKey(h->scf, s_phonetic_alphabet);
                                                if (r == 0)
                                                    r = StarRecSCF_RegisterKey(h->scf, s_phonetic_alphabet_pseudo);
                                                if (r == 0)
                                                    r = StarRecSCF_RegisterKey(h->scf, s_pseudo_phonetic_alphabet);
                                            }
                                        }
                                        if (r == 0) {
                                            rc = 6;
                                            r = StarRecSCF_CheckNextLine(h->scf);
                                            if (r == 1)
                                                rc = 1;
                                            else if (r != 0) {
                                                if (msg != 0 && msgsize != 0) {
                                                    StarRec_PAL_strncpy(msg, StarRecSCF_GetErrorMessage(h->scf),
                                                                        msgsize);
                                                    msg[msgsize - 1] = 0;
                                                }
                                            }
                                        }
                                        if (r == 0) {
                                            rc = 9;
                                            r = StarRecSCF_GetColumnDefinitionByName(h->scf, s_id, &index, &type);
                                            if ((r == 0 && (strict == 0 || (h->version - 3 < 2 && type == 1) ||
                                                            (h->version == 2 && type == 0))) ||
                                                (r == 10 && strict == 0)) {
                                                if (r == 0)
                                                    h->col_id = index;
                                                else
                                                    r = 0;
                                            } else {
                                                if (msg != 0 && msgsize != 0) {
                                                    str_ncopy(msg, s_column_prefix, msgsize);
                                                    if (r == 0) {
                                                        r = 4;
                                                        str_ncat(msg, s_column, msgsize);
                                                        StarRec_PAL_sprintf(num, s_d, index);
                                                        str_ncat(msg, num, msgsize);
                                                        str_ncat(msg, s_id_type, msgsize);
                                                    } else
                                                        str_ncat(msg, s_id_missing, msgsize);
                                                    if (h->version != 2)
                                                        str_ncat(msg, s_open_quote, msgsize);
                                                    str_ncat(msg, s_id, msgsize);
                                                    if (h->version != 2)
                                                        str_ncat(msg, s_close_quote, msgsize);
                                                    msg[msgsize - 1] = 0;
                                                } else if (r == 0)
                                                    r = 4;
                                                rc = 9;
                                            }
                                        }
                                        if (r == 0) {
                                            r = StarRecSCF_GetColumnDefinitionByName(h->scf, s_ortho, &index, &type);
                                            if (r == 0 && (strict == 0 || type == 1))
                                                h->col_ortho = index;
                                            else if (msg != 0 && msgsize != 0) {
                                                str_ncopy(msg, s_column_prefix, msgsize);
                                                if (r == 0) {
                                                    r = 4;
                                                    str_ncat(msg, s_column, msgsize);
                                                    StarRec_PAL_sprintf(num, s_d, index);
                                                    str_ncat(msg, num, msgsize);
                                                    str_ncat(msg, s_text_type, msgsize);
                                                } else
                                                    str_ncat(msg, s_text_missing, msgsize);
                                                str_ncat(msg, s_ortho, msgsize);
                                                str_ncat(msg, s_close_quote, msgsize);
                                                msg[msgsize - 1] = 0;
                                            } else if (r == 0)
                                                r = 4;
                                            rc = 9;
                                        }
                                        if (r == 0) {
                                            r = StarRecSCF_GetColumnDefinitionByName(h->scf, s_pho, &index, &type);
                                            if ((r == 0 && (strict == 0 || type == 1)) || (r == 10 && strict == 0)) {
                                                if (r == 0)
                                                    h->col_pho = index;
                                                else
                                                    r = 0;
                                            } else if (msg != 0 && msgsize != 0) {
                                                str_ncopy(msg, s_column_prefix, msgsize);
                                                if (r == 0) {
                                                    r = 4;
                                                    str_ncat(msg, s_column, msgsize);
                                                    StarRec_PAL_sprintf(num, s_d, index);
                                                    str_ncat(msg, num, msgsize);
                                                    str_ncat(msg, s_text_type, msgsize);
                                                } else
                                                    str_ncat(msg, s_text_missing, msgsize);
                                                str_ncat(msg, s_pho, msgsize);
                                                str_ncat(msg, s_close_quote, msgsize);
                                                msg[msgsize - 1] = 0;
                                            } else if (r == 0)
                                                r = 4;
                                            rc = 9;
                                        }
                                        if (r == 0) {
                                            if (h->version > 2) {
                                                r = StarRecSCF_GetColumnDefinitionByName(h->scf, s_pseudo, &index,
                                                                                         &type);
                                                if ((r == 0 && (strict == 0 || type == 1)) ||
                                                    (r == 10 && strict == 0)) {
                                                    if (r == 0)
                                                        h->col_pseudo = index;
                                                    else
                                                        r = 0;
                                                } else if (msg != 0 && msgsize != 0) {
                                                    str_ncopy(msg, s_column_prefix, msgsize);
                                                    if (r == 0) {
                                                        r = 4;
                                                        str_ncat(msg, s_column, msgsize);
                                                        StarRec_PAL_sprintf(num, s_d, index);
                                                        str_ncat(msg, num, msgsize);
                                                        str_ncat(msg, s_text_type, msgsize);
                                                    } else
                                                        str_ncat(msg, s_text_missing, msgsize);
                                                    str_ncat(msg, s_pseudo, msgsize);
                                                    str_ncat(msg, s_close_quote, msgsize);
                                                    msg[msgsize - 1] = 0;
                                                } else if (r == 0)
                                                    r = 4;
                                                rc = 9;
                                            }
                                        }
                                        if (r == 0) {
                                            if (h->col_pho != 100000) {
                                                pho_len = -1;
                                                r = StarRecSCF_GetKeyInfo(h->scf, s_phonetic_alphabet_pho, &text,
                                                                          &pho_len);
                                                if (pho_len < 1) {
                                                    pho_len = -1;
                                                    r = StarRecSCF_GetKeyInfo(h->scf, s_phonetic_alphabet, &text,
                                                                              &pho_len);
                                                }
                                                if (r == 0 && scf_charset_id(text) != 0)
                                                    h->pho = scf_charset_id(text);
                                                else if (h->version > 3 && ((r == 0 && pho_len <= 0) || r == 10)) {
                                                    r = 0;
                                                    h->pho = 10;
                                                } else {
                                                    if (msg != 0 && msgsize != 0) {
                                                        str_ncopy(msg, s_bad_pho_alphabet, msgsize);
                                                        str_ncat(msg, text, msgsize);
                                                        str_ncat(msg, s_alphabet_end, msgsize);
                                                        msg[msgsize - 1] = 0;
                                                    }
                                                    if (r == 0)
                                                        r = 4;
                                                    rc = 9;
                                                }
                                            }
                                        }
                                        if (r == 0) {
                                            if (h->version > 2 && h->col_pseudo != 100000) {
                                                pseudo_len = -1;
                                                r = StarRecSCF_GetKeyInfo(h->scf, s_phonetic_alphabet_pseudo, &text,
                                                                          &pseudo_len);
                                                if (pseudo_len < 1) {
                                                    pseudo_len = -1;
                                                    r = StarRecSCF_GetKeyInfo(h->scf, s_pseudo_phonetic_alphabet,
                                                                              &text, &pseudo_len);
                                                }
                                                if (r == 0 && scf_charset_id(text) != 0)
                                                    h->pseudo = scf_charset_id(text);
                                                else if (h->version > 3 && ((r == 0 && pseudo_len <= 0) || r == 10)) {
                                                    r = 0;
                                                    h->pseudo = 13;
                                                } else {
                                                    if (msg != 0 && msgsize != 0) {
                                                        str_ncopy(msg, s_bad_pseudo_alphabet, msgsize);
                                                        str_ncat(msg, text, msgsize);
                                                        str_ncat(msg, s_alphabet_end, msgsize);
                                                        msg[msgsize - 1] = 0;
                                                    }
                                                    if (r == 0)
                                                        r = 4;
                                                    rc = 9;
                                                }
                                            }
                                        }
                                        if (r == 0) {
                                            rc = 0;
                                            h->mode = 2;
                                        }
                                        if (r == 17) {
                                            if (msg != 0 && msgsize != 0) {
                                                str_ncopy(msg, StarRecSCF_GetErrorMessage(h->scf), msgsize);
                                                msg[msgsize - 1] = 0;
                                            }
                                            rc = 11;
                                        }
                                    } else
                                        rc = 0;
                                }
                            }
                        }
                    }
                }
            }
            if (rc != 0) {
                StarRecTEF_Close(h);
                h = 0;
            }
        }
    }
    *out = h;
    return rc;
}
