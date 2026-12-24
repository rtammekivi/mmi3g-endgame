#ifndef CGTMCEVENT_H
#define CGTMCEVENT_H

#pragma interface

struct CGTmcTileUse {
    bool operator>(const CGTmcTileUse &other) const __asm__("FUN_093498e8");
    bool operator==(const CGTmcTileUse &other) const __asm__("FUN_0934991c");

    unsigned m_tile;
    unsigned long long m_time;
};

struct CGTmcTileUseList {
    CGTmcTileUseList();
    CGTmcTileUseList(int capacity);
    ~CGTmcTileUseList();
    int find(const CGTmcTileUse &use) const __asm__("FUN_0933335c");
    const CGTmcTileUse &at(int index) const __asm__("FUN_09349974");
    void removeValue(const CGTmcTileUse &use) __asm__("FUN_0934a644");
    void remove(int first, int last) __asm__("FUN_0934a5d4");
    void reserve(int n) __asm__("FUN_09349eb0");
    void insert(int index, int n, const CGTmcTileUse *uses) __asm__("FUN_093341c0");
    void append(const CGTmcTileUse &use) { insert(m_count, 1, &use); }
    int isFull() const { return m_count == m_capacity; }
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGTmcTileUse *m_data;
    int m_default[3];
};

struct CGTmcEventCodeList {
    CGTmcEventCodeList();
    ~CGTmcEventCodeList();
    CGTmcEventCodeList &operator=(const CGTmcEventCodeList &other) __asm__("FUN_0808ab5c");
    const unsigned short &at(int index) const __asm__("FUN_080860a8");
    void reserve(int n) __asm__("FUN_08062744");
    void swap(CGTmcEventCodeList &other) __asm__("FUN_0808ab30");
    void insert(int index, int n, const unsigned short *codes) __asm__("FUN_08064668");
    void append(const unsigned short &code) { insert(m_count, 1, &code); }
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    unsigned short *m_data;
    unsigned short m_default;
};

struct CGTmcEventLocation {
    CGTmcEventLocation() {}
    CGTmcEventLocation(unsigned short location, unsigned char subType, unsigned char table, unsigned char country)
        : m_location(location), m_subType(subType), m_table(table), m_country(country) {}
    int location() const { return m_location; }
    int subType() const { return m_subType; }
    int table() const { return m_table; }
    int country() const { return m_country; }

    unsigned short m_location;
    unsigned char m_subType;
    unsigned char m_table;
    unsigned char m_country;
};

struct CGTmcEventLocationList {
    CGTmcEventLocationList();
    ~CGTmcEventLocationList();
    CGTmcEventLocationList &operator=(const CGTmcEventLocationList &other) __asm__("FUN_0934a738");
    const CGTmcEventLocation &at(int index) const __asm__("FUN_0934a778");
    void reserve(int n) __asm__("FUN_09349ce4");
    void insert(int index, int n, const CGTmcEventLocation *locations) __asm__("FUN_0934aec4");
    void append(const CGTmcEventLocation &location) { insert(m_count, 1, &location); }
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGTmcEventLocation *m_data;
    CGTmcEventLocation m_default;
};

struct CGTmcEventPoint {
    CGTmcEventPoint() {}
    CGTmcEventPoint(int x, int y) : m_x(x), m_y(y) {}
    CGTmcEventPoint(const CGTmcEventPoint &other) : m_x(other.m_x), m_y(other.m_y) {}

    int x() const { return m_x; }
    int y() const { return m_y; }
    void add(int x, int y)
    {
        m_x += x;
        m_y += y;
    }
    void subtract(int x, int y)
    {
        m_x -= x;
        m_y -= y;
    }
    void set(int x, int y)
    {
        m_x = x;
        m_y = y;
    }

    int m_x;
    int m_y;
};

struct CGTmcEventSize {
    CGTmcEventSize() {}
    CGTmcEventSize(int width, int height) : m_width(width), m_height(height) {}
    CGTmcEventSize(const CGTmcEventSize &other) : m_width(other.m_width), m_height(other.m_height) {}
    int width() const { return m_width; }
    int height() const { return m_height; }

    int m_width;
    int m_height;
};

struct CGTmcEventPointList {
    CGTmcEventPointList();
    ~CGTmcEventPointList();
    CGTmcEventPointList &operator=(const CGTmcEventPointList &other) __asm__("FUN_08d149bc");
    const CGTmcEventPoint &at(int index) const __asm__("FUN_08d133ec");
    void reserve(int n) __asm__("FUN_0925c7b0");
    void swap(CGTmcEventPointList &other) __asm__("FUN_08d13210");
    void insert(int index, int n, const CGTmcEventPoint *points) __asm__("FUN_08d16108");
    void append(const CGTmcEventPoint &point) { insert(m_count, 1, &point); }
    int count() const { return m_count; }
    int isEmpty() const { return m_count == 0; }

    int m_count;
    int m_capacity;
    CGTmcEventPoint *m_data;
    int m_default[2];
};

struct CGTmcEventArea {
    CGTmcEventArea();
    CGTmcEventArea(const CGTmcEventPoint &corner, const CGTmcEventSize &size);
    CGTmcEventArea &operator=(const CGTmcEventArea &other) __asm__("FUN_080bbd40");
    const CGTmcEventSize &size() const { return m_size; }
    int left() const { return m_corner.m_x; }
    int top() const { return m_corner.m_y; }
    int right() const { return m_corner.m_x + size().width(); }
    int bottom() const { return m_corner.m_y + size().height(); }

    CGTmcEventPoint m_corner;
    CGTmcEventSize m_size;
};

struct CGTmcEvent {
    CGTmcEvent();
    void calculateBoundingRect() __asm__("FUN_0934a7b0");

    CGTmcEventCodeList m_codes;
    CGTmcEventLocationList m_locations;
    CGTmcEventPointList m_points;
    CGTmcEventArea m_area;
    unsigned m_id;
    int m_isBothDirections;
    int m_isOnRoute;
};

struct CGTmcEventItem : CGTmcEvent {
    CGTmcTileUseList m_tiles;
};

struct CGTmcEventEntry {
    CGTmcEventEntry(const unsigned &id, CGTmcEventItem *const &event);
    ~CGTmcEventEntry();

    unsigned m_id;
    CGTmcEventItem *m_event;
};

struct CGTmcEventMap {
    CGTmcEventMap();
    ~CGTmcEventMap();
    int find(const CGTmcEventEntry &entry) const __asm__("FUN_0934d310");
    int findKey(const unsigned &id) const { return find(CGTmcEventEntry(id, 0)); }
    int insert(const CGTmcEventEntry &entry) __asm__("FUN_0934ef7c");
    int insert(const unsigned &id, CGTmcEventItem *const &event) { return insert(CGTmcEventEntry(id, event)); }
    void remove(int first, int last) __asm__("FUN_0934ed20");
    const CGTmcEventEntry &at(int index) const __asm__("FUN_0934b404");
    int count() const { return m_count; }

    int m_count;
    int m_4[6];
};

struct CGTmcEventLink {
    CGTmcEventLink(const CGTmcEventLocation &location, const unsigned &id);
    ~CGTmcEventLink();

    CGTmcEventLocation m_location;
    unsigned m_id;
};

struct CGTmcEventLinkRange {
    CGTmcEventLinkRange();
    CGTmcEventLinkRange(const int &first, const int &last);
    ~CGTmcEventLinkRange();
    CGTmcEventLinkRange &operator=(const CGTmcEventLinkRange &other) __asm__("FUN_08121278");

    int m_first;
    int m_last;
};

struct CGCompareTmcEventLinks {
    CGCompareTmcEventLinks() {}
    CGCompareTmcEventLinks(const CGCompareTmcEventLinks &) {}
};

int firstEventLink(const CGTmcEventLink *links, int count, const CGTmcEventLink &link, CGCompareTmcEventLinks compare)
    __asm__("FUN_0934d940");
int endEventLink(const CGTmcEventLink *links, int count, const CGTmcEventLink &link, CGCompareTmcEventLinks compare)
    __asm__("FUN_0934d9c4");

struct CGTmcEventLinks {
    CGTmcEventLinks();
    ~CGTmcEventLinks();
    const CGTmcEventLink &at(int index) const __asm__("FUN_0934c244");
    int insert(const CGTmcEventLink &link) __asm__("FUN_0934f6bc");
    void remove(int first, int last) __asm__("FUN_0934f030");
    const CGTmcEventLink *data() const { return m_count > 0 ? &at(0) : 0; }
    CGTmcEventLinkRange range(const CGTmcEventLink &link) const
    {
        int first = firstEventLink(data(), m_count, link, CGCompareTmcEventLinks());
        int last = endEventLink(data(), m_count, link, CGCompareTmcEventLinks());
        return CGTmcEventLinkRange(first, last);
    }
    CGTmcEventLinkRange rangeOf(const CGTmcEventLocation &location) const
    {
        return range(CGTmcEventLink(location, 0));
    }
    int count() const { return m_count; }

    int m_count;
    int m_4[7];
};

struct CGTmcEventLinkList : CGTmcEventLinks {
    CGTmcEventLinkList();
    ~CGTmcEventLinkList();
};

struct CGTmcChange {
    unsigned m_id;
    int m_storage;
    int m_kind;
};

struct CGTmcChangeList {
    const CGTmcChange &at(int index) const __asm__("FUN_09349c30");
    int count() const { return m_count; }

    int m_count;
};

struct CGTmcStreetElement {
    int m_0[8];
};

struct CGTmcStreetPart {
    CGTmcEventPointList m_points;
    signed char m_direction;
    signed char m_side;
    int m_isOnRoute;
    int m_isBothDirections;
    CGTmcEventCodeList m_codes;
    CGTmcStreetElement m_element;
};

struct CGTmcStreetPartList {
    CGTmcStreetPart &at(int index) __asm__("FUN_09333020");
    void resize(int n, const CGTmcStreetPart &fill) __asm__("FUN_09333510");
    void clear() { resize(0, CGTmcStreetPart()); }
    const CGTmcStreetPart &at(int index) const __asm__("FUN_09349fac");
    void insert(int index, int n, const CGTmcStreetPart *parts) __asm__("FUN_0934be6c");
    void append(const CGTmcStreetPart &part) { insert(m_count, 1, &part); }
    int count() const { return m_count; }
    CGTmcStreetPart &last() { return at(m_count - 1); }

    int m_count;
};

struct CGTmcStreetTable {
    CGTmcStreetTable();
    ~CGTmcStreetTable();

    CGTmcStreetPartList m_parts;
    int m_4[22];
};

struct CGTmcStreets {
    CGTmcStreetTable m_table;
};

struct CGTmcStreetEntry {
    CGTmcStreetEntry(const unsigned &id, CGTmcStreets *const &streets);
    ~CGTmcStreetEntry();

    unsigned m_id;
    CGTmcStreets *m_streets;
};

struct CGTmcStreetMap {
    CGTmcStreetMap();
    ~CGTmcStreetMap();
    int insert(const CGTmcStreetEntry &entry) __asm__("FUN_0934ea3c");
    int insert(const unsigned &id, CGTmcStreets *const &streets) { return insert(CGTmcStreetEntry(id, streets)); }
    int find(const CGTmcStreetEntry &entry) const __asm__("FUN_0934d138");
    int findKey(const unsigned &id) const { return find(CGTmcStreetEntry(id, 0)); }
    CGTmcStreetEntry &at(int index) __asm__("FUN_0934baa4");
    void remove(int first, int last) __asm__("FUN_0934ec8c");
    int count() const { return m_0[0]; }

    int m_0[7];
};

struct CGTmcTextEntry {
    CGTmcTextEntry(const CGTmcTileUse &use, const CGTmcStreetMap &streets);
    ~CGTmcTextEntry();

    CGTmcTileUse m_use;
    CGTmcStreetMap m_streets;
};

struct CGTmcAreaEntry {
    CGTmcAreaEntry(const CGTmcTileUse &use, const CGTmcEventArea &area);
    ~CGTmcAreaEntry();

    CGTmcTileUse m_use;
    CGTmcEventArea m_area;
};

struct CGTmcTextMap {
    CGTmcTextMap();
    ~CGTmcTextMap();
    CGTmcTextEntry &at(int index) __asm__("FUN_0934ba54");
    int insert(const CGTmcTextEntry &entry) __asm__("FUN_0934e2bc");
    int findKey(const CGTmcTileUse &use) { return insert(CGTmcTextEntry(use, CGTmcStreetMap())); }
    int append(const CGTmcTextEntry &entry) __asm__("FUN_093512a0");
    int append(const CGTmcTileUse &use, const CGTmcStreetMap &streets) { return append(CGTmcTextEntry(use, streets)); }
    void remove(int first, int last) __asm__("FUN_09351040");

    int m_0[15];
};

#endif
