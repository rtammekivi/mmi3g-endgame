/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZN14CDiagByteOrderC1E14EDiagByteOrder=0x086f169c _ZN14CDiagParameterC1Ev=0x08fd5a08 _ZN14CDiagParameterC1ERKS_=0x08fd5c40 _ZN14CDiagParameterD1Ev=0x08fd5c18 _ZNK15CDiagParameters4sizeEv=0x08fd6558 */
#include "CDiagnosis.h"
#include "diagConvert.h"

enum {
    LAST_BYTE = 3
};



inline int isText(unsigned type)
{
    return type == DIAG_VALUE_STRING || type == DIAG_VALUE_STREAM || type == DIAG_VALUE_BLOCK;
}

inline int isEither(unsigned type, unsigned first, unsigned second)
{
    return type == first || type == second;
}

void diagUnpack(const CDiagParameters *from, unsigned type, CDiagParameters **to)
{
    CDiagByteOrder order(DIAG_LITTLE_ENDIAN);
    unsigned number = 0;
    int isUnknown = 0;
    int isInvalid = !*to || !from;
    if (isInvalid)
        return;
    if (type == DIAG_VALUE_ANY) {
        **to = *from;
        return;
    }
    CDiagParameter value;
    value = from->parameter(0, DIAG_BY_VALUE);
    if (value.type() == DIAG_BYTE_ARRAY) {
        const unsigned char *bytes = value.data();
        if (type == DIAG_VALUE_UCHARARRAY) {
            isUnknown = 1;
        } else if (isText(type) || isEither(type, 17, 18) || isEither(type, 128, 129) || isEither(type, 130, 131)
            || type == 132) {
            CDiagParameter block(from->parameter(0, DIAG_BY_VALUE));
            if (!CDiagBlockSource::instance()->unpack(block, *to, type))
                isUnknown = 1;
        } else {
            for (unsigned short i = 0; i < value.length(); i++) {
                number |= bytes[i] << (i * 8);
                if (i == LAST_BYTE)
                    break;
            }
            switch (type) {
            case DIAG_VALUE_CHAR:
            case DIAG_VALUE_UCHAR:
                (*to)->append((unsigned char)number);
                break;
            case DIAG_VALUE_SHORT:
            case DIAG_VALUE_USHORT:
                (*to)->append((unsigned short)number);
                break;
            case DIAG_VALUE_LONG:
            case DIAG_VALUE_ULONG:
                (*to)->append(number);
                break;
            default:
                isUnknown = 1;
                break;
            }
        }
    } else {
        switch (type) {
        case DIAG_VALUE_CHAR:
            (*to)->append((signed char)from->uint8(0));
            break;
        case DIAG_VALUE_UCHAR:
            (*to)->append(from->uint8(0));
            break;
        case DIAG_VALUE_SHORT:
            (*to)->append((short)from->int32(0));
            break;
        case DIAG_VALUE_USHORT:
            (*to)->append((unsigned short)from->int32(0));
            break;
        case DIAG_VALUE_LONG:
            (*to)->append(from->int32(0));
            break;
        case DIAG_VALUE_ULONG:
            (*to)->append((unsigned)from->int32(0));
            break;
        default:
            isUnknown = 1;
            break;
        }
    }
    if (isUnknown) {
        unsigned char *bytes = 0;
        if (diagCopyBytes(&bytes, from, order) == 1) {
            for (unsigned short i = 0; i < (unsigned)from->CDiagParameters::size(); i++)
                (*to)->append(bytes[i]);
        }
        if (bytes)
            delete[] bytes;
    }
}
