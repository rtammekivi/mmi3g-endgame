#include "scf.h"

#define PARK(n) void n(void) {}

static const char s_missing_column_definition[28] __attribute__((used, aligned(4))) = "missing column definition";
static const char s_column_d_is_not[36] __attribute__((used, aligned(4))) = "column %d is not defined at line %d";
static const char s_state_violation[16] __attribute__((used, aligned(4))) = "state violation";
static const char s_column_s_is_already[28] __attribute__((used, aligned(4))) = "column %s is already set";
static const char s_data_are_not_in[44] __attribute__((used, aligned(4))) = "data are not in the specified character set";
static const char s_not_enough_memory[20] __attribute__((used, aligned(4))) = "not enough memory";
static const char s_column_index_d_out[44] __attribute__((used, aligned(4))) = "column index %d out of valid range (1..%d)";
static const char s_column_name_s_is[48] __attribute__((used, aligned(4))) = "column name %s is already used for column %d";
static const char s_column_d_s_in[64] __attribute__((used, aligned(4))) = "column %d (%s) in line %d is already defined to %s at line %d";
static const char s_format_not_implemented[24] __attribute__((used, aligned(4))) = "format not implemented";
static const char s_unable_to_write_data[32] __attribute__((used, aligned(4))) = "unable to write data line (%d)";
static const char s_unable_to_convert_data[52] __attribute__((used, aligned(4))) = "unable to convert data for specified character set";
static const char s_no_access_to_memory[20] __attribute__((used, aligned(4))) = "no access to memory";
static const char s_no_org_data_available[24] __attribute__((used, aligned(4))) = "no org data available";
static const char s_i_m_not_able[48] __attribute__((used, aligned(4))) = "I'm not able to store the value %s to key %s";
static const char s_invalid_io_handle[20] __attribute__((used, aligned(4))) = "invalid IO-Handle";
static const char s_unable_to_get_open[36] __attribute__((used, aligned(4))) = "unable to get open-mode from file";
static const char s_unable_to_get_character[40] __attribute__((used, aligned(4))) = "unable to get character size from file";
static const char s_invalid_open_mode_detected[28] __attribute__((used, aligned(4))) = "invalid open-mode detected";
static const char s_invalid_charset[20] __attribute__((used, aligned(4))) = "invalid charset (";
static const char s_specified[12] __attribute__((used, aligned(4))) = ") specified";
static const char s_invalid_header_definition_in[40] __attribute__((used, aligned(4))) = "invalid header definition in file found";
static const char s_star[4] __attribute__((used, aligned(4))) = "*";
static const char s_empty[4] __attribute__((used, aligned(4))) = "";
static const char s_unknown_key_s[16] __attribute__((used, aligned(4))) = "unknown key %s";
static const char s_c_s_s[8] __attribute__((used, aligned(4))) = "%c%s %s";
static const char s_end_of_datastream_at[32] __attribute__((used, aligned(4))) = "end of datastream at line %d";
static const char s_error_while_reading_next[44] __attribute__((used, aligned(4))) = "error while reading next line (in line %d)";
static const char s_d_character_is_not[64] __attribute__((used, aligned(4))) = "%d. character is not in the specified character set in line %d";
static const char s_separator[12] __attribute__((used, aligned(4))) = "Separator";
static const char s_0x[4] __attribute__((used, aligned(4))) = "0x";
static const char s_s_is_no_valid[40] __attribute__((used, aligned(4))) = "%s is no valid hex-number in line %d";
static const char s_column[8] __attribute__((used, aligned(4))) = "Column";
static const char s_syntaxerror_in_column_d[88] __attribute__((used, aligned(4))) = "syntaxerror in column %d detected in line %d (character after quotation mark detected)";
static const char s_more_then_d_columns[44] __attribute__((used, aligned(4))) = "more then %d columns detected in line %d";
static const char s_no_data_in_column[44] __attribute__((used, aligned(4))) = "no data in column %d available in line %d";
static const char s_invalid_escape_sequence_c[60] __attribute__((used, aligned(4))) = "invalid escape sequence %c%c detected in column %d ,line %d";
static const char s_illegal_character_detected_after[56] __attribute__((used, aligned(4))) = "illegal character detected after column %d in line %d";
static const char s_missing_closing_quotation_mark[56] __attribute__((used, aligned(4))) = "missing closing quotation mark in column %d in line %d";
static const char s_only_d_columns_in[52] __attribute__((used, aligned(4))) = "only %d columns in line %d detected (expected %d)";
static const char s_no_column_definition_found[40] __attribute__((used, aligned(4))) = "no column-definition found at line %d";
static const char s_no_valid_index_after[60] __attribute__((used, aligned(4))) = "no valid index after column-keyword %s found (in line %d)";
static const char s_unable_to_read_in[32] __attribute__((used, aligned(4))) = "unable to read in write mode";
static const char s_unknown_column_name_s[24] __attribute__((used, aligned(4))) = "unknown column name %s";
static const char s_index_d_is_out[44] __attribute__((used, aligned(4))) = "index %d is out of range (valid range 1-%d)";
static const char s_c_s_0x_x[12] __attribute__((used, aligned(4))) = "%c%s 0x%X";
static const char s_unknown_character_encoding_s[32] __attribute__((used, aligned(4))) = "unknown character encoding %s";
static const char s_unknown_character_encoding_s2[40] __attribute__((used, aligned(4))) = "unknown character encoding %s (wide)";
static const char s_unable_to_write_the[24] __attribute__((used, aligned(4))) = "unable to write the BOM";
static const char s_underscore[4] __attribute__((used, aligned(4))) = "_";
static const char s_unable_to_write_header[52] __attribute__((used, aligned(4))) = "unable to write header information to data stream";
static const char s_s_d[8] __attribute__((used, aligned(4))) = "%s%d";
static const char s_c_s[8] __attribute__((used, aligned(4))) = "%c%s ";
static const char s_lbracket[4] __attribute__((used, aligned(4))) = "[";
static const char s_rbracket[4] __attribute__((used, aligned(4))) = "]";
static const char s_unable_to_write_in[32] __attribute__((used, aligned(4))) = "unable to write in read mode";
static const char s_missing_data_for_column[32] __attribute__((used, aligned(4))) = "missing data for column %d (%s)";
static const char s_column_d_s_is[28] __attribute__((used, aligned(4))) = "column %d (%s) is not set";
static const char s_unable_to_set_stream[32] __attribute__((used, aligned(4))) = "unable to set stream position";
static const char s_unable_to_set_stream2[44] __attribute__((used, aligned(4))) = "unable to set stream position in write mode";
static const char s_x_starrec_sampa[16] __attribute__((used, aligned(4))) = "x-StarRec-sampa";
static const char s_x_starrec_katakana[20] __attribute__((used, aligned(4))) = "x-StarRec-Katakana";
static const char s_x_starrec_enrichedkana[24] __attribute__((used, aligned(4))) = "x-StarRec-EnrichedKana";
static const char s_x_starrec_pseudosampa[24] __attribute__((used, aligned(4))) = "x-StarRec-PseudoSAMPA";
static const char s_sampa[8] __attribute__((used, aligned(4))) = "SAMPA";
static const char s_pseudosampa[12] __attribute__((used, aligned(4))) = "PseudoSAMPA";

static int FUN_00012958(struct SCF *h, char **pbuf, int *plen) __attribute__((noinline));
static int FUN_0001285c(struct SCF *h) __attribute__((noinline));
static int FUN_00012c10(struct SCF *h, const char *key, const char *value, char flag) __attribute__((noinline));
static int FUN_00012ac4(struct SCF *h, struct SCFCol *c, char **pbuf, int *plen) __attribute__((noinline));
static int FUN_000122f0(struct SCF *h) __attribute__((noinline));
static int FUN_000123c4(struct SCF *h, struct SCFCol *c, const char *s) __attribute__((noinline));
static int FUN_00012794(struct SCF *h, const char *s) __attribute__((noinline));
static int FUN_00012618(struct SCF *h, int idx, const char *name, int flags) __attribute__((noinline));

extern int scf_hash_put(void *t, const char *k, void *v) __asm__("FUN_00017368");

static int FUN_000122f0(struct SCF *h)
{
    int rc = 0;
    if (h->kind28 == 2) {
        if (h->e.cols == 0) {
            rc = 15;
            StarRec_PAL_strcpy(h->e.msg, s_missing_column_definition);
        } else {
            unsigned i;
            for (i = 0; i < h->e.cols; i++) {
                struct SCFCol *c = &h->e.tbl[i];
                if (c->name == 0) {
                    rc = 6;
                    StarRec_PAL_sprintf(h->e.msg, s_column_d_is_not, i + 1, h->line);
                    break;
                }
                scf_hash_put(h->e.p96, c->name, c);
            }
            if (rc == 0)
                h->kind28 = 3;
        }
    } else if (h->kind28 != 3) {
        rc = 3;
        StarRec_PAL_strcpy(h->e.msg, s_state_violation);
    }
    return rc;
}

static int FUN_000123c4(struct SCF *h, struct SCFCol *c, const char *s)
{
    int rc = 0;
    unsigned n;
    if (c->str != 0) {
        StarRec_PAL_sprintf(h->e.msg, s_column_s_is_already, c->name);
        rc = 14;
    } else {
        n = 0;
        if (StarRecUniConv_UTF8ToX(h->e.conv, s, 0, &n) != 0) {
            StarRec_PAL_sprintf(h->e.msg, s_data_are_not_in);
            rc = 17;
        } else {
            int quote = 0;
            unsigned len = StarRec_PAL_strlen(s);
            const unsigned char *p = (const unsigned char *)s;
            unsigned extra = 0;
            if (*p == ' ' || *p == '\t' || *p == '"' || *p == '\\' || (c->w4 == 1 && *p == '#')) {
                quote = 1;
                if (*p == '"' || *p == '\\')
                    extra = 1;
                p++;
            }
            if (*p != 0) {
                unsigned cnt = 0;
                while (*p != 0) {
                    switch (*p) {
                    case '"':
                    case '\\':
                        cnt++;
                        break;
                    default:
                        if (*p == (unsigned char)h->sep)
                            quote = 1;
                        break;
                    }
                    p++;
                }
                p--;
                if (*p == ' ' || *p == '\n')
                    quote = 1;
                if (quote == 1)
                    extra += cnt;
            }
            if (h->e.cap - h->e.e64 < len + extra + 3) {
                unsigned size = (h->e.e64 + len + extra + 128) / 4 * 4;
                char *q = internStarRec_PAL_realloc(h->e.e68, size);
                if (q != 0) {
                    unsigned i;
                    for (i = 0; i < h->e.cols; i++) {
                        if (h->e.tbl[i].str != 0)
                            h->e.tbl[i].str = q + (h->e.tbl[i].str - h->e.e68);
                    }
                    h->e.e68 = q;
                    h->e.cap = size;
                    h->e.e72 = size;
                    if (h->csize == 1)
                        h->e.e72 = size / 2;
                    else if (h->csize == 2)
                        h->e.e72 = size / 4;
                } else {
                    StarRec_PAL_strcpy(h->e.msg, s_not_enough_memory);
                    rc = 7;
                }
            }
            c->str = h->e.e68 + h->e.e64;
            if (quote == 1)
                h->e.e68[h->e.e64++] = '"';
            p = (const unsigned char *)s;
            while (*p != 0) {
                if (quote == 1) {
                    if (*p == '"' || *p == '\\')
                        h->e.e68[h->e.e64++] = '\\';
                }
                h->e.e68[h->e.e64++] = *p++;
            }
            if (quote == 1)
                h->e.e68[h->e.e64++] = '"';
            h->e.e68[h->e.e64++] = 0;
        }
    }
    return rc;
}

static int FUN_00012618(struct SCF *h, int idx, const char *name, int flags)
{
    int rc = 0;
    if ((unsigned)(idx - 1) > 31) {
        rc = 12;
        StarRec_PAL_sprintf(h->e.msg, s_column_index_d_out, idx, 32);
    } else {
        unsigned old = h->e.cols;
        if ((unsigned)idx > old) {
            unsigned add = (idx - old) * sizeof(struct SCFCol);
            h->e.cols = idx;
            h->e.tbl = internStarRec_PAL_realloc(h->e.tbl, idx * sizeof(struct SCFCol));
            if (h->e.tbl == 0) {
                rc = 7;
                StarRec_PAL_strcpy(h->e.msg, s_not_enough_memory);
            } else {
                StarRec_PAL_memset(h->e.tbl + old, 0, add);
            }
        }
        if (rc == 0) {
            int i;
            idx--;
            for (i = idx; i >= 0; i--) {
                if (h->e.tbl[i].name != 0 && StarRec_PAL_strcmp(h->e.tbl[i].name, name) == 0) {
                    rc = 13;
                    StarRec_PAL_sprintf(h->e.msg, s_column_name_s_is, name, i + 1);
                    break;
                }
            }
            if (h->e.tbl[idx].name != 0) {
                rc = 13;
                StarRec_PAL_sprintf(h->e.msg, s_column_d_s_in, idx + 1, name, h->line, h->e.tbl[idx].name, h->e.tbl[idx].w3);
            } else {
                h->e.tbl[idx].name = name;
                h->e.tbl[idx].w3 = h->line;
                h->e.tbl[idx].w4 = idx + 1;
                h->e.tbl[idx].w1 = flags;
            }
        }
    }
    return rc;
}

static int FUN_00012794(struct SCF *h, const char *s)
{
    int a, b, c;
    int r = 0;
    int rc;
    if (h->csize == 0) {
        r = StarRec_IoLinePut(h->io, s, &a);
        rc = 4;
        if (r == 0)
            rc = 0;
        h->line++;
    } else if (h->csize == 1) {
        r = StarRec_IoLinePutUTF16(h->io, s, &b);
        rc = 4;
        if (r == 0)
            rc = 0;
        h->line++;
    } else if (h->csize == 2) {
        r = StarRec_IoLinePutUTF32(h->io, s, &c);
        rc = 4;
        if (r == 0)
            rc = 0;
        h->line++;
    } else {
        rc = 9;
        StarRec_PAL_sprintf(h->e.msg, s_format_not_implemented);
    }
    if (r != 0 && rc != 9) {
        rc = 4;
        StarRec_PAL_sprintf(h->e.msg, s_unable_to_write_data, r);
    }
    return rc;
}

static int FUN_0001285c(struct SCF *h)
{
    int rc = 0;
    unsigned n;
    char *buf;
    if (StarRecUniConv_UTF8ToX(h->e.conv, h->e.wbuf, 0, &n) != 0) {
        StarRec_PAL_sprintf(h->e.msg, s_data_are_not_in);
        rc = 17;
    } else {
        if (n > h->e.cap) {
            buf = internStarRec_PAL_realloc(h->e.e68, n);
            if (buf == 0) {
                StarRec_PAL_strcpy(h->e.msg, s_not_enough_memory);
                rc = 7;
            }
            h->e.e68 = buf;
            h->e.cap = n;
        }
        if (rc == 0) {
            unsigned cap = h->e.cap;

            buf = h->e.e68;
            n = cap; 
            if (StarRecUniConv_UTF8ToX(h->e.conv, h->e.wbuf, &buf, &n) != 0) {
                StarRec_PAL_sprintf(h->e.msg, s_unable_to_convert_data);
                rc = 17;
            }
        }
    }
    if (rc == 0)
        rc = FUN_00012794(h, h->e.e68);
    return rc;
}

static int FUN_00012958(struct SCF *h, char **pbuf, int *plen)
{
    int rc = 0;
    if (pbuf == 0) {
        rc = 8;
        StarRec_PAL_sprintf(h->e.msg, s_no_access_to_memory);
    } else if (*plen > 0 && *pbuf == 0) {
        rc = 8;
        StarRec_PAL_sprintf(h->e.msg, s_no_access_to_memory);
    } else {
        int n = 0;
        switch ((unsigned)h->csize) {
        case 0: {
            char *p = h->e.e68;
            while (1) {
                if (*p == 0)
                    break;
                n++;
                p++;
            }
            n++;
            break;
        }
        case 1: {
            short *p = (short *)h->e.e68;
            while (1) {
                if (*p == 0)
                    break;
                n += 2;
                p++;
            }
            n++;
            break;
        }
        case 2: {
            int *p = (int *)h->e.e68;
            while (1) {
                if (*p == 0)
                    break;
                n += 4;
                p++;
            }
            n++;
            break;
        }
        }
        if (n != 0) {
            if (*plen > n)
                *plen = n;
            if (*plen > 0) {
                StarRec_PAL_memcpy(*pbuf, h->e.e68, *plen);
            } else if (*plen < 0) {
                *pbuf = h->e.e68;
            } else {
                char *p = internStarRec_PAL_malloc(n);
                *pbuf = p;
                if (p == 0) {
                    rc = 7;
                    StarRec_PAL_strcpy(h->e.msg, s_not_enough_memory);
                } else {
                    StarRec_PAL_memcpy(p, h->e.e68, *plen);
                }
            }
        } else {
            rc = 4;
            StarRec_PAL_sprintf(h->e.msg, s_no_org_data_available);
        }
    }
    if (rc == 0) {
        if (h->f32 != 0)
            rc = h->f32;
    }
    return rc;
}

static int FUN_00012ac4(struct SCF *h, struct SCFCol *c, char **pbuf, int *plen)
{
    int rc = 0;
    if (pbuf == 0) {
        rc = 8;
        StarRec_PAL_sprintf(h->e.msg, s_no_access_to_memory);
    } else if (*plen > 0 && *pbuf == 0) {
        rc = 8;
        StarRec_PAL_sprintf(h->e.msg, s_no_access_to_memory);
    } else {
        int n = 0;
        if (c->str != 0)
            n = StarRec_PAL_strlen(c->str);
        if (*plen > 0) {
            if (c->str != 0)
                StarRec_PAL_strncpy(*pbuf, c->str, *plen);
            else
                **pbuf = 0;
            if (n + 1 < *plen)
                *plen = n + 1;
        } else if (*plen < 0 || c->str == 0) {
            *pbuf = (char *)c->str;
            if (c->str != 0)
                *plen = n + 1;
            else
                *plen = 0;
        } else {
            char *p = internStarRec_PAL_malloc(n + 1);
            *pbuf = p;
            if (p == 0) {
                rc = 7;
                StarRec_PAL_strcpy(h->e.msg, s_not_enough_memory);
            } else {
                StarRec_PAL_strcpy(p, c->str);
                *plen = n + 1;
            }
        }
    }
    return rc;
}

extern struct SCFCol *scf_hash_get(void *tab, const char *key) __asm__("FUN_00017184");

struct SCFCol *FUN_00012be8(struct SCF *h, const char *name)
{
    return scf_hash_get(h->e.p96, name);
}

static int FUN_00012c10(struct SCF *h, const char *key, const char *value, char flag)
{
    __asm__ volatile ("");
    return 0;
}

extern void free_buf_a(void *p) __asm__("FUN_00017548");
extern void stringpool_free(void *p);

int StarRecSCF_Close(struct SCF *h)
{
    int rc = 0;
    if (h != 0) {
        internStarRec_PAL_free(h->f60);
        h->f60 = 0;
        internStarRec_PAL_free(h->e.wbuf);
        h->e.wbuf = 0;
        internStarRec_PAL_free(h->e.e68);
        h->e.e68 = 0;
        internStarRec_PAL_free(h->e.msg);
        h->e.msg = 0;
        internStarRec_PAL_free(h->e.tbl);
        h->e.tbl = 0;
        if (h->e.keys != 0) {
            internStarRec_PAL_free(h->e.keys);
            h->e.keys = 0;
        }
        if (h->e.keys2 != 0) {
            internStarRec_PAL_free(h->e.keys2);
            h->e.keys2 = 0;
        }
        free_buf_a(h->e.w92);
        free_buf_a(h->e.p96);
        stringpool_free(h->e.spool);
        StarRecUniConv_Deinit(&h->e.conv);
        internStarRec_PAL_free(h);
    } else {
        rc = 2;
    }
    return rc;
}

PARK(FUN_00012e2c);

extern int scf_open_core(void *a, int b, int c, int d, int e, int f) __asm__("FUN_00012e2c");
extern int StarRecUniConv_SetFlag(int h, int f);

int StarRecSCF_Open(void *a, int b, int c)
{
    return scf_open_core(a, b, c, 0, 0, 0);
}

int StarRecSCF_OpenWithErrorMessage(struct SCF **a, int b, int c, int d, int e, int f)
{
    int rc = scf_open_core(a, b, c, e, f, 0);

    if (rc == 0) {
        if ((d & 1) != 0) {
            if (a != 0) {
                struct SCF *s = *a;
                int h = s->e.conv;
                if (h != 0) {
                    if (StarRecUniConv_SetFlag(h, 1) != 0)
                        rc = 4;
                }
            }
        }
    }
    return rc;
}

int StarRecSCF_OpenEx(void *a, int b, int c, int d)
{
    return StarRecSCF_OpenWithErrorMessage(a, b, c, d, 0, 0);
}

int StarRecSCF_OpenWithErrorMessage2(struct SCF **a, int b, int c, int d, int e, int f, int g)
{
    int rc = scf_open_core(a, b, c, e, f, g);

    if (rc == 0) {
        if ((d & 1) != 0) {
            if (a != 0) {
                struct SCF *s = *a;
                int h = s->e.conv;
                if (h != 0) {
                    if (StarRecUniConv_SetFlag(h, 1) != 0)
                        rc = 4;
                }
            }
        }
    }
    return rc;
}

int StarRecSCF_RegisterKey(struct SCF *h, const char *key)
{
    int rc = 2;
    if (h != 0) {
        if (h->kind28 != 2) {
            rc = 3;
            StarRec_PAL_strcpy(h->e.msg, s_state_violation);
        } else if (StarRec_PAL_strcmp(key, s_star) == 0) {
            h->e.star = 1;
            rc = 0;
        } else {
            if (scf_hash_get(h->e.w92, key) != 0)
                rc = 11;
            else
                rc = FUN_00012c10(h, key, s_empty, 0);
        }
    }
    return rc;
}

extern char *scf_hash_value(void *tab, const char *key) __asm__("FUN_00017184");

int StarRecSCF_GetKeyInfo(struct SCF *h, const char *key, char **a, int *b)
{
    int rc = 0;
    if (h == 0) {
        rc = 2;
    } else if (a == 0) {
        rc = 8;
        StarRec_PAL_sprintf(h->e.msg, s_no_access_to_memory);
    } else if (*b > 0 && *a == 0) {
        rc = 8;
        StarRec_PAL_sprintf(h->e.msg, s_no_access_to_memory);
    } else {
        char *s = scf_hash_value(h->e.w92, key);
        if (s == 0) {
            if (*b > 0)
                StarRec_PAL_strcpy(*a, s_empty);
            else
                *a = 0;
            *b = 0;
            rc = 10;
            StarRec_PAL_sprintf(h->e.msg, s_unknown_key_s, key);
        } else if (*b > 0) {
            StarRec_PAL_strncpy(*a, s, *b);
            *b = StarRec_PAL_strlen(s);
        } else if (*b < 0) {
            *a = s;
            *b = StarRec_PAL_strlen(s);
        } else {
            char *p = internStarRec_PAL_malloc(StarRec_PAL_strlen(s) + 1);
            *a = p;
            if (p == 0) {
                rc = 7;
                StarRec_PAL_strcpy(h->e.msg, s_not_enough_memory);
            } else {
                StarRec_PAL_strcpy(p, s);
                *b = StarRec_PAL_strlen(s);
            }
        }
    }
    return rc;
}

int StarRecSCF_SetKeyInfo(struct SCF *h, const char *key, const char *value)
{
    int rc = 2;
    char *buf;
    int b;
    if (h != 0) {
        if (h->kind8 == 4) {
            unsigned n = StarRec_PAL_strlen(key) + StarRec_PAL_strlen(value) + 4;
            rc = 0;
            if (n > h->e.wcap) {
                buf = internStarRec_PAL_realloc(h->e.wbuf, n);
                if (buf == 0) {
                    StarRec_PAL_strcpy(h->e.msg, s_not_enough_memory);
                    rc = 7;
                } else {
                    h->e.wbuf = buf;
                    h->e.wcap = n;
                }
            }
            if (rc == 0) {
                StarRec_PAL_sprintf(h->e.wbuf, s_c_s_s, '#', key, value);
                FUN_0001285c(h);
            }
            rc = FUN_00012c10(h, key, value, 0);
        } else {
            b = -1;
            rc = StarRecSCF_GetKeyInfo(h, key, &buf, &b);
            if (rc == 0)
                rc = FUN_00012c10(h, key, value, 0);
        }
    }
    return rc;
}

int StarRecSCF_CheckNextLine(struct SCF *h)
{
    return 0;
}

int StarRecSCF_GetColumnDataByName(struct SCF *h, const char *name, char **a, int *b)
{
    int rc = 2;
    if (h != 0) {
        if (h->kind8 == 1) {
            if (h->kind28 != 3) {
                rc = 3;
                StarRec_PAL_strcpy(h->e.msg, s_state_violation);
            } else {
                struct SCFCol *c = FUN_00012be8(h, name);
                if (c != 0) {
                    rc = FUN_00012ac4(h, c, a, b);
                } else {
                    rc = 10;
                    StarRec_PAL_sprintf(h->e.msg, s_unknown_column_name_s, name);
                }
            }
        } else {
            rc = 3;
            StarRec_PAL_strcpy(h->e.msg, s_unable_to_read_in);
        }
    }
    return rc;
}

int StarRecSCF_GetColumnDataByIndex(struct SCF *h, unsigned idx, char **a, int *b)
{
    int rc = 2;
    if (h != 0) {
        if (h->kind8 == 1) {
            if (h->kind28 != 3) {
                rc = 3;
                StarRec_PAL_strcpy(h->e.msg, s_state_violation);
            } else if (idx == 0 || idx > h->e.cols) {
                rc = 12;
                StarRec_PAL_sprintf(h->e.msg, s_index_d_is_out, idx, h->e.cols);
            } else {
                rc = FUN_00012ac4(h, &h->e.tbl[idx - 1], a, b);
            }
        } else {
            rc = 3;
            StarRec_PAL_strcpy(h->e.msg, s_unable_to_read_in);
        }
    }
    return rc;
}

int StarRecSCF_GetOrgDataLine(struct SCF *h, char **out, int *len)
{
    int rc = 2;
    if (h != 0) {
        if (h->kind8 == 1) {
            rc = FUN_00012958(h, out, len);
        } else {
            rc = 3;
            StarRec_PAL_strcpy(h->e.msg, s_unable_to_read_in);
        }
    }
    return rc;
}

int StarRecSCF_GetNextOrgDataLine(struct SCF *h, char **out, int *len)
{
    int rc = 2;
    if (h != 0) {
        if (h->kind8 == 1) {
            rc = StarRecSCF_CheckNextLine(h);
            if (rc == 0)
                rc = FUN_00012958(h, out, len);
        } else {
            rc = 3;
            StarRec_PAL_strcpy(h->e.msg, s_unable_to_read_in);
        }
    }
    return rc;
}

const char *StarRecSCF_GetErrorMessage(struct SCF *h)
{
    const char *m = 0;
    if (h != 0)
        m = h->e.msg;
    return m;
}

int StarRecSCF_GetColumnCnt(struct SCF *h, int *out)
{
    int rc = 2;
    if (h != 0) {
        if (h->kind28 != 3) {
            rc = 3;
            StarRec_PAL_strcpy(h->e.msg, s_state_violation);
        } else {
            rc = 0;
            *out = h->e.cols;
        }
    }
    return rc;
}

int StarRecSCF_GetSeparator(struct SCF *h, char *out)
{
    int rc = 2;
    if (h != 0) {
        rc = 0;
        *out = h->sep;
    }
    return rc;
}

int StarRecSCF_SetSeparator(struct SCF *h, unsigned char sep)
{
    int rc = 2;
    if (h != 0) {
        h->sep = sep;
        rc = 0;
        if (h->kind8 == 4) {
            StarRec_PAL_sprintf(h->e.wbuf, s_c_s_0x_x, '#', s_separator, sep);
            rc = FUN_0001285c(h);
        }
    }
    return rc;
}

int StarRecSCF_GetState(struct SCF *h, int *a, int *b)
{
    int rc = 2;
    if (h != 0) {
        *a = h->f20;
        rc = 0;
        *b = h->line;
    }
    return rc;
}

int StarRecSCF_GetHeaderInformation(struct SCF *h, int *a, int *b, int *c, int *d, int *e, int *f)
{
    int rc = 2;
    if (h != 0) {
        if ((unsigned)(h->kind28 - 2) > 1) {
            rc = 3;
            StarRec_PAL_strcpy(h->e.msg, s_state_violation);
        } else {
            int t;
            rc = 0;
            *a = h->h36;
            t = h->h48;
            *b = h->h40;
            *c = h->h44;
            *d = t;
            *e = h->h52;
            *f = h->h56;
        }
    }
    return rc;
}

int StarRecSCF_SetHeaderInformation(struct SCF *h, int a, int b, int c, const char *enc, const char *d, const char *e)
{
    int rc = 2;
    unsigned short w;
    if (h != 0) {
        if (h->kind28 != 1) {
            rc = 3;
            StarRec_PAL_strcpy(h->e.msg, s_state_violation);
        } else {
            unsigned len = StarRec_PAL_strlen(d) + StarRec_PAL_strlen(e) + 3;
            int st = StarRecUniConv_Init(&h->e.conv, enc, h->f60, 0, h->e.e4);
            if (st != 0) {
                if (st == 0x510) {
                    rc = 7;
                    StarRec_PAL_strcpy(h->e.msg, s_not_enough_memory);
                } else {
                    rc = 16;
                    StarRec_PAL_sprintf(h->e.msg, s_unknown_character_encoding_s, enc);
                }
            } else if (StarRecUniConv_CharsetWidth(h->e.conv, &w) == 0) {
                int r = 0;

                rc = 0;                switch (w) {
                case 1:
                    r = StarRec_IoFormatSetCharSize(h->io, 0);
                    h->csize = 0;
                    break;
                case 2:
                    StarRec_IoFormatSetCharSize(h->io, 1);
                    r = StarRec_IoFormatWriteBOM(h->io, 1);
                    h->csize = 1;
                    break;
                case 4:
                    StarRec_IoFormatSetCharSize(h->io, 2);
                    r = StarRec_IoFormatWriteBOM(h->io, 1);
                    h->csize = 2;
                    break;
                default:
                    rc = 16;
                    StarRec_PAL_sprintf(h->e.msg, s_unknown_character_encoding_s2, enc);
                    break;
                }
                if (r != 0) {
                    rc = 4;
                    StarRec_PAL_strcpy(h->e.msg, s_unable_to_write_the);
                }
                if (rc == 0) {
                    char *buf = internStarRec_PAL_malloc(len);
                    if (buf == 0) {
                        rc = 7;
                        StarRec_PAL_strcpy(h->e.msg, s_not_enough_memory);
                    } else {
                        *buf = 0;
                        if (d != 0 && *d != 0) {
                            StarRec_PAL_strcpy(buf, d);
                            if (e != 0 && *e != 0) {
                                StarRec_PAL_strcat(buf, s_underscore);
                                StarRec_PAL_strcat(buf, e);
                            }
                        }
                        r = StarRec_IoHeaderSet(h->io, a, b, c, enc, buf);
                        internStarRec_PAL_free(buf);
                        if (r == 0) {
                            rc = 0;
                            h->kind28 = 2;
                        } else {
                            rc = 4;
                            StarRec_PAL_strcpy(h->e.msg, s_unable_to_write_header);
                        }
                    }
                } else {
                    rc = 16;
                    StarRec_PAL_sprintf(h->e.msg, s_unknown_character_encoding_s, enc);
                    StarRecUniConv_Deinit(&h->e.conv);
                }
            }
        }
    }
    return rc;
}

int StarRecSCF_SetColumnDefinition(struct SCF *h, int idx, const char *value, int flags)
{
    int rc = 2;
    if (h != 0) {
        if (h->kind28 != 2) {
            rc = 3;
            StarRec_PAL_strcpy(h->e.msg, s_state_violation);
        } else {
            char *key = internStarRec_PAL_malloc(StarRec_PAL_strlen(s_column) + 12);
            if (key == 0) {
                rc = 7;
                StarRec_PAL_strcpy(h->e.msg, s_not_enough_memory);
            } else {
                StarRec_PAL_sprintf(key, s_s_d, s_column, idx);
                rc = FUN_00012c10(h, key, value, 1);
                if (rc == 0) {
                    void *s = scf_hash_get(h->e.w92, key);
                    if (s != 0)
                        rc = FUN_00012618(h, idx, s, flags);
                    else
                        rc = 4;
                    if (rc == 0 && h->kind8 == 4) {
                        int b;
                        StarRec_PAL_sprintf(h->e.wbuf, s_c_s, '#', key);
                        b = flags & 1;
                        if (b != 0)
                            StarRec_PAL_strcat(h->e.wbuf, s_lbracket);
                        StarRec_PAL_strcat(h->e.wbuf, value);
                        if (b != 0)
                            StarRec_PAL_strcat(h->e.wbuf, s_rbracket);
                        rc = FUN_0001285c(h);
                    }
                }
                internStarRec_PAL_free(key);
            }
        }
    }
    return rc;
}

int StarRecSCF_GetColumnDefinitionByIndex(struct SCF *h, unsigned idx, void *a, int *b, int *out)
{
    int rc = 2;
    if (h != 0) {
        if (idx == 0 || idx > h->e.cols) {
            rc = 12;
            StarRec_PAL_sprintf(h->e.msg, s_index_d_is_out, idx, h->e.cols);
        } else {
            char key[12];
            StarRec_PAL_sprintf(key, s_s_d, s_column, idx);
            rc = StarRecSCF_GetKeyInfo(h, key, a, b);
            if (rc == 0)
                *out = h->e.tbl[idx - 1].w1;
        }
    }
    return rc;
}

int StarRecSCF_GetColumnDefinitionByName(struct SCF *h, const char *name, int *a, int *b)
{
    int rc = 2;
    if (h != 0) {
        struct SCFCol *c = FUN_00012be8(h, name);
        if (c == 0) {
            rc = 10;
            StarRec_PAL_sprintf(h->e.msg, s_unknown_column_name_s, name);
        } else {
            rc = 0;
            *a = c->w4;
            *b = c->w1;
        }
    }
    return rc;
}

int StarRecSCF_WriteOrgDataLine(struct SCF *h, const char *line)
{
    int rc = 2;
    unsigned x;
    if (h != 0) {
        if (h->kind8 == 4) {
            x = 0;
            if (StarRecUniConv_UTF8ToX(h->e.conv, line, 0, &x) != 0) {
                StarRec_PAL_sprintf(h->e.msg, s_data_are_not_in);
                rc = 17;
            } else {
                rc = FUN_00012794(h, line);
            }
        } else {
            rc = 3;
            StarRec_PAL_strcpy(h->e.msg, s_unable_to_write_in);
        }
    }
    return rc;
}

static inline int scf_check_line(struct SCF *h)
{
    int err = 0;
    unsigned i;
    for (i = 0; i < h->e.cols; i++) {
        struct SCFCol *c = &h->e.tbl[i];
        if (c->str == 0) {
            err = 6;
            StarRec_PAL_sprintf(h->e.msg, s_column_d_s_is, i + 1, c->name);
            break;
        }
        if ((*(unsigned char *)c->str == 0 || *(unsigned char *)c->str == *(unsigned char *)&h->sep) && ((c->w1 ^ 1) & 1)) {
            err = 6;
            StarRec_PAL_sprintf(h->e.msg, s_missing_data_for_column, i + 1, c->name);
            break;
        }
    }
    return err;
}

int StarRecSCF_WriteDataLine(struct SCF *h)
{
    int rc = 2;
    char sep[2];
    if (h != 0) {
        if (h->kind8 == 4) {
            unsigned j;

            rc = scf_check_line(h);
            if (rc == 0) {
                unsigned len;
                unsigned n = 0;
                *h->e.wbuf = 0;
                sep[0] = h->sep;
                sep[1] = 0;
                for (j = 0; j < h->e.cols; j++) {
                    len = StarRec_PAL_strlen(h->e.tbl[j].str);
                    if (n + len + 2 >= h->e.wcap) {
                        h->e.wcap = (n + len + 2) * 12 / 10;
                        h->e.wbuf = internStarRec_PAL_realloc(h->e.wbuf, h->e.wcap);
                        if (h->e.wbuf == 0) {
                            h->e.wcap = 0;
                            rc = 7;
                        }
                    }
                    if (rc == 0) {
                        StarRec_PAL_strcat(h->e.wbuf, h->e.tbl[j].str);
                        n += len;
                        if (j < h->e.cols - 1) {
                            StarRec_PAL_strcat(h->e.wbuf, sep);
                            n++;
                        }
                    }
                }
                if (rc == 0)
                    rc = FUN_0001285c(h);
            }
            for (j = 0; j < h->e.cols; j++)
                h->e.tbl[j].str = 0;
            h->e.e64 = 0;
        } else {
            rc = 3;
            StarRec_PAL_strcpy(h->e.msg, s_unable_to_write_in);
        }
    }
    return rc;
}

int StarRecSCF_SetColumnDataByIndex(struct SCF *h, unsigned idx, const char *s)
{
    int rc = 2;
    if (h != 0) {
        if (h->kind8 == 4) {
            rc = FUN_000122f0(h);
            if (rc == 0) {
                if (idx == 0 || idx > h->e.cols) {
                    rc = 12;
                    StarRec_PAL_sprintf(h->e.msg, s_index_d_is_out, idx, h->e.cols);
                } else {
                    rc = FUN_000123c4(h, &h->e.tbl[idx - 1], s);
                }
            }
        } else {
            rc = 3;
            StarRec_PAL_strcpy(h->e.msg, s_unable_to_write_in);
        }
    }
    return rc;
}

int StarRecSCF_SetColumnDataByName(struct SCF *h, const char *name, const char *s)
{
    int rc = 2;
    if (h != 0) {
        if (h->kind8 == 4) {
            rc = FUN_000122f0(h);
            if (rc == 0) {
                struct SCFCol *c = FUN_00012be8(h, name);
                if (c != 0) {
                    rc = FUN_000123c4(h, c, s);
                } else {
                    rc = 10;
                    StarRec_PAL_sprintf(h->e.msg, s_unknown_column_name_s, name);
                }
            }
        } else {
            rc = 3;
            StarRec_PAL_strcpy(h->e.msg, s_unable_to_write_in);
        }
    }
    return rc;
}

int StarRecSCF_GetStreamPos(struct SCF *h, int *out)
{
    int rc = 2;
    if (h != 0) {
        rc = 0;
        *out = h->pos;
    }
    return rc;
}

extern int StarRec_IoSeek(int io, int pos, int whence);

int StarRecSCF_SetStreamPos(struct SCF *h, int pos)
{
    int rc = 2;
    if (h != 0) {
        if (h->kind8 == 1) {
            if (StarRec_IoSeek(h->io, pos, 0) == 0) {
                h->pos = pos;
                rc = 0;
            } else {
                rc = 4;
                StarRec_PAL_strcpy(h->e.msg, s_unable_to_set_stream);
            }
        } else {
            rc = 3;
            StarRec_PAL_strcpy(h->e.msg, s_unable_to_set_stream2);
        }
    }
    return rc;
}

int StarRecSCF_GetAllKeys(struct SCF *h, char ***a, int *b)
{
    int rc = 2;
    if (h != 0) {
        int k0 = h->e.keys;
        int k1 = h->e.nkeys;
        rc = 0;
        *a = k0;
        *b = k1;
    }
    return rc;
}

const char *scf_charset_name(unsigned char c) __asm__("FUN_00014e78");

const char *scf_charset_name(unsigned char c)
{
    switch (c) {
    case 10:
        return s_x_starrec_sampa;
    case 11:
        return s_x_starrec_katakana;
    case 12:
        return s_x_starrec_enrichedkana;
    case 13:
        return s_x_starrec_pseudosampa;
    }
    return 0;
}

int scf_charset_id(const char *name) __asm__("FUN_00014ed4");

int scf_charset_id(const char *name)
{
    if (StarRec_PAL_strcmp(name, s_sampa) == 0)
        return 10;
    if (StarRec_PAL_strcmp(name, s_x_starrec_sampa) == 0)
        return 10;
    if (StarRec_PAL_strcmp(name, s_x_starrec_katakana) == 0)
        return 11;
    if (StarRec_PAL_strcmp(name, s_x_starrec_enrichedkana) == 0)
        return 12;
    if (StarRec_PAL_strcmp(name, s_pseudosampa) == 0)
        return 13;
    if (StarRec_PAL_strcmp(name, s_x_starrec_pseudosampa) == 0)
        return 13;
    return 0;
}
