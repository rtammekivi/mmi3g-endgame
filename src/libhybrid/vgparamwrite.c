#include "vgi.h"
#include "vg.h"

extern int vgiParamGeti(const void *values, int isFloat, int count, int i);
extern float vgiParamGetf(const void *values, int isFloat, int count, int i);

static __inline__ int vgiMin(int a, int b)
{
    if (b > a)
        b = a;
    return b;
}

void vgiParamSet(VGIContext *ctx, int type, int count, const void *values, int isFloat)
{
    int iv = vgiParamGeti(values, isFloat, count, 0);
    float fv = vgiParamGetf(values, isFloat, count, 0);
    int i;
    int n;

    switch (type) {
    case VG_MATRIX_MODE:
        if (count != 1 || iv < VG_MATRIX_PATH_USER_TO_SURFACE || iv > VG_MATRIX_STROKE_PAINT_TO_USER) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.matrixMode = iv;
        break;
    case VG_FILL_RULE:
        if (count != 1 || iv < VG_EVEN_ODD || iv > 0x1901) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.fillRule = iv;
        break;
    case VG_IMAGE_QUALITY:
        if (count != 1 || (iv != 1 && iv != 2 && iv != 4)) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.imageQuality = iv;
        break;
    case VG_RENDERING_QUALITY:
        if (count != 1 || iv < 0x1200 || iv > VG_RENDERING_QUALITY_BETTER) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.renderingQuality = iv;
        break;
    case VG_BLEND_MODE:
        if (count != 1 || iv < 0x2000 || iv > 0x2009) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.blendMode = iv;
        break;
    case VG_IMAGE_MODE:
        if (count != 1 || iv < 0x1f00 || iv > 0x1f02) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.imageMode = iv;
        break;
    case VG_SCISSOR_RECTS:
        n = count / 4;
        if (count % 4 != 0) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        n = vgiMin(n, 32);
        for (i = 0; i < n; i++) {
            ctx->params.scissors[i * 4] = vgiParamGeti(values, isFloat, count, i * 4);
            ctx->params.scissors[i * 4 + 1] = vgiParamGeti(values, isFloat, count, i * 4 + 1);
            ctx->params.scissors[i * 4 + 2] = vgiParamGeti(values, isFloat, count, i * 4 + 2);
            ctx->params.scissors[i * 4 + 3] = vgiParamGeti(values, isFloat, count, i * 4 + 3);
        }
        ctx->params.numScissors = n;
        break;
    case VG_STROKE_LINE_WIDTH:
        if (count != 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.strokeWidth = fv;
        break;
    case VG_STROKE_CAP_STYLE:
        if (count != 1 || iv < VG_CAP_BUTT || iv > 0x1702) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.capStyle = iv;
        break;
    case VG_STROKE_JOIN_STYLE:
        if (count != 1 || iv < VG_JOIN_MITER || iv > 0x1802) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.joinStyle = iv;
        break;
    case VG_STROKE_MITER_LIMIT:
        if (count != 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.miterLimit = fv;
        break;
    case VG_STROKE_DASH_PATTERN: {
        int k;

        for (k = 0; k < vgiMin(count, 16); k++)
            ctx->params.dashes[k] = vgiParamGetf(values, isFloat, count, k);
        ctx->params.numDashes = vgiMin(count, 16);
        break;
    }
    case VG_STROKE_DASH_PHASE:
        if (count != 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.dashPhase = fv;
        break;
    case 0x1116:
        if (count != 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.unk274 = iv != 0;
        break;
    case VG_TILE_FILL_COLOR:
        if (count != 4) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.tileFill[0] = vgiParamGetf(values, isFloat, count, 0);
        ctx->params.tileFill[1] = vgiParamGetf(values, isFloat, count, 1);
        ctx->params.tileFill[2] = vgiParamGetf(values, isFloat, count, 2);
        ctx->params.tileFill[3] = vgiParamGetf(values, isFloat, count, 3);
        break;
    case VG_CLEAR_COLOR:
        if (count != 4) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.clearColor[0] = vgiParamGetf(values, isFloat, count, 0);
        ctx->params.clearColor[1] = vgiParamGetf(values, isFloat, count, 1);
        ctx->params.clearColor[2] = vgiParamGetf(values, isFloat, count, 2);
        ctx->params.clearColor[3] = vgiParamGetf(values, isFloat, count, 3);
        break;
    case 0x1141:
    case 0x1160:
    case VG_MAX_DASH_COUNT:
    case 0x1162:
    case 0x1163:
    case VG_MAX_COLOR_RAMP_STOPS:
    case 0x1165:
    case 0x1166:
    case 0x1167:
    case 0x1168:
    case 0x1169:
    case 0x116a:
        if (count != 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        break;
    case VG_MASKING:
        if (count != 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.masking = iv != 0;
        break;
    case VG_SCISSORING:
        if (count != 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.scissoring = iv != 0;
        break;
    case VG_PIXEL_LAYOUT:
        if (count != 1 || iv < 0x1300 || iv > 0x1304) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.pixelLayout = iv;
        break;
    case VG_FILTER_FORMAT_LINEAR:
        if (count != 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.filterFlags &= ~1;
        if (iv == 0)
            ctx->params.filterFlags |= 1;
        break;
    case VG_FILTER_FORMAT_PREMULTIPLIED:
        if (count != 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.filterFlags &= ~2;
        if (iv != 0)
            ctx->params.filterFlags |= 2;
        break;
    case VG_FILTER_CHANNEL_MASK:
        if (count != 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        ctx->params.filterChannels = iv;
        break;
    default:
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        break;
    }
}
