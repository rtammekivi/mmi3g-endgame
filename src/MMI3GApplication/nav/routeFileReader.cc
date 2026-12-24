/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN11CStreamDataC1Ev=0x09391208 _ZN15CDirectoryBlockC1Ev=0x0938e908 _ZN10CFileBlockC1Ev=0x0938e790 */
#include "CStreamData.h"

typedef int (*LinkReader)(unsigned position, unsigned link, unsigned short kind, void *context);

int checkDatabaseId(CStreamData *stream, const char *id) __asm__("FUN_0938e01c");

int readPositionLinks(const char *data, int size, const char *id, LinkReader read, void *context) __asm__("FUN_0938e098");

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
