#include <alloca.h>
#include <dlfcn.h>
#include "mmeint.h"

typedef int (*convert_fn)(const char *in, char *out, unsigned short inlen, unsigned short outlen, const char *hint);
typedef int (*setup_fn)(const char *encoding, unsigned detect);

extern char option_external_char_convert_dll[];
int renderers_set_resource(void *db, const char *ctrl, const char *resource, void *value, int size, unsigned flags);

static void *cc_dll = NULL;
static convert_fn cc_convert = NULL;
static setup_fn cc_setup = NULL;

int char_convert_init(void)
{
    if (option_external_char_convert_dll[0]) {
        cc_dll = dlopen(option_external_char_convert_dll, RTLD_NOW);
        if (cc_dll != NULL)
            cc_convert = dlsym(cc_dll, "convert_to_utf8");
        if (cc_dll == NULL || cc_convert == NULL) {
            if (cc_dll != NULL)
                MME_LOG(1, "char_convert_init", 47, 0, "External character converter initialization failed.function '%s' could not be loaded. DLL='%s'", "convert_to_utf8", option_external_char_convert_dll);
            else
                MME_LOG(1, "char_convert_init", 51, 0, "External character converter initialization failed.dll could not be loaded. DLL='%s'", option_external_char_convert_dll);
            dlclose(cc_dll);
            cc_dll = NULL;
            cc_convert = NULL;
            errno = ELIBACC;
            return -1;
        }
        if (cc_convert != NULL)
            cc_setup = dlsym(cc_dll, "convert_setup");
        MME_VLOG(0, 5, "char_convert_init", 62, 1, "External Character converter initialized.  DLL='%s'", option_external_char_convert_dll);
    }
    return 0;
}

int char_convert_setup(void *hdl, const char *encoding, unsigned detect)
{
    int len;
    char *buf;

    if (detect > 1 || encoding == NULL) {
        errno = EINVAL;
        return -1;
    }
    len = strlen(encoding) + 2;
    buf = alloca(len);
    if (buf == NULL) {
        MME_LOG(2, "char_convert_setup", 84, 0, "Could not allocate memory for default_encoding string");
        return -1;
    }
    buf[0] = detect == 1 ? '+' : '-';
    buf[1] = '\0';
    strcat(buf, encoding);
    MME_VLOG(0, 5, "char_convert_setup", 98, 1, "Changing character conversion setup.  default_encoding='%s', allow_detection=%d", encoding, detect);
    if (cc_setup != NULL) {
        if (cc_setup(encoding, detect) == -1) {
            MME_LOG(2, "char_convert_setup", 101, 0, "External character converter failed to setup.  errno=%d", errno);
            return -1;
        }
        if (renderers_set_resource(hdl, "charconvert", "default_encoding", buf, len, 1) == -1) {
            if (verbose >= 0)
                MME_LOG(3, "char_convert_setup", 112, 0, "Unable to set io-media character conversion to '%s': %s (%d).", buf, strerror(errno), errno);
        }
    }
    return 0;
}

static const unsigned char cp1252_utf8[32][3] = {
    { 0xe2, 0x82, 0xac }, { 0x00, 0x00, 0x20 }, { 0xe2, 0x80, 0x9a }, { 0x00, 0xc6, 0x92 },
    { 0xe2, 0x80, 0x9e }, { 0xe2, 0x80, 0xa6 }, { 0xe2, 0x80, 0xa0 }, { 0xe2, 0x80, 0xa1 },
    { 0x00, 0xcb, 0x86 }, { 0xe2, 0x80, 0xb0 }, { 0x00, 0xc5, 0xa0 }, { 0xe2, 0x80, 0xb9 },
    { 0x00, 0xc5, 0x92 }, { 0x00, 0x00, 0x20 }, { 0x00, 0xc5, 0xbd }, { 0x00, 0x00, 0x20 },
    { 0x00, 0x00, 0x20 }, { 0xe2, 0x80, 0x98 }, { 0xe2, 0x80, 0x99 }, { 0xe2, 0x80, 0x9c },
    { 0xe2, 0x80, 0x9d }, { 0xe2, 0x80, 0xa2 }, { 0xe2, 0x80, 0x93 }, { 0xe2, 0x80, 0x94 },
    { 0x00, 0xcb, 0x9c }, { 0xe2, 0x84, 0xa2 }, { 0x00, 0xc5, 0xa1 }, { 0xe2, 0x80, 0xba },
    { 0x00, 0xc5, 0x93 }, { 0x00, 0x00, 0x20 }, { 0x00, 0xc5, 0xbe }, { 0x00, 0xc5, 0xb8 },
};

static int char_convert_utf16_to_utf8(const unsigned short *in, unsigned char *out, int inlen, int outlen, int swap)
{
    unsigned short c;

    if (in == NULL || out == NULL) {
        MME_LOG(2, "char_convert_utf16_to_utf8", 188, 0, "Output string %p is null or input string %p is null.", in, out);
        return -1;
    }
    if (outlen < inlen * 2) {
        MME_LOG(2, "char_convert_utf16_to_utf8", 195, 0, "Output string length of %d is too short for input string length of %d.", outlen, inlen);
        return -1;
    }
    for (; inlen > 1; inlen -= 2) {
        if (swap)
            c = ((*in >> 8) & 0xff) | ((*in & 0xff) << 8);
        else
            c = *in;
        in++;
        if (c & 0xf800) {
            *out++ = ((c & 0xf000) >> 12) | 0xe0;
            *out++ = ((c & 0xfc0) >> 6) | 0x80;
            *out++ = (c & 0x3f) | 0x80;
        } else if (c & 0x780) {
            *out++ = ((c & 0x7c0) >> 6) | 0xc0;
            *out++ = (c & 0x3f) | 0x80;
        } else
            *out++ = c;
    }
    *out = 0;
    return 1;
}

static int char_convert_8859_to_utf8(const unsigned char *in, unsigned char *out, int inlen, int outlen)
{
    int i;
    unsigned c;
    int ret = 0;

    if (in == NULL || out == NULL || outlen <= inlen * 3) {
        MME_LOG(2, "char_convert_8859_to_utf8", 243, 0, "Input string *%p) is null, or output string (%p) is null,or output length of %d is too short for input string length of %d.", in, out, outlen, inlen);
        return -1;
    }
    for (i = 0; i < inlen; i++) {
        if (in[i] >= 0x80 && in[i] <= 0x9f) {
            if ((c = cp1252_utf8[in[i] - 0x80][0]) != 0)
                *out++ = c;
            if ((c = cp1252_utf8[in[i] - 0x80][1]) != 0)
                *out++ = c;
            if ((c = cp1252_utf8[in[i] - 0x80][2]) != 0)
                *out++ = c;
            ret = 1;
        } else if (in[i] & 0x80) {
            *out++ = ((in[i] >> 6) & 0x3) | 0xc0;
            *out++ = (in[i] & 0x3f) | 0x80;
            ret = 1;
        } else
            *out++ = in[i];
    }
    *out = 0;
    return ret;
}

int convert_to_utf8(const char *in, char *out, unsigned short inlen, unsigned short outlen, const char *hint)
{
    unsigned short len;

    if (inlen)
        len = inlen;
    else
        len = strlen(in);
    if (cc_convert != NULL) {
        if (cc_convert(in, out, len, outlen, hint) == 0)
            return 0;
        MME_VLOG(4, 3, "convert_to_utf8", 324, 5, "External converter failed. Will attempt internal routine. in_str='%s', insize=%d, hint=%s", in, len, hint ? hint : "NULL");
    }
    if (hint == NULL) {
        MME_VLOG(6, 3, "convert_to_utf8", 330, 7, "Unable to convert string from unknown source");
    } else if (strcmp(hint, "iso8859-1") == 0)
        return char_convert_8859_to_utf8((const unsigned char *)in, (unsigned char *)out, len, outlen);
    else if (strcmp(hint, "utf16be") == 0)
        return char_convert_utf16_to_utf8((const unsigned short *)in, (unsigned char *)out, len, outlen, 1);
    else if (strcmp(hint, "utf16le") == 0)
        return char_convert_utf16_to_utf8((const unsigned short *)in, (unsigned char *)out, len, outlen, 0);
    else
        MME_VLOG(6, 3, "convert_to_utf8", 341, 7, "Unable to convert string from unsupported source encoding '%s'", hint);
    return -1;
}
