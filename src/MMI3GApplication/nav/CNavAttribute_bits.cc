/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "CNavAttributeList.h"

int CNavAttribute::bits() const
{
    switch (m_type) {
    case Int32:
    case UInt32:
    case Date:
    case Time:
    case Float:
    case Pointer:
    case Enum:
    case Handle:
        return 32;
    case Int16:
    case Short:
    case Word:
        return 16;
    case Int8:
    case SByte:
    case Byte:
    case Flag:
        return 8;
    case Bool:
        return 1;
    case Range:
        return 64;
    }
    return 0;
}
