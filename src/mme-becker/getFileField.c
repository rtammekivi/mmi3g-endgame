#include <alloca.h>
#include "mmeint.h"

#define MMF_FOURCC(s) ((s)[0] << 24 | (s)[1] << 16 | (s)[2] << 8 | (s)[3])

struct mmf_meta_ops {
    void *f0;
    void *f4;
    int (*get)(void *h, const char *key, int idx, void **data, unsigned *type, unsigned *len);
};

extern char option_external_char_convert_dll[];
int convert_to_utf8(const char *in, char *out, unsigned short inlen, unsigned short outlen, const char *hint);

int getFileField(struct mmf_meta_ops *ops, void *h, void *file, const char *name, const char *key, char *buf, unsigned size)
{
    void *data;
    unsigned type;
    unsigned len;
    char *tmp;
    int skip = 0;
    int rc;

    if (size == 0)
        return 0;
    if (!ops->get(h, key, 0, &data, &type, &len)) {
        *buf = 0;
        return 0;
    }
    if (type == MMF_FOURCC("TXT2") || type == MMF_FOURCC("2TXT")) {
        if (len > size / 2 - 1)
            len = size / 2 - 1;
        tmp = alloca(len + 2);
        if (tmp == NULL) {
            MME_LOG(2, "getFileField", 238, 0, "No memory for transform buffer");
            *buf = 0;
            return 0;
        }
        memcpy(tmp, data, len);
        tmp[len] = 0;
        tmp[len + 1] = 0;
        if (type == MMF_FOURCC("2TXT"))
            rc = convert_to_utf8(tmp, buf, len, size, "utf16be");
        else
            rc = convert_to_utf8(tmp, buf, len, size, "utf16le");
        if (rc == -1) {
            MME_LOG(2, "getFileField", 255, 0, "Could not convert to utf-8 from utf-16");
            *buf = 0;
            return 0;
        }
    } else if (type == MMF_FOURCC("TXT1") || (type == MMF_FOURCC("TXT0") && !option_external_char_convert_dll[0])) {
        if (len > size / 3 - 1)
            len = size / 3 - 1;
        if (convert_to_utf8(data, buf, len, size, "iso8859-1") == -1) {
            MME_LOG(2, "getFileField", 268, 0, "Could not convert to utf-8 from ISO8859");
            *buf = 0;
            return 0;
        }
    } else if (type == MMF_FOURCC("NUM8")) {
        sprintf(buf, "%lld", *(long long *)data);
    } else if (type == MMF_FOURCC("NUM4")) {
        sprintf(buf, "%d", *(int *)data);
    } else if (type == MMF_FOURCC("NUM2")) {
        sprintf(buf, "%d", *(short *)data);
    } else {
        if (len > size / 2 - 1)
            len = size / 2 - 1;
        if (convert_to_utf8(data, buf, len, size, NULL) == -1) {
            memcpy(buf, data, len);
            buf[len] = 0;
        }
    }
    if (skip)
        memmove(buf, buf + skip, size - skip);
    return *buf != 0;
}
