#include "vgi.h"
#include "vg.h"

int vgGetVectorSize(int type)
{
    VGIContext *ctx = vgiGetContext(1);
    int r;

    if (ctx == 0)
        return 0;
    r = 0;
    switch (type) {
    case 0x1100:
    case 0x1101:
    case 0x1102:
    case 0x1103:
    case 0x1104:
    case 0x1105:
    case 0x1110:
    case 0x1111:
    case 0x1112:
    case 0x1113:
    case 0x1115:
    case 0x1116:
    case 0x1130:
    case 0x1131:
    case 0x1140:
    case 0x1141:
    case 0x1150:
    case 0x1151:
    case 0x1152:
    case 0x1160:
    case 0x1161:
    case 0x1162:
    case 0x1163:
    case 0x1164:
    case 0x1165:
    case 0x1166:
    case 0x1167:
    case 0x1168:
    case 0x1169:
    case 0x116a:
        r = 1;
        break;
    case 0x1120:
    case 0x1121:
        r = 4;
        break;
    case 0x1106:
        r = ctx->unk000[0x218 / 4] * 4;
        break;
    case 0x1114:
        r = ctx->unk000[0x26c / 4];
        break;
    default:
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        break;
    }
    return r;
}
