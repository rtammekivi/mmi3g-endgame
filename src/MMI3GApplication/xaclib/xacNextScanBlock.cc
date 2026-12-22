/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rtti -fno-optimize-sibling-calls */

typedef struct {
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
} SXacBox;

typedef struct {
    char m_reserved0[24];
    short m_index;
    short m_layer;
    short m_count;
    short m_blocks[18];
    char m_hasFilter;
} SXacBlockScan;

typedef struct {
    int m_reserved0;
    unsigned char m_layers;
} SXacLayerMask;

int xacNextLayerBlock(short *index, short *layer, short *count, void *blocks,
                      const SXacBox *box) __asm__("FUN_08280e54");
const char *xacGetChunk(int number, int kind) __asm__("FUN_08eb3d0c");
int xacIsBoxEmpty(const char *chunk, int left, int bottom, int right, int top, int number) __asm__("FUN_082800b8");
int xacNextScanBlock(SXacLayerMask *mask, SXacBlockScan *scan, const SXacBox *box) __asm__("FUN_08270ec8");

int xacNextScanBlock(SXacLayerMask *mask, SXacBlockScan *scan, const SXacBox *box)
{
    int result;
    const char *chunk;

    while (1) {
        result = xacNextLayerBlock(&scan->m_index, &scan->m_layer, &scan->m_count, scan->m_blocks, box);
        if (result)
            return result;
        if (!(mask->m_layers >> scan->m_layer & 1))
            continue;
        if (!box)
            break;
        if (!scan->m_hasFilter)
            break;
        chunk = xacGetChunk(scan->m_index, 6);
        if (xacIsBoxEmpty(chunk, box->m_left, box->m_bottom, box->m_right, box->m_top, scan->m_index))
            break;
        scan->m_layer = 4;
    }
    scan->m_count--;
    return 2;
}
