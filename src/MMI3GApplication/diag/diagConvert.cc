/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _Znwj=0x0807e738 _ZN14CDiagByteOrderC1E14EDiagByteOrder=0x086f169c _ZN14CDiagParameterC1Ea=0x08fd5a2c _ZN14CDiagParameterC1Eh=0x08fd5a54 _ZN14CDiagParameterC1Es=0x08fd5a7c _ZN14CDiagParameterC1Et=0x08fd5aa4 _ZN14CDiagParameterC1Ei=0x08fd5acc _ZN14CDiagParameterC1Ej=0x08fd5af4 _ZN14CDiagParameterC1EjPKh14EDiagOwnership=0x08fd5b84 _ZNK15CDiagParameters4sizeEv=0x08fd6558 */
#include "diagConvert.h"



void diagAppend(unsigned value, int width, CDiagParameters **parameters)
{
    switch (width) {
    case DIAG_WIDTH_INT8:
        (*parameters)->append((signed char)value);
        break;
    case DIAG_WIDTH_UINT8:
        (*parameters)->append((unsigned char)value);
        break;
    case DIAG_WIDTH_INT16:
        (*parameters)->append((short)value);
        break;
    case DIAG_WIDTH_UINT16:
        (*parameters)->append((unsigned short)value);
        break;
    case DIAG_WIDTH_INT32:
        (*parameters)->append((int)value);
        break;
    case DIAG_WIDTH_UINT32:
        (*parameters)->append(value);
        break;
    default:
        if (value <= 0xff)
            (*parameters)->append((unsigned char)value);
        else if (value <= 0xffff)
            (*parameters)->append((unsigned short)value);
        else
            (*parameters)->append(value);
        break;
    }
}

void diagConvert(const CDiagParameters *parameters, unsigned type, CDiagParameter **result)
{
    CDiagByteOrder order(DIAG_LITTLE_ENDIAN);
    if (!parameters)
        return;
    switch (type) {
    case DIAG_VALUE_CHAR:
        *result = new CDiagParameter((signed char)parameters->uint8(0));
        break;
    case DIAG_VALUE_UCHAR:
        *result = new CDiagParameter(parameters->uint8(0));
        break;
    case DIAG_VALUE_SHORT:
        *result = new CDiagParameter((short)parameters->int32(0));
        break;
    case DIAG_VALUE_USHORT:
        *result = new CDiagParameter((unsigned short)parameters->int32(0));
        break;
    case DIAG_VALUE_LONG:
        *result = new CDiagParameter(parameters->int32(0));
        break;
    case DIAG_VALUE_ULONG:
        *result = new CDiagParameter((unsigned)parameters->int32(0));
        break;
    default: {
        unsigned char *bytes = 0;
        if (diagCopyBytes(&bytes, parameters, order) == 1)
            *result = new CDiagParameter(parameters->CDiagParameters::size(), bytes, DIAG_COPY_DATA);
        break;
    }
    }
}
