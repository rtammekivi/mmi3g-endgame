#include "pal.h"

int StarRec_PAL_DllOpen(void ***handle, const char *name)
{
    void **h;
    int ret = 0;

    if (handle == NULL) {
        ret = 2;
    } else if (name == NULL) {
        ret = 2;
    } else {
        *handle = NULL;
        if (StarRec_PAL_strlen(name) > 256) {
            ret = 2;
        } else {
            h = internStarRec_PAL_calloc(1, sizeof(void *));
            if (h == NULL) {
                ret = 7;
            } else {
                *h = dlopen(name, RTLD_NOW);
                if (dlerror() != NULL) {
                    internStarRec_PAL_free(h);
                    ret = 3;
                } else if (*h == NULL) {
                    internStarRec_PAL_free(h);
                    ret = 3;
                } else {
                    *handle = h;
                }
            }
        }
    }
    return ret;
}

int StarRec_PAL_DllSym(void **h, const char *sym, void **out)
{
    void *p;
    int ret = 0;

    if (h == NULL || *h == NULL) {
        ret = 1;
    } else if (sym == NULL) {
        ret = 2;
    } else if (out == NULL) {
        ret = 2;
    } else {
        p = dlsym(*h, sym);
        if (dlerror() != NULL || p == NULL)
            ret = 4;
        else
            *out = p;
    }
    return ret;
}

int StarRec_PAL_DllClose(void ***handle)
{
    int ret = 0;

    if (handle == NULL || *handle == NULL) {
        ret = 1;
    } else {
        if (**handle != NULL && dlclose(**handle) != 0) {
            ret = 5;
            dlerror();
        }
        if (ret == 0) {
            internStarRec_PAL_free(*handle);
            *handle = NULL;
        }
    }
    return ret;
}

const char *StarRec_PAL_DllGetExtension(void)
{
    return "so";
}

int StarRec_PAL_DllCreateName(const char *name, char *buf, unsigned int *size)
{
    unsigned int len;
    int ret = 0;

    if (name == NULL) {
        ret = 2;
    } else if (buf == NULL) {
        ret = 2;
    } else if (size == NULL) {
        ret = 2;
    } else if ((len = StarRec_PAL_strlen(name)) == 0) {
        ret = 2;
    } else if (len + 7 > *size) {
        *size = len + 7;
        ret = 6;
    } else {
        *size = snprintf(buf, *size, "lib%s.%s", name, StarRec_PAL_DllGetExtension());
    }
    return ret;
}
