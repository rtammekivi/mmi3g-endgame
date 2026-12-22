/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 _ZN14CNavSearchAreaC1Ev=0x08301d74 */
#pragma interface

struct CNavTilePoint {
    int m_x;
    int m_y;
};

class CNavSearchArea {
public:
    CNavSearchArea();
    void extend(const CNavSearchArea &other) __asm__("FUN_08f26e50");
    bool contains(int x, int y) const __asm__("FUN_08cd1464");
    int isValid() const __asm__("FUN_08ccb49c");
    int minX() const { return m_minX; }
    int minY() const { return m_minY; }
    int maxX() const { return m_maxX; }
    int maxY() const { return m_maxY; }

private:
    int m_0;
    int m_4;
    int m_minX;
    int m_minY;
    int m_maxX;
    int m_maxY;
};

union CNavTileEntryKey {
    struct {
        int m_category;
        int m_id;
    } m_part;
    long long m_value;
};

struct CNavTileEntry {
    int m_0[8];
    CNavTileEntryKey m_key;
};

class CNavTileReader {
public:
    enum {
        ENTRY_POINT = 36
    };

    int next() __asm__("FUN_08cc8800");
    const CNavTilePoint &position() const __asm__("FUN_0822c408");
    const char *text() __asm__("FUN_08ccaf60");
    const char *attributes() __asm__("FUN_0822c3dc");
    int entryType() const { return m_entryType; }
    int entryCount() const { return m_entryCount; }
    int category() const { return m_entry.m_key.m_part.m_category; }
    int id() const { return m_entry.m_key.m_part.m_id; }

private:
    int m_0[267];
    int m_entryType;
    int m_1072[238];
    int m_entryCount;
    int m_2028[4];
    CNavTileEntry m_entry;
};

class INavTileVisitor {
public:
    virtual int visit(const char *attributes, const char *text, int x, int y, int category, int id, CNavTileReader &reader) = 0;
    virtual int isActive() = 0;
};

struct CNavSearchCounters {
    int m_0[13];
    int m_tiles;
    int m_hits;
};

class CNavAreaTileSearch {
public:
    void search(const CNavSearchArea *areas, int count, INavTileVisitor *visitor) __asm__("FUN_08f2ac50");

private:
    int openTile(int x, int y, bool first, CNavSearchArea &tile) __asm__("FUN_08f2a524");

    int m_0;
    CNavTileReader m_reader;
    int m_2088[109];
    int m_category;
    int m_2528;
    int m_readsText;
    int m_2536[5];
    CNavSearchCounters m_counters;
};

void CNavAreaTileSearch::search(const CNavSearchArea *areas, int count, INavTileVisitor *visitor)
{
    if (count <= 0)
        return;
    CNavSearchArea bounds(areas[0]);
    for (int i = 1; i < count; i++)
        bounds.extend(areas[i]);
    int y = bounds.minY();
    while (y < bounds.maxY()) {
        int nextY = bounds.maxY();
        int x = bounds.minX();
        while (x < bounds.maxX()) {
            CNavSearchArea tile;
            if (!openTile(x, y, x == bounds.minX(), tile))
                break;
            if (tile.minY() == y || y == bounds.minY()) {
                m_counters.m_tiles++;
                for (int entry = 0, entries = m_reader.entryCount(); entry < entries && visitor->isActive(); entry++) {
                    if (!m_reader.next() || m_reader.entryType() != CNavTileReader::ENTRY_POINT)
                        break;
                    if (m_reader.category() == m_category) {
                        int area = 0;
                        while (area < count && !areas[area].contains(m_reader.position().m_x, m_reader.position().m_y))
                            area++;
                        if (area < count) {
                            m_counters.m_hits++;
                            const char *text = 0;
                            if (m_readsText)
                                text = m_reader.text();
                            if (!visitor->visit(m_reader.attributes(), text, m_reader.position().m_x, m_reader.position().m_y, m_reader.category(), m_reader.id(), m_reader))
                                break;
                        }
                    }
                }
            }
            if (!tile.isValid())
                break;
            if (nextY > tile.maxY())
                nextY = tile.maxY();
            x = tile.maxX();
        }
        y = nextY;
    }
}
