/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

static inline void GdmResStream_Read(struct GdmResStream *stream, unsigned char *data, int size)
{
    int i;

    for (i = 0; i < size; i++)
        data[i] = stream->pos[i];
    stream->pos += size;
    stream->left -= size;
}

static inline unsigned char *GdmRes_ReadTexts(struct GdmRes *res, struct GdmResStream *stream, int *size)
{
    unsigned char *data;

    *size = GdmResStream_FindBlock(stream, 0x434f4445);
    if (*size == 0) {
        res->error = 4;
        return 0;
    }
    data = GdmResHeap_Alloc(res->heap, *size, 0);
    if (data == 0) {
        res->error = 1;
        return 0;
    }
    GdmResStream_Read(stream, data, *size);
    return data;
}

static inline const unsigned char **GdmRes_ReadEvents(struct GdmRes *res, struct GdmResCode *code,
                                                      struct GdmResStream *stream, int *count)
{
    const unsigned char **events = 0;
    const unsigned char **p;
    int n;

    n = GdmResStream_ReadShort(stream);
    *count = n;
    if (n != 0) {
        events = GdmResHeap_Alloc(res->heap, n * sizeof(*events), 0);
        p = events;
        if (events == 0) {
            res->error = 1;
            return 0;
        }
        while (n-- != 0) {
            *p = (const unsigned char *)GdmResCode_ReadText(code, stream);
            p++;
        }
    }
    return events;
}

static inline void GdmRes_ReadParam(struct GdmRes *res, struct GdmResCode *code, struct GdmResStream *stream,
                                    struct GdmResParam *param)
{
    param->name = GdmResCode_ReadText(code, stream);
    param->type = GdmResCode_ReadText(code, stream);
    param->numbers = GdmRes_ReadNumbers(res, code, stream, &param->nnumbers);
}

static inline void GdmRes_ReadFunc(struct GdmRes *res, struct GdmResCode *code, struct GdmResStream *stream,
                                   struct GdmResFunc *func)
{
    struct GdmResParam *param;
    int n;

    func->name = GdmResCode_ReadText(code, stream);
    func->nparams = GdmResStream_ReadShort(stream);
    if (func->nparams != 0) {
        param = GdmResHeap_Alloc(res->heap, func->nparams * sizeof(*param), 0);
        if (param == 0) {
            res->error = 1;
            return;
        }
        func->params = param;
        n = func->nparams;
        while (n-- != 0) {
            GdmRes_ReadParam(res, code, stream, param);
            if (res->error != 0)
                return;
            param++;
        }
    } else {
        func->params = 0;
        res->error = 4;
        return;
    }
    func->numbers = GdmRes_ReadNumbers(res, code, stream, &func->nnumbers);
}

static inline struct GdmResFunc *GdmRes_ReadFuncs(struct GdmRes *res, struct GdmResCode *code,
                                                  struct GdmResStream *stream, int *count)
{
    struct GdmResFunc *funcs;
    struct GdmResFunc *p;
    int n;

    n = GdmResStream_ReadShort(stream);
    *count = n;
    funcs = GdmResHeap_Alloc(res->heap, n * sizeof(*funcs), 0);
    p = funcs;
    if (funcs == 0) {
        res->error = 1;
        return 0;
    }
    while (n-- != 0) {
        GdmRes_ReadFunc(res, code, stream, p);
        if (res->error != 0)
            break;
        p++;
    }
    return funcs;
}

static inline void GdmRes_ReadEntries(struct GdmRes *res, struct GdmResCode *code, struct GdmResStream *stream)
{
    if (GdmResStream_FindBlock(stream, 0x454e5452) == 0) {
        res->error = 4;
        return;
    }
    code->name = GdmResCode_ReadText(code, stream);
    code->events = GdmRes_ReadEvents(res, code, stream, &code->nevents);
    code->constants = GdmRes_ReadNumbers(res, code, stream, &code->nconstants);
    code->funcs = GdmRes_ReadFuncs(res, code, stream, &code->nfuncs);
}

static inline void GdmRes_ReadExterns(struct GdmRes *res, struct GdmResCode *code, struct GdmResStream *stream)
{
    struct GdmResExtern *ext;
    int *values;
    int nparams;
    int flags;
    int n;
    int i;
    int j;

    if (GdmResStream_FindBlock(stream, 0x53595343) == 0) {
        res->error = 4;
        return;
    }
    n = code->nexterns = GdmResStream_ReadShort(stream);
    code->externs = GdmResHeap_Alloc(res->heap, n * sizeof(*code->externs), 0);
    if (code->externs == 0) {
        res->error = 1;
        return;
    }
    for (i = 0; i < n; i++) {
        ext = &code->externs[i];
        ext->f0 = GdmResStream_ReadByte(stream);
        nparams = ext->nparams = GdmResStream_ReadByte(stream);
        flags = ext->f8 = GdmResStream_ReadByte(stream);
        if (flags & 1) {
            values = GdmResHeap_Alloc(res->heap, nparams * 5, 0);
            if (values == 0) {
                res->error = 1;
                return;
            }
            ext->types = (char *)&values[nparams];
            ext->values = values;
        } else {
            ext->values = 0;
            ext->types = GdmResHeap_Alloc(res->heap, nparams, 0);
            if (ext->types == 0) {
                res->error = 1;
                return;
            }
        }
        for (j = 0; j < nparams; j++)
        {
            char c = GdmResStream_ReadByte(stream);
            ext->types[j] = c;
        }
        if (flags & 1) {
            for (j = 0; j < nparams; j++)
                ext->values[j] = GdmResStream_ReadInt(stream);
        }
    }
}

static inline int GdmResStream_ReadChar(struct GdmResStream *stream, unichar *c)
{
    unsigned int b1;
    unsigned int b2 = 0;
    unsigned int b3 = 0;
    unsigned int b4 = 0;
    int n;

    b1 = GdmResStream_ReadByte(stream);
    if ((signed char)b1 >= 0) {
        *c = b1;
        n = 1;
    } else if (b1 < 0xe0) {
        b2 = GdmResStream_ReadByte(stream);
        *c = b1 & 0x1f;
        *c = (*c << 6) | (b2 & 0x3f);
        n = 2;
    } else if (b1 < 0xf0) {
        b2 = GdmResStream_ReadByte(stream);
        b3 = GdmResStream_ReadByte(stream);
        *c = b1 & 0xf;
        *c = (*c << 6) | (b2 & 0x3f);
        *c = (*c << 6) | (b3 & 0x3f);
        n = 3;
    } else if (b1 < 0xf8) {
        b2 = GdmResStream_ReadByte(stream);
        b3 = GdmResStream_ReadByte(stream);
        b4 = GdmResStream_ReadByte(stream);
        *c = 0xfffd;
        n = 4;
    } else {
        n = -1;
    }
    
    if ((n > 1 && (b2 & 0xc0) != 0x80) || (n > 2 && (b3 & 0xc0) != 0x80) || (n > 3 && (b4 & 0xc0) != 0x80))
        n = -1;
    return n;
}

static inline int GdmRes_Less(int a, int b)
{
    if (a < b)
        return 1;
    return 0;
}

static inline unichar *GdmRes_ReadStrings(struct GdmRes *res, struct GdmResStream *stream, int *count)
{
    unichar *p;
    int len;
    int n;
    int left;
    int i;
    unichar *strings;
    unichar *end;
    unichar *start;

    if (GdmResStream_FindBlock(stream, 0x53544142) == 0) {
        GdmRes_FreeCode(res, res->code);
        res->error = 4;
        return 0;
    }
    *count = GdmResStream_ReadInt(stream);
    len = GdmResStream_ReadInt(stream) + *count * 2;
    if (len == 0)
        return 0;
    strings = GdmResHeap_Alloc(res->heap, len * sizeof(*strings), 0);
    p = strings;
    if (strings == 0) {
        res->error = 1;
        return 0;
    }
    end = strings + len;
    for (i = 0; GdmRes_Less(i, *count); i++) {
        start = p++;
        left = GdmResStream_ReadShort(stream);
        len = 0;
        while (left != 0) {
            if (p >= end) {
                res->error = 4;
                return strings;
            }
            n = GdmResStream_ReadChar(stream, p++);
            if (n == -1) {
                res->error = 4;
                return strings;
            }
            len++;
            left -= n;
        }
        *start = len;
        p++;
    }
    return strings;
}

static inline struct GdmResNumber *GdmRes_ReadMap(struct GdmRes *res, struct GdmResStream *stream, int *count)
{
    struct GdmResNumber *numbers = 0;
    struct GdmResNumber *p;
    int len;
    int no;
    int i;

    if (GdmResStream_FindBlock(stream, 0x564d4150) == 0) {
        *count = 0;
        return 0;
    }
    *count = GdmResStream_ReadInt(stream);
    numbers = GdmResHeap_Alloc(res->heap, *count * sizeof(*numbers), 0);
    if (numbers == 0) {
        res->error = 1;
        return 0;
    }
    for (i = 0; i < *count; i++) {
        numbers[i].name = GdmRes_GetString(res, GdmResStream_ReadInt(stream), &len);
        numbers[i].value = GdmResStream_ReadInt(stream);
    }
    return numbers;
}

void GdmRes_LoadCode(struct GdmRes *res, const void *data)
{
    struct GdmResStream stream;
    int ret;

    if (data == 0) {
        res->error = 4;
        return;
    }
    ret = GdmResStream_Open(&stream, data, 0x47444420, 4);
    if (ret != 0) {
        res->error = ret;
        return;
    }
    res->code = GdmResHeap_Alloc(res->heap, sizeof(*res->code), 0);
    if (res->code == 0) {
        res->error = 1;
        return;
    }
    res->code->texts = GdmRes_ReadTexts(res, &stream, &res->code->size);
    if (res->code->texts == 0) {
        GdmRes_FreeCode(res, res->code);
        res->code = 0;
        return;
    }
    GdmRes_ReadEntries(res, res->code, &stream);
    if (res->error != 0) {
        GdmRes_FreeCode(res, res->code);
        res->code = 0;
        return;
    }
    GdmRes_ReadExterns(res, res->code, &stream);
    if (res->error != 0) {
        GdmRes_FreeCode(res, res->code);
        res->code = 0;
        return;
    }
    res->code->strings = GdmRes_ReadStrings(res, &stream, &res->code->f28);
    if (res->error != 0) {
        GdmRes_FreeCode(res, res->code);
        res->code = 0;
        return;
    }
    res->code->numbers = GdmRes_ReadMap(res, &stream, &res->code->nnumbers);
    if (res->error != 0) {
        GdmRes_FreeCode(res, res->code);
        res->code = 0;
    }
}
