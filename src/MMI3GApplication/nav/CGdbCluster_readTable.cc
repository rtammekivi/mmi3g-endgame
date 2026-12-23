/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CGHeapHandleD1Ev=0x080b8bec _ZN15SGdbClusterTileC1Ev=0x08cb3ab0 memmove=0x0804929c memset=0x0804b7cc */
#include "../hb/CGHydraContainerServer.h"
#include "atlasHeapObjects.h"
#include "CGdbDatabase.h"

extern "C" void *memmove(void *to, const void *from, unsigned size);
extern "C" void *memset(void *data, int value, unsigned size);

inline void *operator new(unsigned, void *data) throw()
{
    return data;
}

class CGdbReader {
public:
    CGdbReader(const char *data, int position) { open(data, position); }
    void open(const char *data, int position) __asm__("FUN_080b625e");
    int read() __asm__("FUN_080b611c");
    unsigned readLong() __asm__("FUN_080b615c");

    char readChar()
    {
        char value = *m_data++;
        m_position--;
        return value;
    }

private:
    const char *m_data;
    int m_position;
};

struct SGdbClusterContent {
    int m_0[6];
    char *m_data;
};

struct SGdbClusterSource {
    int m_0[47];
    SGdbClusterContent m_content;
};

extern const CGTraceInfo tableInfo __asm__("d_0981eda0");
extern const char falseCondition[] __asm__("s_0981e724");
extern const char indexText[] __asm__("s_0981e754");
extern const char layersText[] __asm__("s_0981e77c");
extern const char entryText[] __asm__("s_0981e7a0");

inline int areValid(int x, int y)
{
    return x >= 0 & y >= 0;
}

void CGdbCluster::readTable(SGdbClusterSource *const source)
{
    CGTraceScope scope(&tableInfo);
    m_count = m_capacity;
    m_loadedCount = m_capacity;
    if (m_extra)
        memmove(m_extra, source->m_content.m_data + m_capacity * m_database->blockSize(), (unsigned short)m_extraSize);
    CGdbReader reader(source->m_content.m_data, 0);
    int xMask = (1 << m_xShift) - 1;
    int yMask = (1 << m_yShift) - 1;
    char *end = this->end();
    int size = 1 << (m_xShift + m_yShift + m_indexKind);
    if (m_index) {
        if (m_index > reinterpret_cast<char *>(this) && m_index >= source->m_content.m_data + m_count * m_database->blockSize() && m_index + size <= end)
            memset(m_index, 0, size);
        else
            CGCHECK(2, &tableInfo, 352, falseCondition, (indexText));
    }
    if (m_layers) {
        if (m_layers > reinterpret_cast<char *>(this) && m_layers >= source->m_content.m_data + m_count * m_database->blockSize() && m_layers + size <= end)
            memset(m_layers, 0, size);
        else
            CGCHECK(2, &tableInfo, 366, falseCondition, (layersText));
    }
    m_baseCount = m_count;
    int errors = 0;
    for (int i = 0; i < m_count; i++) {
        SGdbClusterTile tile;
        CGdbReader &input = reader;
        tile.m_id = input.readLong();
        tile.m_widthShift = input.read();
        tile.m_heightShift = input.read();
        int isLayer = input.readChar() != 0;
        tile.m_column = input.readChar();
        if (m_database->tileKind() > 34)
            tile.m_isLocal = input.readChar();
        else
            tile.m_isLocal = 0;
        tile.m_position = input.readLong();
        tile.m_size = input.readLong();
        if (isLayer && i < m_baseCount)
            m_baseCount = i;
        tile.m_row = m_database->level(m_level)->kind();
        new (&m_tiles[i]) SGdbClusterTile;
        m_tiles[i] = tile;
        int x = tile.m_id & xMask;
        int y = (unsigned)tile.m_id >> 16 & yMask;
        int width = 1 << tile.m_widthShift;
        int height = 1 << tile.m_heightShift;
        if (areValid(x, y) && x + width <= 1 << m_xShift && y + height <= 1 << m_yShift) {
            for (int column = x; column < x + width; column++)
                for (int row = y; row < y + height; row++)
                    setTileAt(column, row, i, isLayer);
        } else if (errors < 3) {
            errors++;
            CGTRACE(2, &tableInfo, (entryText, m_level, m_column, m_row, m_xShift, m_yShift, i, tile.m_id));
        }
    }
}
