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
} TEF;

extern int StarRecSCF_SetHeaderInformation(void *scf, const char *name, int version, unsigned int cols, const char *a, const char *b, const char *c);
extern int StarRecSCF_SetSeparator(void *scf, unsigned char c);
extern int StarRecSCF_SetColumnDefinition(void *scf, int col, const char *name, int used);
extern int StarRecSCF_SetKeyInfo(void *scf, const char *key, const char *value);
extern const char *StarRecSCF_GetErrorMessage(void *scf);
extern char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
extern char *StarRec_PAL_strcpy(char *d, const char *s);
extern const char *scf_charset_name(unsigned char c) __asm__("FUN_00014e78");

extern const char s_sampa[] __attribute__((visibility("hidden")));
extern const char s_pseudosampa[] __attribute__((visibility("hidden")));
extern const char s_tef[] __asm__("s_0003e714") __attribute__((visibility("hidden")));
extern const char s_id[] __asm__("s_0003e718") __attribute__((visibility("hidden")));
extern const char s_ortho[] __asm__("s_0003e71c") __attribute__((visibility("hidden")));
extern const char s_pho[] __asm__("s_0003e724") __attribute__((visibility("hidden")));
extern const char s_pseudo[] __asm__("s_0003e728") __attribute__((visibility("hidden")));
extern const char s_phonetic_alphabet_pho[] __asm__("s_0003e730") __attribute__((visibility("hidden")));
extern const char s_phonetic_alphabet[] __asm__("s_0003e748") __attribute__((visibility("hidden")));
extern const char s_phonetic_alphabet_pseudo[] __asm__("s_0003e75c") __attribute__((visibility("hidden")));
extern const char s_pseudo_phonetic_alphabet[] __asm__("s_0003e774") __attribute__((visibility("hidden")));
extern const char s_invalid_phonetic_alphabet_ps[] __asm__("s_0003e78c") __attribute__((visibility("hidden")));
extern const char s_invalid_phonetic_alphabet_ph[] __asm__("s_0003e7b4") __attribute__((visibility("hidden")));
extern const char s_unable_to_set_header_informa[] __asm__("s_0003e7d8") __attribute__((visibility("hidden")));

int tef_set_header(TEF *h, const char *a, const char *b, const char *c, unsigned char pho, unsigned char pseudo, unsigned char sep, unsigned int cols) __asm__("FUN_00015afc");
int tef_set_header(TEF *h, const char *a, const char *b, const char *c, unsigned char pho, unsigned char pseudo, unsigned char sep, unsigned int cols)
{
    int rc = 2;

    if (h != 0) {
        if (h->mode == 1) {
            int r = StarRecSCF_SetHeaderInformation(h->scf, s_tef, 3, cols, a, b, c);

            if (r == 0) {
                h->cols = cols;
                r = StarRecSCF_SetSeparator(h->scf, sep);
                if (r == 0) {
                    h->pho = pho;
                    h->pseudo = pseudo;
                    if (cols > 2)
                        r = StarRecSCF_SetColumnDefinition(h->scf, 1, s_id, 1);
                    else
                        r = StarRecSCF_SetColumnDefinition(h->scf, 1, s_id, 0);
                    if (r == 0) {
                        r = StarRecSCF_SetColumnDefinition(h->scf, 2, s_ortho, 1);
                        if (r == 0) {
                            r = StarRecSCF_SetColumnDefinition(h->scf, 3, s_pho, 1);
                            if (r == 0) {
                                if (cols > 2)
                                    r = StarRecSCF_SetColumnDefinition(h->scf, 4, s_pseudo, 1);
                                if (r == 0) {
                                    const char *name = scf_charset_name(h->pho);

                                    if (name != 0) {
                                        if (cols > 3)
                                            r = StarRecSCF_SetKeyInfo(h->scf, s_phonetic_alphabet_pho, name);
                                        else
                                            r = StarRecSCF_SetKeyInfo(h->scf, s_phonetic_alphabet, s_sampa);
                                        if (cols > 2) {
                                            name = scf_charset_name(h->pseudo);
                                            if (name != 0) {
                                                if (cols > 3)
                                                    r = StarRecSCF_SetKeyInfo(h->scf, s_phonetic_alphabet_pseudo, name);
                                                else
                                                    r = StarRecSCF_SetKeyInfo(h->scf, s_pseudo_phonetic_alphabet, s_pseudosampa);
                                            } else
                                                StarRec_PAL_strcpy(h->msg, s_invalid_phonetic_alphabet_ps);
                                        }
                                    } else {
                                        r = 4;
                                        StarRec_PAL_strcpy(h->msg, s_invalid_phonetic_alphabet_ph);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (r == 0) {
                h->col_id = 1;
                h->col_ortho = 2;
                h->col_pho = 3;
                if (cols > 2)
                    h->col_pseudo = 4;
                h->mode = 4;
                rc = 0;
            } else {
                char *dst = h->msg;

                rc = 2;
                StarRec_PAL_strncpy(dst, StarRecSCF_GetErrorMessage(h->scf), h->msgsize - 1);
            }
        } else {
            rc = 5;
            StarRec_PAL_strcpy(h->msg, s_unable_to_set_header_informa);
        }
    } else
        rc = 3;
    return rc;
}
