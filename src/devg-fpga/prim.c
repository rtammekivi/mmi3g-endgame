#include "fpga.h"

#define CLIP_MIN -512.0f
#define CLIP_MAX 2048.0f
#define EDGE_LEFT 0
#define EDGE_RIGHT 1
#define EDGE_TOP 2
#define EDGE_BOTTOM 3
#define CLIP_NODES 9
#define FIXED(value) ((int)((value) * 65536.0f))
#define FIXED_ROUND(value) (((value) + 0x7fff) >> 16)
#define PRIM_POINTS 0
#define PRIM_LINES 1
#define PRIM_LINE_LOOP 2
#define PRIM_LINE_STRIP 3
#define PRIM_TRIANGLES 4
#define PRIM_TRIANGLE_STRIP 5
#define PRIM_TRIANGLE_FAN 6
#define VERTEX_Z_ZERO 1
#define VERTEX_W_ONE 2

typedef struct clip_node {
    struct clip_node *prev;
    struct clip_node *next;
    vertex_t vertex;
    int outside;
    int clipped;
} clip_node_t;

static int clip_code(float x, float y)
{
    int code = 0;

    if (x < CLIP_MIN)
        code = 1 << EDGE_LEFT;
    if (x > CLIP_MAX)
        code |= 1 << EDGE_RIGHT;
    if (y < CLIP_MIN)
        code |= 1 << EDGE_TOP;
    if (y > CLIP_MAX)
        code |= 1 << EDGE_BOTTOM;
    return code;
}

static void clip_edge(unsigned edge, vertex_t *a, vertex_t *b)
{
    float ax = a->x;
    float ay = a->y;
    float bx = b->x;
    float by = b->y;
    float t;

    switch (edge) {
    case EDGE_LEFT:
        t = (CLIP_MIN - ax) / (bx - ax);
        a->x = CLIP_MIN;
        a->y += t * (by - ay);
        break;
    case EDGE_RIGHT:
        t = (CLIP_MAX - ax) / (bx - ax);
        a->x = CLIP_MAX;
        a->y += t * (by - ay);
        break;
    case EDGE_TOP:
        t = (CLIP_MIN - ay) / (by - ay);
        a->x += t * (bx - ax);
        a->y = CLIP_MIN;
        break;
    case EDGE_BOTTOM:
        t = (CLIP_MAX - ay) / (by - ay);
        a->x += t * (bx - ax);
        a->y = CLIP_MAX;
        break;
    }
}

void fpga_3d_draw_triangle(rend_ctx_t *rend, vertex_t *a, vertex_t *b, vertex_t *c)
{
    clip_node_t nodes[CLIP_NODES];
    clip_node_t *head;
    clip_node_t *node;
    clip_node_t *added;
    int count;
    int used;
    int first;
    int plane;
    int outside;

    if (!(a->clip | b->clip | c->clip)) {
        fpga_2dengine_draw_triangle(rend->ctx, a->x, a->y, b->x, b->y, c->x, c->y);
        return;
    }
    if (a->clip & b->clip & c->clip)
        return;
    count = 3;
    used = 3;
    head = added = &nodes[0];
    nodes[0].next = &nodes[1];
    nodes[1].next = &nodes[2];
    nodes[2].next = &nodes[0];
    nodes[0].prev = &nodes[2];
    nodes[1].prev = &nodes[0];
    nodes[2].prev = &nodes[1];
    nodes[0].vertex.x = a->x;
    nodes[0].vertex.y = a->y;
    nodes[0].vertex.clip = a->clip;
    nodes[1].vertex.x = b->x;
    nodes[1].vertex.y = b->y;
    nodes[1].vertex.clip = b->clip;
    nodes[2].vertex.x = c->x;
    nodes[2].vertex.y = c->y;
    nodes[2].vertex.clip = c->clip;
    nodes[0].clipped = nodes[1].clipped = nodes[2].clipped = 0;
    for (plane = 0; plane < 4; plane++) {
        outside = 0;
        first = 1;
        for (node = head;; node = node->next) {
            vertex_t *vertex;

            if (!first) {
                if (node == head)
                    break;
            } else {
                first = 0;
            }
            vertex = &node->vertex;
            node->outside = 0;
            switch ((unsigned)plane) {
            case EDGE_BOTTOM:
                if (vertex->y > CLIP_MAX)
                    node->outside = 1;
                break;
            case EDGE_TOP:
                if (vertex->y < CLIP_MIN)
                    node->outside = 1;
                break;
            case EDGE_RIGHT:
                if (vertex->x > CLIP_MAX)
                    node->outside = 1;
                break;
            case EDGE_LEFT:
                if (vertex->x < CLIP_MIN)
                    node->outside = 1;
                break;
            }
            if (node->outside)
                outside = 1;
        }
        if (!outside)
            continue;
        first = 1;
        for (node = head;; node = node->next) {
            int nextOutside, prevOutside;

            if (!first) {
                if (node == head)
                    break;
            } else {
                first = 0;
            }
            if (!node->outside)
                continue;
            nextOutside = node->next->outside;
            prevOutside = node->prev->outside;
            if (nextOutside && prevOutside) {
                if (node == head) {
                    head = node->next;
                    first = 1;
                }
                node->prev->next = node->next;
                node->next->prev = node->prev;
                count--;
                if (count <= 2)
                    return;
            } else {
                added = NULL;
                if (!nextOutside && !prevOutside) {
                    added = &nodes[used++];
                    added->next = node->next;
                    added->prev = node;
                    node->next->prev = added;
                    node->next = added;
                    count++;
                    added->vertex.x = node->vertex.x;
                    added->vertex.y = node->vertex.y;
                    added->vertex.clip = node->vertex.clip;
                }
                if (!nextOutside) {
                    clip_node_t *target = added ? added : node;

                    clip_edge(plane, &target->vertex, &target->next->vertex);
                    target->outside = 0;
                    target->clipped = 1;
                }
                if (!prevOutside) {
                    clip_edge(plane, &node->vertex, &node->prev->vertex);
                    node->outside = 0;
                    node->clipped = 1;
                }
                if (added)
                    node = added;
            }
        }
    }
    node = head->next;
    while (count > 2) {
        vertex_t *second = &node->vertex;
        vertex_t *third = &node->next->vertex;

        fpga_2dengine_draw_triangle(rend->ctx, head->vertex.x, head->vertex.y, second->x, second->y, third->x, third->y);
        node = node->next;
        count--;
    }
}

void fpga_3d_draw_aa_line(rend_ctx_t *rend, vertex_t *a, vertex_t *b)
{
    vertex_t clippedA, clippedB;
    int codeA, codeB, code;
    int which;

    if (!(a->clip | b->clip)) {
        fpga_2dengine_draw_aa_line(rend->ctx, a->x, a->y, b->x, b->y);
        return;
    }
    if (a->clip & b->clip)
        return;
    codeA = a->clip & 15;
    codeB = b->clip & 15;
    clippedA.x = a->x;
    clippedA.y = a->y;
    clippedA.clip = a->clip;
    clippedB.x = b->x;
    clippedB.y = b->y;
    clippedB.clip = b->clip;
    for (;;) {
        vertex_t *inside, *outside;

        if (!(codeA | codeB))
            break;
        if (codeA & codeB)
            return;
        if (codeA) {
            which = 1;
            code = codeA;
            outside = &clippedA;
            inside = &clippedB;
        } else {
            which = 2;
            code = codeB;
            outside = &clippedB;
            inside = &clippedA;
        }
        if (code & 1 << EDGE_LEFT)
            clip_edge(EDGE_LEFT, outside, inside);
        else if (code & 1 << EDGE_RIGHT)
            clip_edge(EDGE_RIGHT, outside, inside);
        else if (code & 1 << EDGE_TOP)
            clip_edge(EDGE_TOP, outside, inside);
        else if (code & 1 << EDGE_BOTTOM)
            clip_edge(EDGE_BOTTOM, outside, inside);
        if (which == 1)
            codeA = clip_code(outside->x, outside->y);
        else
            codeB = clip_code(outside->x, outside->y);
    }
    fpga_2dengine_draw_aa_line(rend->ctx, clippedA.x, clippedA.y, clippedB.x, clippedB.y);
}

void fpga_3d_draw_triangle_preclipped(rend_ctx_t *rend, vertex_t *a, vertex_t *b, vertex_t *c)
{
    fpga_2dengine_draw_triangle(rend->ctx, a->x, a->y, b->x, b->y, c->x, c->y);
}

void fpga_3d_draw_aa_line_preclipped(rend_ctx_t *rend, vertex_t *a, vertex_t *b)
{
    fpga_2dengine_draw_aa_line(rend->ctx, a->x, a->y, b->x, b->y);
}

void fpga_3d_prim_begin(rend_ctx_t *rend, int prim, int count, unsigned flags)
{
    draw3d_ctx_t *draw = rend->draw;

    rend->vertexCount = 0;
    rend->current = 0;
    rend->last = -1;
    rend->beforeLast = -2;
    rend->prim = prim;
    rend->vertexFlags = flags;
    if (rend->affine && flags & VERTEX_Z_ZERO && flags & VERTEX_W_ONE)
        rend->flat = 1;
    else
        rend->flat = 0;
    if (prim == PRIM_POINTS)
        fpga_3d_span_prepare(rend);
    else if (prim == PRIM_LINES && (!draw->blend || !draw->lineSmooth))
        fpga_3d_span_prepare(rend);
}

void fpga_3d_draw_line(rend_ctx_t *rend, vertex_t *a, vertex_t *b)
{
    draw3d_ctx_t *draw = rend->draw;
    span_t span;
    span_func_t func = rend->spanFlat;
    int steepless;
    int step;
    int minX, maxX;
    int ax, ay, bx, by;
    int dx, dy, absX, absY;
    int x, y, endY, nextX, width;
    int swapped;

    if (draw->blend == 1 && draw->lineSmooth == 1) {
        if (draw->ops.lineMode == 4)
            fpga_3d_draw_aa_line_preclipped(rend, a, b);
        else
            fpga_3d_draw_aa_line(rend, a, b);
        return;
    }
    minX = draw->clearX1;
    maxX = draw->clearX2 + 1;
    ax = FIXED(a->x);
    ay = FIXED(a->y);
    bx = FIXED(b->x);
    by = FIXED(b->y);
    span.coverage = 0;
    swapped = 0;
    if (b->y < a->y) {
        vertex_t *vertex;
        int t;

        t = ax;
        ax = bx;
        bx = t;
        t = ay;
        ay = by + 1;
        by = t + 1;
        vertex = a;
        a = b;
        b = vertex;
        swapped = 1;
    }
    dx = bx - ax;
    absX = abs(dx);
    dy = by - ay;
    absY = abs(dy);
    if (absX >= absY) {
        if (absX == 0)
            return;
        steepless = 1;
        x = ax >> 16;
        y = ay >> 16;
        endY = by >> 16;
    } else {
        if (absY == 0)
            return;
        steepless = 0;
        x = ax >> 16;
        if (swapped) {
            y = FIXED_ROUND(ay);
            endY = FIXED_ROUND(by);
        } else {
            y = ay >> 16;
            endY = by >> 16;
        }
    }
    span.red = FIXED(draw->color[0]);
    span.green = FIXED(draw->color[1]);
    span.blue = FIXED(draw->color[2]);
    span.alpha = FIXED(draw->color[3]);
    span.colors = 0;
    if (absY >> 16 == 0) {
        endY = y + 1;
        step = ((bx >> 16) - x) << 16;
    } else {
        step = (float)dx * 65536.0f / (float)dy;
    }
    for (; y < endY; y++) {
        ax += step;
        if (y > draw->clearY2)
            break;
        nextX = bx >> 16;
        if (y != endY - 1)
            nextX = ax >> 16;
        width = 1;
        if (steepless) {
            width = nextX - x;
            if (nextX < x) {
                width = x - nextX;
                x = x - width + 1;
            }
            if (width == 0)
                width = 1;
        }
        if (y >= draw->clearY1 && x <= maxX && x + width > minX) {
            if (x + width > maxX)
                width = maxX - x;
            if (x < minX) {
                width -= minX - x;
                x = minX;
            }
            func(rend, x, rend->target->height - y - 1, width, &span);
        }
        x = nextX;
    }
}

void fpga_3d_prim_end(rend_ctx_t *rend)
{
    if (rend->prim == PRIM_LINE_LOOP && rend->vertexCount > 2 && !rend->discard)
        fpga_3d_draw_line(rend, &rend->ring[rend->last], &rend->first);
}

void fpga_3d_draw_points(rend_ctx_t *rend, vertex_t *vertex, int count)
{
    span_t span;
    span_func_t func = rend->spanFlat;
    draw3d_ctx_t *draw = rend->draw;
    int height = rend->target->height - 1;

    span.red = FIXED(draw->color[0]);
    span.green = FIXED(draw->color[1]);
    span.blue = FIXED(draw->color[2]);
    span.alpha = FIXED(draw->color[3]);
    span.colors = 0;
    while (count--) {
        int x = vertex->x;
        int y = vertex->y;

        if (x < draw->clearX1 || x > draw->clearX2 || y < draw->clearY1 || y > draw->clearY2) {
            vertex++;
            continue;
        }
        func(rend, x, height - y, 1, &span);
        vertex++;
    }
}

static inline void transform2(const rend_ctx_t *rend, float x, float y, float *out)
{
    const float *matrix = rend->matrix;
    float tx = matrix[0] * x + matrix[4] * y + matrix[12];
    float ty = matrix[1] * x + matrix[5] * y + matrix[13];

    out[0] = tx * rend->viewport[0] + rend->viewport[2];
    out[1] = ty * rend->viewport[1] + rend->viewport[3];
}

static inline void transform4(const rend_ctx_t *rend, float x, float y, float z, float w, float *out)
{
    const float *matrix = rend->matrix;
    float tx = matrix[0] * x + matrix[4] * y + matrix[8] * z + matrix[12] * w;
    float ty = matrix[1] * x + matrix[5] * y + matrix[9] * z + matrix[13] * w;
    float tw = matrix[3] * x + matrix[7] * y + matrix[11] * z + matrix[15] * w;

    if (tw != 1.0f && tw != 0.0f) {
        tw = 1.0f / tw;
        tx *= tw;
        ty *= tw;
    }
    out[0] = tx * rend->viewport[0] + rend->viewport[2];
    out[1] = ty * rend->viewport[1] + rend->viewport[3];
}

void fpga_3d_send_vertices(rend_ctx_t *rend, int count)
{
    vertex_queue_t *queue = rend->queue;
    float out[2];
    int i;
    int code;
    float x, y;

    if (rend->discard)
        return;
    for (i = 0; i < count; i++) {
        if (rend->flat) {
            transform2(rend, queue->vertices[0][i], queue->vertices[1][i], out);
        } else {
            float z = rend->vertexFlags & VERTEX_Z_ZERO ? 0.0f : queue->vertices[2][i];
            float w = rend->vertexFlags & VERTEX_W_ONE ? 1.0f : queue->vertices[3][i];

            transform4(rend, queue->vertices[0][i], queue->vertices[1][i], z, w, out);
        }
        rend->ring[rend->current].x = x = out[0];
        rend->ring[rend->current].y = y = out[1];
        code = clip_code(x, y);
        rend->ring[rend->current].clip = code;
        if (rend->vertexCount == 0)
            rend->first = rend->ring[rend->current];
        if (rend->prim == PRIM_POINTS) {
            fpga_3d_draw_points(rend, &rend->ring[rend->current], 1);
        } else if (rend->prim == PRIM_LINES) {
            if (rend->vertexCount % 2 == 1)
                fpga_3d_draw_line(rend, &rend->ring[rend->last], &rend->ring[rend->current]);
        } else if (rend->prim == PRIM_LINE_LOOP || rend->prim == PRIM_LINE_STRIP) {
            if (rend->vertexCount > 0)
                fpga_3d_draw_line(rend, &rend->ring[rend->last], &rend->ring[rend->current]);
        } else if (rend->prim == PRIM_TRIANGLES) {
            if (rend->vertexCount % 3 == 2)
                fpga_3d_draw_triangle(rend, &rend->ring[rend->beforeLast], &rend->ring[rend->last],
                                      &rend->ring[rend->current]);
        } else if (rend->prim == PRIM_TRIANGLE_FAN) {
            if (rend->vertexCount > 1)
                fpga_3d_draw_triangle(rend, &rend->first, &rend->ring[rend->last], &rend->ring[rend->current]);
        } else if (rend->prim == PRIM_TRIANGLE_STRIP) {
            if (rend->vertexCount > 1)
                fpga_3d_draw_triangle(rend, &rend->ring[rend->beforeLast], &rend->ring[rend->last],
                                      &rend->ring[rend->current]);
        }
        rend->current = (rend->current + 1) % 4;
        rend->last = (rend->last + 1) % 4;
        rend->beforeLast = (rend->beforeLast + 1) % 4;
        rend->vertexCount++;
    }
}
