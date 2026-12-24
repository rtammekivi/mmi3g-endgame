/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CRBDiagBlockFactory.h"

unsigned char CRBDiagBlockFactory::receive(CDiagDataBlocks *blocks, const CRBDiagServiceKey &key, int code)
{
    if (blocks->data() && blocks->totalSize())
        return receiveData(blocks, key, code);
    if (blocks->count())
        return receiveBlocks(blocks, key, code);
    return 0;
}
