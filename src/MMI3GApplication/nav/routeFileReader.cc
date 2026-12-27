/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN11CStreamDataC1Ev=0x09391208 _ZN15CDirectoryBlockC1Ev=0x0938e908 _ZN10CFileBlockC1Ev=0x0938e790 memcpy=0x08049910 */
#include "CStreamData.h"

extern "C" void *memcpy(void *dst, const void *src, unsigned n);

enum { IdSize = 16, TwidsPerMask = 16, LastTwid = -1 };

extern const char g_idMismatch[] __asm__("s_09a1e9f8");
extern const char g_wrongDatabase[] __asm__("s_09a1ea18");
extern const char g_emptyTwidBlock[] __asm__("s_09a1ea38");
extern const char g_emptyTwidChunk[] __asm__("s_09a1ea5c");

typedef int (*LinkReader)(unsigned position, unsigned link, unsigned short kind, void *context);
typedef int (*TwidReader)(unsigned short start, unsigned short end, int isFirst, void *context);

int checkDatabaseId(CStreamData *stream, const char *id) __asm__("FUN_0938e01c");

int readPositionLinks(const char *data, int size, const char *id, LinkReader read, void *context) __asm__("FUN_0938e098");
int readComment(const char *data, int size, char *text, int textSize) __asm__("FUN_0938e200");
int readTwids(const char *data, int size, const char *id, TwidReader read, void *context) __asm__("FUN_0938e450");

static inline int isSame(char expected, char value)
{
    return value == expected;
}

int checkDatabaseId(CStreamData *stream, const char *id)
{
    for (int i = 0; i < IdSize; i++) {
        const char *position = stream->getPosition();
        char value;
        if (!stream->readByte(&value))
            return 0;
        if (id && !isSame(id[i], value)) {
            warnStream(&g_streamWarning, g_idMismatch, id, position);
            return 0;
        }
    }
    return 1;
}

int readPositionLinks(const char *data, int size, const char *id, LinkReader read, void *context)
{
    CStreamData stream;
    stream.open(data, data + size);
    for (;;) {
        CFileBlock file;
        if (!file.read(&stream))
            return 1;
        if (file.getKind() != CFileBlock::Route)
            continue;
        CStreamData route;
        if (!file.open(&route))
            return 0;
        if (!checkDatabaseId(&route, id))
            continue;
        for (;;) {
            CDirectoryBlock block;
            if (!block.read(&route))
                break;
            if (block.getKind() != CDirectoryBlock::Vias)
                continue;
            CStreamData links;
            if (!block.open(&links))
                return 0;
            unsigned short amount;
            if (!links.readShort(&amount))
                return 0;
            for (int i = 0; i < amount; i++) {
                unsigned position;
                unsigned link;
                unsigned short kind;
                if (!links.readInteger(&position))
                    return 0;
                if (!links.readInteger(&link))
                    return 0;
                if (!links.readShort(&kind))
                    return 0;
                if (read(position, link, kind, context))
                    return 0;
            }
        }
    }
}

int readComment(const char *data, int size, char *text, int textSize)
{
    CStreamData stream;
    stream.open(data, data + size);
    for (;;) {
        CFileBlock file;
        if (!file.read(&stream))
            return 1;
        if (file.getKind() != CFileBlock::Third)
            continue;
        CStreamData route;
        if (!file.open(&route))
            return 0;
        for (;;) {
            CDirectoryBlock block;
            if (!block.read(&route))
                break;
            if (block.getKind() != CDirectoryBlock::Positions)
                continue;
            __asm__ volatile ("");
            CStreamData comment;
            comment = block.getStream();
            int avail = comment.getAvailable();
            if (avail > textSize)
                return 0;
            const char *start = comment.getStart();
            memcpy(text, start, avail);
            textSize -= avail;
            text += avail;
            if (textSize != 0)
                *text = 0;
        }
    }
}

int readTwids(const char *data, int size, const char *id, TwidReader read, void *context)
{
    CStreamData stream;
    stream.open(data, data + size);
    for (;;) {
        CFileBlock file;
        if (!file.read(&stream))
            break;
        if (file.getKind() != CFileBlock::Route)
            continue;
        CStreamData route;
        if (!file.open(&route)) {
            warnStream(&g_streamWarning, g_emptyTwidChunk);
            goto error;
        }
        if (!checkDatabaseId(&route, id)) {
            warnStream(&g_streamWarning, g_wrongDatabase);
            continue;
        }
        for (;;) {
            CDirectoryBlock block;
            if (!block.read(&route))
                break;
            if (block.getKind() != CDirectoryBlock::Twids)
                continue;
            CStreamData twids;
            if (!block.open(&twids)) {
                warnStream(&g_streamWarning, g_emptyTwidBlock);
                goto error;
            }
            int isFirst = 1;
            int left = 1;
            unsigned short mask = 0x8000;
            unsigned short last = 0;
            for (;;) {
                unsigned short value;
                if (!twids.readShort(&value))
                    break;
                if (--left == -1) {
                    left = TwidsPerMask;
                    mask = value;
                    continue;
                }
                if ((short)mask < 0) {
                    if ((short)value == LastTwid)
                        break;
                    last = value;
                    if (!twids.readShort(&value))
                        break;
                    if (read(last, value, isFirst, context))
                        goto error;
                    isFirst = 0;
                } else {
                    if (read(last, value, 0, context))
                        goto error;
                }
                mask *= 2;
            }
        }
    }
    return 0;
error:
    return -1;
}
