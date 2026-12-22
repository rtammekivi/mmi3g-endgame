#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "lvm.h"
#include "lvm_util.h"
#include "md5.h"

int lvm_delay(int msec)
{
    struct timespec ts;

    ts.tv_sec = msec / 1000;
    ts.tv_nsec = msec % 1000 * 1000000;
    nanosleep(&ts, NULL);
    return 0;
}

void lvm_log_enter(const char *func, int line)
{
    unsigned int now = lvm_time_ms();

    printf("[%09ld.%03ld] %s:(%d) ", now / 1000, now % 1000, func, line);
}

void lvm_strip(char *s)
{
    int strip = 1;
    char *p = s;

    if (s != NULL) {
        while (*p != '\0') {
            *s = *p;
            if (*p == '"')
                strip ^= 1;
            if (!strip && *p == '#')
                break;
            if (*p > 31 && (*p != ' ' || !strip) && *p != '\n' && *p != '\r')
                s++;
            p++;
        }
        *s = '\0';
    }
}

void lvm_strip_quotes(char *s)
{
    char *d = s;
    int strip = 1;

    if (s != NULL) {
        while (*s != '\0') {
            *d = *s;
            if (*s > 31 && (*s != ' ' || !strip) && *s != '\n' && *s != '\r' && *s != '"')
                d++;
            s++;
        }
        *d = '\0';
    }
}

int lvm_make_id(const char *text, unsigned long id, char *out, int size)
{
    md5_byte_t digest[17];
    char hex[0x100];
    md5_state_t state;
    char digits[3];
    int i;

    memset(hex, 0, sizeof(hex));
    if (text == NULL || out == NULL)
        return -1;
    i = strlen(text);
    md5_init(&state);
    md5_append(&state, (const md5_byte_t *)text, i);
    md5_finish(&state, digest);
    for (i = 0; i < 16; i++) {
        sprintf(digits, "%02x", digest[i]);
        strcat(hex, digits);
    }
    return snprintf(out, size - 1, "%s!0x%08lX", hex, id);
}

int lvm_has_parent_ref(const char *path)
{
    if (path == NULL)
        return -1;
    return strstr(path, "..") != NULL ? -1 : 0;
}

void lvm_strip_newlines(char *s)
{
    int len;
    int i;
    int j = 0;

    if (s != NULL) {
        len = strlen(s);
        for (i = 0; i < len; i++) {
            if (s[i] != '\r' && s[i] != '\n')
                { s[j] = s[i]; j++; }
        }
        s[j] = '\0';
    }
}

void lvm_strip_path_newlines(char *s)
{
    lvm_strip_newlines(s);
}

char *lvm_join_path(const char *dir, const char *name)
{
    char *ret = NULL;
    int slash;
    int len;

    if (dir != NULL && name != NULL) {
        slash = 0;
        len = strlen(dir);
        if (len > 1 && (dir[len - 1] != '/' && dir[len - 1] != '\\') && *name != '\\') {
            len++;
            slash = 1;
        }
        len += strlen(name);
        ret = malloc(len + 1);
        if (ret != NULL) {
            strcpy(ret, dir);
            if (slash)
                strcat(ret, "/");
            strcat(ret, name);
        }
        lvm_strip_newlines(ret);
    }
    return ret;
}

int lvm_has_suffix(const char *s, const char *suffix)
{
    int len;
    int suffix_len;

    if (suffix == NULL || s == NULL)
        return 0;
    suffix_len = strlen(suffix);
    len = strlen(s);
    if (suffix_len < len && memcmp(s + (len - suffix_len), suffix, suffix_len) == 0)
        return -1;
    return 0;
}
