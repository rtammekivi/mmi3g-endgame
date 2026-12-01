#ifndef VG_H
#define VG_H

typedef void *VGHandle;
typedef VGHandle VGPath;
typedef VGHandle VGPaint;

#define VG_ILLEGAL_ARGUMENT_ERROR 0x1001
#define VG_OUT_OF_MEMORY_ERROR 0x1002

#define VG_MATRIX_MODE 0x1100
#define VG_FILL_RULE 0x1101
#define VG_IMAGE_QUALITY 0x1102
#define VG_BLEND_MODE 0x1104
#define VG_IMAGE_MODE 0x1105
#define VG_RENDERING_QUALITY 0x1103
#define VG_SCISSOR_RECTS 0x1106
#define VG_STROKE_LINE_WIDTH 0x1110
#define VG_STROKE_CAP_STYLE 0x1111
#define VG_STROKE_JOIN_STYLE 0x1112
#define VG_STROKE_MITER_LIMIT 0x1113
#define VG_STROKE_DASH_PATTERN 0x1114
#define VG_STROKE_DASH_PHASE 0x1115
#define VG_TILE_FILL_COLOR 0x1120
#define VG_CLEAR_COLOR 0x1121
#define VG_MASKING 0x1130
#define VG_SCISSORING 0x1131
#define VG_PIXEL_LAYOUT 0x1140
#define VG_FILTER_FORMAT_LINEAR 0x1150
#define VG_FILTER_FORMAT_PREMULTIPLIED 0x1151
#define VG_FILTER_CHANNEL_MASK 0x1152
#define VG_MAX_DASH_COUNT 0x1161
#define VG_MAX_COLOR_RAMP_STOPS 0x1164

#define VG_RENDERING_QUALITY_BETTER 0x1202
#define VG_MATRIX_PATH_USER_TO_SURFACE 0x1400
#define VG_MATRIX_FILL_PAINT_TO_USER 0x1402
#define VG_MATRIX_STROKE_PAINT_TO_USER 0x1403
#define VG_CAP_BUTT 0x1700
#define VG_JOIN_MITER 0x1800
#define VG_EVEN_ODD 0x1900
#define VG_PATH_NUM_COORDS 0x1605
#define VG_PAINT_TYPE 0x1a00
#define VG_PAINT_COLOR_RAMP_SPREAD_MODE 0x1a02
#define VG_PAINT_COLOR_RAMP_STOPS 0x1a03
#define VG_PAINT_LINEAR_GRADIENT 0x1a04
#define VG_PAINT_RADIAL_GRADIENT 0x1a05
#define VG_PAINT_TYPE_COLOR 0x1b00
#define VG_PAINT_TYPE_LINEAR_GRADIENT 0x1b01
#define VG_PAINT_TYPE_RADIAL_GRADIENT 0x1b02
#define VG_COLOR_RAMP_SPREAD_PAD 0x1c00

#define VG_STROKE_PATH 1
#define VG_FILL_PATH 2

extern int vgGetError(void) __asm__("FUN_00027480");
extern void vgSetf(int type, float value) __asm__("FUN_000274cc");
extern void vgSeti(int type, int value) __asm__("FUN_00027560");
extern void vgSetiv(int type, int count, const int *values) __asm__("FUN_000275f4");
extern void vgSetfv(int type, int count, const float *values) __asm__("FUN_000276a0");
extern float vgGetf(int type) __asm__("FUN_0002774c");
extern int vgGeti(int type) __asm__("FUN_000277f4");
extern void vgGetiv(int type, int count, int *values) __asm__("FUN_00027890");
extern void vgGetfv(int type, int count, float *values) __asm__("FUN_00027930");
extern int vgGetVectorSize(int type) __asm__("FUN_000279d0");
extern int vgGetParameteri(VGHandle object, int type) __asm__("FUN_00027b98");
extern void vgGetParameterfv(VGHandle object, int type, int count, float *values) __asm__("FUN_00027c5c");
extern void vgSetParameteri(VGHandle object, int type, int value) __asm__("FUN_00027d14");
extern void vgSetParameterfv(VGHandle object, int type, int count, const float *values) __asm__("FUN_00027d90");
extern int vgGetParameterVectorSize(VGHandle object, int type) __asm__("FUN_00027e10");
extern void vgLoadIdentity(void) __asm__("FUN_00027f84");
extern void vgLoadMatrix(const float *m) __asm__("FUN_00028000");
extern void vgMultMatrix(const float *m) __asm__("FUN_000281b8");
extern void vgClear(int x, int y, int width, int height) __asm__("FUN_00028390");
extern VGPath vgCreatePath(int format, int datatype, float scale, float bias, int segments, int coords,
    int caps) __asm__("FUN_00028618");
extern void vgDestroyPath(VGPath path) __asm__("FUN_00028830");
extern void vgAppendPathData(VGPath path, int n, const unsigned char *segments, const void *data)
    __asm__("FUN_00028964");
extern void vgModifyPathCoords(VGPath path, int start, int n, const void *data) __asm__("FUN_00028b38");
extern void vgClearPath(VGPath path, int caps) __asm__("FUN_0002878c");
extern void vgRemovePathCapabilities(VGPath path, int caps) __asm__("FUN_000288c4");
extern float vgPathLength(VGPath path, int start, int n) __asm__("FUN_000295a8");
extern void vgPointAlongPath(VGPath path, int start, int n, float distance, float *x, float *y, float *tx, float *ty)
    __asm__("FUN_00029704");
extern void vgPathBounds(VGPath path, float *minX, float *minY, float *width, float *height) __asm__("FUN_00029934");
extern void vgDrawPath(VGPath path, int modes) __asm__("FUN_00028cbc");
extern VGPaint vgCreatePaint(void) __asm__("FUN_00029b24");
extern void vgDestroyPaint(VGPaint paint) __asm__("FUN_00029bd0");
extern void vgSetPaint(VGPaint paint, int modes) __asm__("FUN_00029c64");
extern VGPaint vgGetPaint(int mode) __asm__("FUN_00029d80");
extern void vgSetColor(VGPaint paint, unsigned rgba) __asm__("FUN_00029df4");
extern unsigned vgGetColor(VGPaint paint) __asm__("FUN_00029f1c");
extern int vguLine(VGPath path, float x0, float y0, float x1, float y1) __asm__("FUN_0003e178");
extern int vguPolygon(VGPath path, const float *points, int count, int closed) __asm__("FUN_0003e220");
extern int vguRect(VGPath path, float x, float y, float width, float height) __asm__("FUN_0003e334");
extern int vguRoundRect(VGPath path, float x, float y, float width, float height, float arcWidth, float arcHeight)
    __asm__("FUN_0003e42c");
extern int vguEllipse(VGPath path, float cx, float cy, float width, float height) __asm__("FUN_0003e604");

#endif
