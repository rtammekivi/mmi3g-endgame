/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -Isrc/MMI3GApplication/xaclib */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c */

int xacGetStreetChunkCount(void) __asm__("FUN_0827e7f8");
int xacReadLong(const char *data) __asm__("FUN_08277f0a");

static inline int isOutside(int a, int b, int c)
{
    return a < b || a > c;
}

static inline int isBeyond(int a, int b)
{
    return a < 0 || a > b;
}

static inline int isNotIn(int a, int b)
{
    return a < 0 || a >= b;
}

static inline int isSet(unsigned value, int bit)
{
    return value >> bit & 1;
}

int xacIsLand(const char *data, int x, int y, int column, short row, short chunk) __asm__("FUN_0827fe84");
int xacIsLand(const char *data, int x, int y, int column, short row, short chunk)
{
    int size;
    int levels;
    int left;
    int bottom;
    int right;
    int top;
    int width;
    int height;
    int rows;
    int columns;
    int line;
    int cell;
    int i;
    int position;

    if (!data)
        return -1;
    if (chunk < 0 || chunk >= xacGetStreetChunkCount())
        return -1;
    size = xacReadLong(data + 16) - 36;
    if (size <= 0)
        return -1;
    levels = (short)(data[20] << 8 | (unsigned char)data[21]);
    left = xacReadLong(data + 24);
    bottom = xacReadLong(data + 28);
    right = xacReadLong(data + 32);
    top = xacReadLong(data + 36);
    rows = xacReadLong(data + 40);
    columns = xacReadLong(data + 44);
    width = xacReadLong(data + 48);
    height = xacReadLong(data + 52);
    if (column)
        x += column * width;
    if (row)
        y += row * height;
    if (isOutside(x, left, right) || isOutside(y, bottom, top))
        return 0;
    line = (x - left) / width;
    cell = (y - bottom) / height;
    if (isNotIn(line, rows) || isBeyond(cell, columns))
        return 0;
    data += 56;
    for (i = 0; i <= line; i++) {
        position = 0;
        while (position < columns) {
            unsigned entry;

            if (size <= 0)
                return -1;
            if (levels <= 1)
                return -1;
            entry = (unsigned char)data[0] << 8 | (unsigned char)data[1];
            data += 2;
            size -= 2;
            position += entry & 0x7fff;
            if (i == line)
                if (position > cell) {
                    if (isSet(entry, 15))
                        return 0;
                    return 1;
                }
        }
        if (position != columns)
            return -1;
    }
    return 0;
}
