/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c */
#include "CGHydraScope.h"

struct SRawRouteSource {
    int m_0[4];
    unsigned m_size;
    int m_20[4];
    const char *m_data;
};

class CGdbReader {
public:
    void open(const char *data, int position) __asm__("FUN_080b625e");
    void reopen(const char *data, int position) __asm__("FUN_080b6264");
    int read() __asm__("FUN_080b611c");
    int readLong() __asm__("FUN_080b615c");
    void skip(int size)
    {
        m_data += size;
        m_position -= size;
    }

private:
    const char *m_data;
    int m_position;
};

enum {
    RAW_ROUTE_MAGIC = 0x19022002
};

int isRawRoutePoint(SRawRouteSource *const &source, int x, int y) __asm__("FUN_08ca9e60");

inline int isOther(int major, int minor)
{
    return (major != 1) | (minor != 1);
}

inline int isBelow(int x, int y, int left, int bottom)
{
    return left > x | bottom > y;
}

inline int isBeyond(int x, int y, int right, int top)
{
    return x >= right | y >= top;
}

inline int isNegative(int first, int second)
{
    return first < 0 | second < 0;
}

inline int hasMore(int count, int position, int column)
{
    return count > 0 & position <= column;
}

inline void readRect(CGdbReader &reader, int &left, int &bottom, int &right, int &top)
{
    left = reader.readLong();
    bottom = reader.readLong();
    right = reader.readLong();
    top = reader.readLong();
}

int isRawRoutePoint(SRawRouteSource *const &source, int x, int y)
{
    CGHydraScope scope;
    CGdbReader reader;
    reader.open(source->m_data, 0);
    if (reader.readLong() != RAW_ROUTE_MAGIC)
        return -1;
    int major = reader.read();
    int minor = reader.read();
    if (isOther(major, minor))
        return -1;
    int left;
    int bottom;
    int right;
    int top;
    readRect(reader, left, bottom, right, top);
    if (isBelow(x, y, left, bottom) || isBeyond(x, y, right, top))
        return 0;
    int width = reader.readLong();
    int height = reader.readLong();
    int columns = reader.read();
    int rows = reader.read();
    if (isBeyond(0, 0, columns, rows))
        return -1;
    int column = (x - left) / width;
    int row = (y - bottom) / height;
    if (isNegative(column, row) || isBeyond(column, row, columns, rows))
        return -1;
    reader.skip(row * 2);
    int first = reader.read();
    int count = reader.read() - first;
    if (isNegative(first, count) || (unsigned)((first + count) * 2) >= source->m_size)
        return -1;
    reader.reopen(source->m_data + first * 2, 0);
    int position = 0;
    int isInside = 1;
    for (int i = count; hasMore(i, position, column); i--) {
        position += reader.read();
        isInside = 1 - isInside;
    }
    return column < position ? isInside : 1 - isInside;
}
