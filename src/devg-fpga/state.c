#include "fpga.h"

#define DIRTY_MODELVIEW 0x1
#define DIRTY_PROJECTION 0x2
#define DIRTY_SHADE_MODEL 0x20
#define DIRTY_DEPTH 0x40
#define DIRTY_ALPHA_TEST 0x80
#define DIRTY_BLEND 0x100
#define DIRTY_STENCIL 0x200
#define DIRTY_LOGIC_OP 0x400
#define DIRTY_FOG 0x800
#define DIRTY_TEXTURE 0x1000
#define DIRTY_COLOR_MASK 0x2000
#define DIRTY_POLYGON_SMOOTH 0x4000
#define DIRTY_VIEWPORT 0x8000
#define DIRTY_CULL_FACE 0x10000
#define DIRTY_SCISSOR 0x20000
#define DIRTY_LIGHTING 0x40000
#define DIRTY_CULL_FLAGS 0x80000
#define DIRTY_LINE_SMOOTH 0x100000

#define STATE_NO_ENGINE 0x1
#define STATE_STENCIL_TEST 0x2
#define STATE_LOGIC_OP 0x8
#define STATE_TEXTURE 0x10
#define STATE_POLYGON_SMOOTH 0x20
#define STATE_COLOR_MASK 0x40
#define STATE_ALPHA_TEST 0x80
#define STATE_FOG 0x100
#define STATE_SMOOTH 0x200
#define STATE_DEPTH_TEST 0x400
#define STATE_DEPTH_WRITE 0x800
#define STATE_CULL_1 0x2000
#define STATE_CULL_2 0x4000
#define STATE_BLEND 0x8000
#define STATE_TRANSLUCENT 0x10000
#define STATE_LIGHTING 0x20000
#define STATE_CULL_FACE 0x40000

#define SPAN_COMPLEX 1
#define SPAN_TEX_FOG 2
#define SPAN_AA 4

#define MODE_TRANSFORMED 1
#define MODE_AFFINE 4
#define MODE_SOFTWARE 0x10

#define GL_TRUE 1
#define GL_LESS 0x201
#define GL_SRC_ALPHA 0x302
#define GL_ONE_MINUS_SRC_ALPHA 0x303
#define GL_SMOOTH 0x1d01

#define FIXED(value) ((int)((value) * 65536.0f))

static unsigned lastState = -1;

int fpga_3d_update_state(rend_ctx_t *rend)
{
    draw3d_ctx_t *draw = rend->draw;
    draw_ops_t *ops = &draw->ops;
    fpga_t *fpga = rend->fpga;
    target_t *target;
    unsigned dirty = draw->dirty;
    int span = 0;
    int accelerated = 0;

    draw->dirty = 0;
    target = rend->target;
    if (!fpga->engine2d)
        rend->state |= STATE_NO_ENGINE;
    if (dirty & DIRTY_VIEWPORT) {
        float width = draw->viewportWidth / 2;
        float height = draw->viewportHeight / 2;

        rend->viewport[0] = width;
        rend->viewport[1] = height;
        rend->viewport[2] = draw->viewportX + width;
        rend->viewport[3] = draw->viewportY + height;
    }
    if (dirty & (DIRTY_VIEWPORT | DIRTY_SCISSOR) && fpga->engine2d) {
        int x1 = draw->viewportX;
        int y1 = draw->viewportY;
        int x2 = draw->viewportX + draw->viewportWidth - 1;
        int y2 = draw->viewportY + draw->viewportHeight - 1;

        if (x1 < draw->clearX1)
            x1 = draw->clearX1;
        if (y1 < draw->clearY1)
            y1 = draw->clearY1;
        if (x2 > draw->clearX2)
            x2 = draw->clearX2;
        if (y2 > draw->clearY2)
            y2 = draw->clearY2;
        fpga_2dengine_set_clipping(rend->ctx, x1, y1, x2, y2);
    }
    if (dirty & DIRTY_SHADE_MODEL) {
        if (draw->shadeModel == GL_SMOOTH) {
            rend->smooth = 1;
        } else {
            rend->smooth = 0;
            rend->state &= ~STATE_SMOOTH;
        }
        rend->colorDirty = 1;
    }
    if (dirty & (DIRTY_SHADE_MODEL | DIRTY_BLEND)) {
        if (draw->blend && draw->color[3] < 0.99f) {
            if (draw->color[3] > 0.0f) {
                rend->state |= STATE_TRANSLUCENT;
                rend->discard = 0;
            } else {
                rend->state &= ~STATE_TRANSLUCENT;
                rend->discard = 1;
            }
        } else {
            rend->state &= ~STATE_TRANSLUCENT;
            rend->discard = 0;
        }
    }
    if (dirty & DIRTY_LIGHTING) {
        if (draw->lighting)
            rend->state |= STATE_LIGHTING;
        else
            rend->state &= ~STATE_LIGHTING;
    }
    if (dirty & DIRTY_CULL_FACE) {
        if (draw->cullFace)
            rend->state |= STATE_CULL_FACE;
        else
            rend->state &= ~STATE_CULL_FACE;
    }
    if (dirty & DIRTY_DEPTH) {
        if (target->depth && draw->depthTest == GL_TRUE) {
            rend->depthTest = 1;
            rend->state |= STATE_DEPTH_TEST;
            rend->depthLess = draw->depthFunc == GL_LESS;
        } else {
            rend->state &= ~STATE_DEPTH_TEST;
            rend->depthTest = 0;
            rend->depthLess = 0;
        }
        if (target->depth && draw->depthMask == GL_TRUE) {
            rend->depthWrite = 1;
            rend->state |= STATE_DEPTH_WRITE;
        } else {
            rend->depthWrite = 0;
            rend->depthLess = 0;
            rend->state &= ~STATE_DEPTH_WRITE;
        }
        rend->depthFunc = draw->depthFunc;
    }
    if (dirty & DIRTY_STENCIL) {
        if (target->stencil && draw->stencilTest == GL_TRUE) {
            rend->stencilTest = 1;
            rend->state |= STATE_STENCIL_TEST;
            rend->stencilZPass = draw->stencilZPass;
            rend->stencilZFail = draw->stencilZFail;
            rend->stencilFail = draw->stencilFail;
            rend->stencilRef = draw->stencilRef;
            rend->stencilMask = draw->stencilMask;
            rend->stencilWriteMask = draw->stencilWriteMask;
            rend->stencilFunc = draw->stencilFunc;
        } else {
            rend->stencilTest = 0;
            rend->state &= ~STATE_STENCIL_TEST;
        }
    }
    if (dirty & DIRTY_ALPHA_TEST) {
        if (draw->alphaTest) {
            rend->alphaTest = 1;
            rend->state |= STATE_ALPHA_TEST;
            rend->alphaRef = FIXED(draw->alphaRef);
            rend->alphaFunc = draw->alphaFunc;
        } else {
            rend->alphaTest = 0;
            rend->state &= ~STATE_ALPHA_TEST;
        }
    }
    if (dirty & (DIRTY_BLEND | DIRTY_LINE_SMOOTH)) {
        if (draw->blend == GL_TRUE) {
            rend->blend = 1;
            rend->blendSrc = draw->blendSrc;
            rend->blendDst = draw->blendDst;
            if (rend->blendSrc == GL_SRC_ALPHA && rend->blendDst == GL_ONE_MINUS_SRC_ALPHA)
                rend->state &= ~STATE_BLEND;
            else
                rend->state |= STATE_BLEND;
        } else {
            rend->blend = 0;
            rend->state &= ~STATE_BLEND;
        }
        if (draw->lineSmooth == GL_TRUE && draw->blend == GL_TRUE)
            rend->smoothLines = 1;
        else
            rend->smoothLines = 0;
    }
    if (dirty & DIRTY_LOGIC_OP) {
        if (draw->logicOp == GL_TRUE) {
            rend->state |= STATE_LOGIC_OP;
            rend->logicOp = 1;
            rend->logicOpMode = draw->logicOpMode;
        } else {
            rend->logicOp = 0;
            rend->state &= ~STATE_LOGIC_OP;
        }
    }
    if (rend->logicOp == 1)
        rend->blend = 0;
    if (dirty & DIRTY_COLOR_MASK) {
        unsigned r = draw->colorMask[0] == GL_TRUE ? 0xff : 0;
        unsigned g = draw->colorMask[1] == GL_TRUE ? 0xff : 0;
        unsigned b = draw->colorMask[2] == GL_TRUE ? 0xff : 0;
        unsigned a = draw->colorMask[3] == GL_TRUE ? 0xff : 0;

        if (r != 0xff || g != 0xff || b != 0xff || a != 0xff) {
            if (fpga->blitter888)
                rend->colorMask = a << 24 | r << 16 | g << 8 | b;
            else
                rend->colorMask = (a & 0x80) << 8 | (r & 0xf8) << 7 | (g & 0xf8) << 2 | b >> 3;
            rend->colorMasked = 1;
            rend->state |= STATE_COLOR_MASK;
        } else {
            rend->colorMasked = 0;
            rend->state &= ~STATE_COLOR_MASK;
        }
    }
    if (dirty & DIRTY_FOG) {
        if (draw->fog == GL_TRUE) {
            rend->fogRed = FIXED(draw->fogColor[0]);
            rend->fogGreen = FIXED(draw->fogColor[1]);
            rend->fogBlue = FIXED(draw->fogColor[2]);
            rend->fog = 1;
            rend->state |= STATE_FOG;
        } else {
            rend->fog = 0;
            rend->state &= ~STATE_FOG;
        }
    }
    if (dirty & DIRTY_TEXTURE) {
        if (draw->textureCount > 0) {
            rend->texture = 1;
            rend->state |= STATE_TEXTURE;
        } else {
            rend->texture = 0;
            rend->state &= ~STATE_TEXTURE;
        }
    }
    if (dirty & DIRTY_POLYGON_SMOOTH) {
        if (draw->polygonSmooth)
            rend->state |= STATE_POLYGON_SMOOTH;
        else
            rend->state &= ~STATE_POLYGON_SMOOTH;
    }
    if (fpga->engine2d && dirty & (DIRTY_MODELVIEW | DIRTY_PROJECTION)) {
        float *matrix = rend->matrix;

        matmul(matrix, draw->projection[draw->projectionDepth], draw->modelview[draw->modelviewDepth]);
        if (matrix[3] == 0.0f && matrix[7] == 0.0f && matrix[11] == 0.0f && matrix[15] == 1.0f && matrix[8] == 0.0f
            && matrix[9] == 0.0f)
            rend->affine = 1;
        else
            rend->affine = 0;
    }
    if (dirty & DIRTY_CULL_FLAGS) {
        if (draw->cullFlags & 1)
            rend->state |= STATE_CULL_1;
        else
            rend->state &= ~STATE_CULL_1;
        if (draw->cullFlags & 2)
            rend->state |= STATE_CULL_2;
        else
            rend->state &= ~STATE_CULL_2;
    }
    if (!rend->state) {
        if (rend->affine || rend->discard) {
            ops->triangleMode = MODE_TRANSFORMED;
            ops->lineMode = MODE_TRANSFORMED;
            ops->pointMode = MODE_TRANSFORMED;
        } else {
            ops->triangleMode = MODE_AFFINE;
            ops->lineMode = MODE_AFFINE;
            ops->pointMode = MODE_AFFINE;
        }
        accelerated = 1;
    } else {
        ops->triangleMode = MODE_SOFTWARE;
        ops->lineMode = MODE_SOFTWARE;
        ops->pointMode = MODE_SOFTWARE;
        if (rend->texture | rend->fog)
            span = SPAN_TEX_FOG;
        if ((rend->logicOp | rend->alphaTest | rend->stencilTest | rend->colorMasked)
            || (rend->depthTest && rend->depthLess != 1)) {
            span |= SPAN_COMPLEX;
        } else if (rend->blend) {
            if (rend->smoothLines) {
                if (!rend->smooth && rend->blendSrc == GL_SRC_ALPHA && rend->blendDst == GL_ONE_MINUS_SRC_ALPHA)
                    span |= SPAN_AA;
                else
                    span |= SPAN_COMPLEX;
            } else {
                span |= SPAN_COMPLEX;
            }
        }
        switch (span) {
        case 0:
            if (!(rend->state & ~STATE_NO_ENGINE))
                ops->span = rend->spanFlat;
            else
                ops->span = rend->spanBasic;
            break;
        case SPAN_TEX_FOG:
            ops->span = rend->spanTexFog;
            break;
        case SPAN_AA:
            ops->span = rend->spanAa;
            break;
        default:
            ops->span = rend->spanComplex;
            break;
        }
    }
    if (fpga->engine2d && accelerated && rend->colorDirty) {
        fpga_2dengine_update_color(rend);
        rend->colorDirty = 0;
    }
    if (fpga->debug) {
        unsigned state = rend->state;

        if (state != lastState) {
            lastState = state;
            if (ops->lineMode != MODE_SOFTWARE && ops->triangleMode != MODE_SOFTWARE)
                printf("\n# 2D accel: enabled\n");
            else
                printf("\n# 2D accel: lines %s, triangles %s, reason=0x%04x\n",
                       ops->lineMode == MODE_SOFTWARE ? "disabled" : "enabled",
                       ops->triangleMode == MODE_SOFTWARE ? "disabled" : "enabled", state);
        }
    }
    return 0;
}
