#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "img.h"

__SRCVERSION("$IQ: cfgfile.c,v 1.6 $");

static char *trim(char *s)
{
    char *e;

    for (; *s; s++)
        if (!isspace(*s))
            break;
    for (e = s + strlen(s) - 1; e >= s; *e-- = '\0')
        if (!isspace(*e))
            break;
    return s;
}

static char *fgetline(FILE *fp, char *buf, int size)
{
    char *p;

    while (fgets(buf, size, fp) != NULL) {
        if (*(p = trim(buf)) != '\0')
            return p;
    }
    return NULL;
}

static int cfg_read_line(FILE *fp, char *buf, int size, char **name, char **value)
{
    char *p, *q;

    while ((p = fgetline(fp, buf, size)) != NULL) {
        if (*p == '[') {
            *value = NULL;
            p++;
            if ((q = strrchr(p, ']')) != NULL)
                *q = '\0';
        } else if ((q = strchr(p, '=')) != NULL) {
            *q = '\0';
            *value = trim(q + 1);
        } else {
            continue;
        }
        *name = trim(p);
        break;
    }
    return p != NULL ? 0 : -1;
}

int img_cfg_read(img_lib_t ilib, const char *cfgfile)
{
    FILE *fp;
    char buf[1024], ext[128], mime[32], dll[256];
    char *name, *value;
    int r, rc = 0;

    if ((fp = fopen(cfgfile, "r")) != NULL) {
        ext[sizeof ext - 1] = '\0';
        mime[sizeof mime - 1] = '\0';
        dll[sizeof dll - 1] = '\0';
        r = cfg_read_line(fp, buf, sizeof buf, &name, &value);
        while (r == 0) {
            if (name == NULL || value != NULL)
                continue;
            strncpy(dll, name, sizeof dll - 1);
            ext[0] = '\0';
            mime[0] = '\0';
            while ((r = cfg_read_line(fp, buf, sizeof buf, &name, &value)) == 0 && name != NULL && value != NULL) {
                if (strcmp(name, "mime") == 0)
                    strncpy(mime, value, sizeof mime - 1);
                else if (strcmp(name, "ext") == 0)
                    strncpy(ext, value, sizeof ext - 1);
            }
            if (img_codec_register_dll(ilib, dll, ext[0] ? ext : NULL, mime[0] ? mime : NULL) == 0) {
                rc = 6;
                break;
            }
        }
        fclose(fp);
    } else {
        rc = 7;
    }
    return rc;
}
