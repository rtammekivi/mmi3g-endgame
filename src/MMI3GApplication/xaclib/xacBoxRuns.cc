/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c */

unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
int xacGetStreetChunkCount(void) __asm__("FUN_0827e7f8");
int xacGetLayerBox(int index, int layer, int *left, int *top, int *right, int *bottom) __asm__("FUN_08ea3f8c");
int xacIsBoxEmpty(const char *chunk, int left, int bottom, int right, int top, short number) __asm__("FUN_082800b8");

static inline int notNegative(int value)
{
    return value < 0 ? 0 : value;
}

int xacIsBoxEmpty(const char *chunk, const int left, const int bottom, const int right, int top, const short number)
{
    int maxX, maxY, minX, minY;
    int size, originX, originY, endX, endY, height, width, rows, columns;
    int firstRow, lastRow, firstColumn, lastColumn, row;
    const char *data;

    if (number < 0 || number >= xacGetStreetChunkCount())
        return -1;
    if (xacGetLayerBox(number, 1, &minX, &minY, &maxX, &maxY))
        return -1;
    if (right < minX || left > maxX || top < minY || bottom > maxY)
        return 0;
    if (!chunk)
        return -1;
    size = xacReadLong(chunk + 16) - 36;
    if (size <= 0)
        return -1;
    originX = xacReadLong(chunk + 24);
    originY = xacReadLong(chunk + 28);
    endX = xacReadLong(chunk + 32);
    endY = xacReadLong(chunk + 36);
    rows = xacReadLong(chunk + 40);
    columns = xacReadLong(chunk + 44);
    height = xacReadLong(chunk + 48);
    width = xacReadLong(chunk + 52);
    if ((originX > right || left > endX) != 0 || (originY > top || bottom > endY) != 0)
        return 0;
    firstRow = left - originX;
    firstRow = (firstRow < 0 ? 0 : firstRow) / height;
    lastRow = (right - originX) / height;
    if (lastRow >= rows)
        lastRow = rows - 1;
    data = chunk + 56;
    firstColumn = bottom - originY;
    firstColumn = (firstColumn < 0 ? 0 : firstColumn) / width;
    lastColumn = (top - originY) / width;
    for (row = 0; row <= lastRow; row++) {
        int isPassed = 0;
        int column = 0;
        while (column < columns) {
            int run;
            if (size <= 0)
                return -1;
            run = (unsigned char)data[0] << 8 | (unsigned char)data[1];
            data += 2;
            size -= 2;
            column += run & 0x7fff;
            if ((row >= firstRow && row <= lastRow) != 0) {
                if (column > firstColumn && !isPassed) {
                    if (!(run >> 15 & 1))
                        return 1;
                }
                if (column > lastColumn)
                    isPassed = 1;
            }
        }
        if (column != columns)
            return -1;
    }
    return 0;
}
