#ifndef CGTMCDATA_H
#define CGTMCDATA_H

struct CGTmcTileUse {
    bool operator>(const CGTmcTileUse &other) const __asm__("FUN_093498e8");
    bool operator==(const CGTmcTileUse &other) const __asm__("FUN_0934991c");

    unsigned m_tile;
    unsigned long long m_time;
};

struct CGTmcTileUseList {
    void removeValue(const CGTmcTileUse &use) __asm__("FUN_0934a644");
    void insert(int index, int n, const CGTmcTileUse *uses) __asm__("FUN_093341c0");
    void append(const CGTmcTileUse &use) { insert(m_count, 1, &use); }

    int m_count;
    int m_capacity;
    CGTmcTileUse *m_data;
    int m_default[3];
};

struct CGTmcIdList {
    int find(const int &id) const __asm__("FUN_080dd9b4");
    int insertSorted(const int &id) __asm__("FUN_080dda00");
    void resize(int n, const int &fill) __asm__("FUN_0814b1e0");
    const int &at(int index) const __asm__("FUN_080d3950");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
    int m_allowsDuplicates;
    int m_compare;
};

class CGTmcData {
public:
    void updateMRU(CGTmcTileUse use) __asm__("FUN_0934c4d0");
    bool isSelected(int id) const __asm__("FUN_0934ae88");
    void setSelection(const CGTmcIdList &ids) __asm__("FUN_0934da60");
    void setLanguage(int language) __asm__("FUN_0934dadc");
    void update() __asm__("FUN_0934da40");

private:
    char m_0[220];
    CGTmcTileUseList m_uses;
    CGTmcIdList m_selection;
    int m_language;
    int m_version;
};

#endif
