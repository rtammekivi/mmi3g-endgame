#include "scf.h"

#define PARK(n) void n(void) {}

static const char scf_str[] __attribute__((used)) =
    "missing column definition\0\0\0"
    "column %d is not defined at line %d\0"
    "state violation\0"
    "column %s is already set\0\0\0\0"
    "data are not in the specified character set\0"
    "not enough memory\0\0\0"
    "column index %d out of valid range (1..%d)\0\0"
    "column name %s is already used for column %d\0\0\0\0"
    "column %d (%s) in line %d is already defined to %s at line %d\0\0\0"
    "format not implemented\0\0"
    "unable to write data line (%d)\0\0"
    "unable to convert data for specified character set\0\0"
    "no access to memory\0"
    "no org data available\0\0\0"
    "I'm not able to store the value %s to key %s\0\0\0\0"
    "invalid IO-Handle\0\0\0"
    "unable to get open-mode from file\0\0\0"
    "unable to get character size from file\0\0"
    "invalid open-mode detected\0\0"
    "invalid charset (\0\0\0"
    ") specified\0"
    "invalid header definition in file found\0"
    "*\0\0\0\0\0\0\0"
    "unknown key %s\0\0"
    "%c%s %s\0"
    "end of datastream at line %d\0\0\0\0"
    "error while reading next line (in line %d)\0\0"
    "%d. character is not in the specified character set in line %d\0\0"
    "Separator\0\0\0"
    "0x\0\0"
    "%s is no valid hex-number in line %d\0\0\0\0"
    "Column\0\0"
    "syntaxerror in column %d detected in line %d (character after quotation mark detected)\0\0"
    "more then %d columns detected in line %d\0\0\0\0"
    "no data in column %d available in line %d\0\0\0"
    "invalid escape sequence %c%c detected in column %d ,line %d\0"
    "illegal character detected after column %d in line %d\0\0\0"
    "missing closing quotation mark in column %d in line %d\0\0"
    "only %d columns in line %d detected (expected %d)\0\0\0"
    "no column-definition found at line %d\0\0\0"
    "no valid index after column-keyword %s found (in line %d)\0\0\0"
    "unable to read in write mode\0\0\0\0"
    "unknown column name %s\0\0"
    "index %d is out of range (valid range 1-%d)\0"
    "%c%s 0x%X\0\0\0"
    "unknown character encoding %s\0\0\0"
    "unknown character encoding %s (wide)\0\0\0\0"
    "unable to write the BOM\0"
    "_\0\0\0"
    "unable to write header information to data stream\0\0\0"
    "%s%d\0\0\0\0"
    "%c%s \0\0\0"
    "[\0\0\0"
    "]\0\0\0"
    "unable to write in read mode\0\0\0\0"
    "missing data for column %d (%s)\0"
    "column %d (%s) is not set\0\0\0"
    "unable to set stream position\0\0\0"
    "unable to set stream position in write mode";

#define S(o) (scf_str + (o))

PARK(FUN_000122f0);

PARK(FUN_000123c4);

PARK(FUN_00012618);

PARK(FUN_00012794);

PARK(FUN_0001285c);

PARK(FUN_00012958);

PARK(FUN_00012ac4);

extern int scf_free_p96(void *p) __asm__("FUN_00017184");

int FUN_00012be8(struct SCF *h)
{
    return scf_free_p96(h->p96);
}

PARK(FUN_00012c10);

PARK(StarRecSCF_Close);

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
                int h = s->conv;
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
                int h = s->conv;
                if (h != 0) {
                    if (StarRecUniConv_SetFlag(h, 1) != 0)
                        rc = 4;
                }
            }
        }
    }
    return rc;
}

PARK(StarRecSCF_RegisterKey);

PARK(StarRecSCF_GetKeyInfo);

PARK(StarRecSCF_SetKeyInfo);

PARK(StarRecSCF_CheckNextLine);

PARK(StarRecSCF_GetColumnDataByName);

PARK(StarRecSCF_GetColumnDataByIndex);

PARK(StarRecSCF_GetOrgDataLine);

PARK(StarRecSCF_GetNextOrgDataLine);

const char *StarRecSCF_GetErrorMessage(struct SCF *h)
{
    const char *m = 0;
    if (h != 0)
        m = h->msg;
    return m;
}

PARK(StarRecSCF_GetColumnCnt);

int StarRecSCF_GetSeparator(struct SCF *h, char *out)
{
    int rc = 2;
    if (h != 0) {
        rc = 0;
        *out = h->sep;
    }
    return rc;
}

PARK(StarRecSCF_SetSeparator);

int StarRecSCF_GetState(struct SCF *h, int *a, int *b)
{
    int rc = 2;
    if (h != 0) {
        *a = h->f20;
        rc = 0;
        *b = h->f16;
    }
    return rc;
}

PARK(StarRecSCF_GetHeaderInformation);

PARK(StarRecSCF_SetHeaderInformation);

PARK(StarRecSCF_SetColumnDefinition);

PARK(StarRecSCF_GetColumnDefinitionByIndex);

PARK(StarRecSCF_GetColumnDefinitionByName);

PARK(StarRecSCF_WriteOrgDataLine);

PARK(StarRecSCF_WriteDataLine);

PARK(StarRecSCF_SetColumnDataByIndex);

PARK(StarRecSCF_SetColumnDataByName);

int StarRecSCF_GetStreamPos(struct SCF *h, int *out)
{
    int rc = 2;
    if (h != 0) {
        rc = 0;
        *out = h->pos;
    }
    return rc;
}

PARK(StarRecSCF_SetStreamPos);

int StarRecSCF_GetAllKeys(struct SCF *h, int *a, int *b)
{
    int rc = 2;
    if (h != 0) {
        int k0 = h->k20;
        int k1 = h->k24;
        rc = 0;
        *a = k0;
        *b = k1;
    }
    return rc;
}
