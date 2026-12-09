#include <dlfcn.h>
#include <stdlib.h>
#include <string.h>
#include "img.h"

__SRCVERSION("$IQ: codec.c,v 1.7 $");

static struct codec *codec_create_and_link(img_lib_t ilib, const char *exts, const char *mimes)
{
    struct codec *c;
    size_t n;
    char *p;

    if ((c = calloc(1, sizeof *c)) != NULL) {
        if (exts != NULL && (n = strlen(exts)) != 0) {
            n++;
            if ((c->exts = malloc(n + 1)) == NULL)
                goto fail;
            memcpy(c->exts, exts, n);
            c->exts[n] = '\0';
            for (p = c->exts; n != 0; p++, n--)
                if (*p == ':')
                    *p = '\0';
        }
        if (mimes != NULL && (n = strlen(mimes)) != 0) {
            n++;
            if ((c->mimes = malloc(n + 1)) == NULL)
                goto fail_mimes;
            memcpy(c->mimes, mimes, n);
            c->mimes[n] = '\0';
            for (p = c->mimes; n != 0; p++, n--)
                if (*p == ':')
                    *p = '\0';
        }
        if (0) {
        fail_mimes:
            if (c->exts != NULL)
                free(c->exts);
        fail:
            free(c);
            return NULL;
        }
        c->next = ilib->codecs;
        ilib->codecs = c;
    }
    return c;
}

img_codec_t img_codec_register(img_lib_t ilib, int (*getfuncs)(struct codec_funcs *funcs, size_t size),
                               const char *exts, const char *mimes)
{
    struct codec *c;

    if ((c = codec_create_and_link(ilib, exts, mimes)) != NULL && getfuncs(&c->funcs, sizeof c->funcs) != 0) {
        img_codec_deregister(ilib, c);
        return 0;
    }
    return c;
}

img_codec_t img_codec_register_dll(img_lib_t ilib, const char *dll, const char *exts, const char *mimes)
{
    char *path;
    struct codec *c;

    if ((path = strdup(dll)) != NULL) {
        if ((c = codec_create_and_link(ilib, exts, mimes)) != NULL) {
            c->dll = path;
            return c;
        }
        free(path);
    }
    return 0;
}

void img_codec_deregister(img_lib_t ilib, img_codec_t c)
{
    struct codec *p;

    if (c == ilib->codecs) {
        ilib->codecs = c->next;
    } else {
        for (p = ilib->codecs; p != NULL && p->next != c; p = p->next)
            ;
        if (p != NULL)
            p->next = c->next;
    }
    codec_release(c);
}

size_t img_codec_list_byext(img_lib_t ilib, const char *path, img_codec_t *codecs, size_t ncodecs)
{
    size_t count = 0;
    const char *e;
    struct codec *c;

    if ((path = strrchr(path, '.')) != NULL && *++path != '\0') {
        for (c = ilib->codecs; c != NULL; c = c->next) {
            if (c->exts == NULL)
                continue;
            for (e = c->exts; *e != '\0'; e += strlen(e) + 1) {
                if (stricmp(e, path) == 0) {
                    if (ncodecs != 0) {
                        *codecs++ = c;
                        ncodecs--;
                    }
                    count++;
                    break;
                }
            }
        }
    }
    return count;
}

size_t img_codec_list_bymime(img_lib_t ilib, const char *mime, img_codec_t *codecs, size_t ncodecs)
{
    size_t count = 0;
    const char *m;
    struct codec *c;

    for (c = ilib->codecs; c != NULL; c = c->next) {
        if (c->mimes == NULL)
            continue;
        for (m = c->mimes; *m != '\0'; m += strlen(m) + 1) {
            if (stricmp(m, mime) == 0) {
                if (ncodecs != 0) {
                    *codecs++ = c;
                    ncodecs--;
                }
                count++;
                break;
            }
        }
    }
    return count;
}

size_t img_codec_list(img_lib_t ilib, img_codec_t *codecs, size_t ncodecs, const img_codec_t *exclude,
                      size_t nexclude)
{
    size_t count = 0, i;
    struct codec *c;

    for (c = ilib->codecs; c != NULL; c = c->next) {
        for (i = 0; i < nexclude && exclude[i] != c; i++)
            ;
        if (i == nexclude) {
            if (ncodecs != 0) {
                *codecs++ = c;
                ncodecs--;
            }
            count++;
        }
    }
    return count;
}

int codec_init(struct codec *c)
{
    int rc = 0;
    int (*getfuncs)(struct codec_funcs *funcs, size_t size);

    if (c->flags & 1)
        return 0;
    c->flags |= 1;
    if (c->dll != NULL) {
        if ((c->handle = dlopen(c->dll, RTLD_LOCAL)) == NULL) {
            rc = 8;
        } else {
            if ((getfuncs = dlsym(c->handle, "img_codec_getfuncs")) != NULL)
                rc = getfuncs(&c->funcs, sizeof c->funcs);
            else
                rc = 8;
            if (rc != 0) {
                dlclose(c->handle);
                c->handle = NULL;
            }
        }
    }
    return rc;
}

void codec_release(struct codec *c)
{
    if (c->handle != NULL)
        dlclose(c->handle);
    if (c->dll != NULL)
        free(c->dll);
    if (c->exts != NULL)
        free(c->exts);
    if (c->mimes != NULL)
        free(c->mimes);
    free(c);
}

void img_codec_get_criteria(img_codec_t c, const char **exts, const char **mimes)
{
    if (exts != NULL)
        *exts = c->exts;
    if (mimes != NULL)
        *mimes = c->mimes;
}
