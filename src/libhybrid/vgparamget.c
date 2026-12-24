#include "vgi.h"
#include "vg.h"

extern void vgiParamSeti(void *values, int isFloat, int count, int i, int v);
extern void vgiParamSetf(void *values, int isFloat, int count, int i, float v);
extern void vgiParamSetu(void *values, int isFloat, int count, int i, unsigned v);

static __inline__ int vgiMin(int a, int b)
{
    if (a > b)
        a = b;
    return a;
}

void vgiParamGet(VGIContext *ctx, int type, int count, void *values, int isFloat)
{
    int i, j;

    switch (type) {
    case VG_MATRIX_MODE:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, ctx->params.matrixMode);
        break;
    case VG_FILL_RULE:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, ctx->params.fillRule);
        break;
    case VG_IMAGE_QUALITY:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, ctx->params.imageQuality);
        break;
    case VG_RENDERING_QUALITY:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, ctx->params.renderingQuality);
        break;
    case VG_BLEND_MODE:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, ctx->params.blendMode);
        break;
    case VG_IMAGE_MODE:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, ctx->params.imageMode);
        break;
    case VG_SCISSOR_RECTS:
        if (count > ctx->params.numScissors * 4) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        for (i = 0; i < ctx->params.numScissors; i++) {
            vgiParamSeti(values, isFloat, count, i * 4, ctx->params.scissors[i * 4]);
            vgiParamSeti(values, isFloat, count, i * 4 + 1, ctx->params.scissors[i * 4 + 1]);
            vgiParamSeti(values, isFloat, count, i * 4 + 2, ctx->params.scissors[i * 4 + 2]);
            vgiParamSeti(values, isFloat, count, i * 4 + 3, ctx->params.scissors[i * 4 + 3]);
        }
        break;
    case VG_STROKE_LINE_WIDTH:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSetf(values, isFloat, count, 0, ctx->params.strokeWidth);
        break;
    case VG_STROKE_CAP_STYLE:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, ctx->params.capStyle);
        break;
    case VG_STROKE_JOIN_STYLE:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, ctx->params.joinStyle);
        break;
    case VG_STROKE_MITER_LIMIT:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSetf(values, isFloat, count, 0, ctx->params.miterLimit);
        break;
    case VG_STROKE_DASH_PATTERN:
        if (count > ctx->params.numDashes) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        for (j = 0; j < vgiMin(ctx->params.numDashes, count); j++)
            vgiParamSetf(values, isFloat, count, j, ctx->params.dashes[j]);
        break;
    case VG_STROKE_DASH_PHASE:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSetf(values, isFloat, count, 0, ctx->params.dashPhase);
        break;
    case 0x1116:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, ctx->params.unk274);
        break;
    case VG_TILE_FILL_COLOR:
        if (count > 4) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSetf(values, isFloat, count, 0, ctx->params.tileFill[0]);
        vgiParamSetf(values, isFloat, count, 1, ctx->params.tileFill[1]);
        vgiParamSetf(values, isFloat, count, 2, ctx->params.tileFill[2]);
        vgiParamSetf(values, isFloat, count, 3, ctx->params.tileFill[3]);
        break;
    case VG_CLEAR_COLOR:
        if (count > 4) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSetf(values, isFloat, count, 0, ctx->params.clearColor[0]);
        vgiParamSetf(values, isFloat, count, 1, ctx->params.clearColor[1]);
        vgiParamSetf(values, isFloat, count, 2, ctx->params.clearColor[2]);
        vgiParamSetf(values, isFloat, count, 3, ctx->params.clearColor[3]);
        break;
    case 0x1160:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, 32);
        break;
    case VG_MAX_DASH_COUNT:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, 16);
        break;
    case 0x1162:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, 7);
        break;
    case 0x1163:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, 15);
        break;
    case VG_MAX_COLOR_RAMP_STOPS:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, 32);
        break;
    case 0x1165:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, 2048);
        break;
    case 0x1166:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, 2048);
        break;
    case 0x1167:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, 0x400000);
        break;
    case 0x1168:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, 0x1000000);
        break;
    case 0x1169:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSetf(values, isFloat, count, 0, 3.40282347e+38f);
        break;
    case 0x116a:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSetf(values, isFloat, count, 0, 128.0f);
        break;
    case VG_MASKING:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, ctx->params.masking);
        break;
    case VG_SCISSORING:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, ctx->params.scissoring);
        break;
    case VG_PIXEL_LAYOUT:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, ctx->params.pixelLayout);
        break;
    case 0x1141:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, 0x1300);
        break;
    case VG_FILTER_FORMAT_LINEAR:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, (ctx->params.filterFlags & 1) == 0);
        break;
    case VG_FILTER_FORMAT_PREMULTIPLIED:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSeti(values, isFloat, count, 0, (ctx->params.filterFlags & 2) != 0);
        break;
    case VG_FILTER_CHANNEL_MASK:
        if (count > 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiParamSetu(values, isFloat, count, 0, ctx->params.filterChannels);
        break;
    default:
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        break;
    }
}
