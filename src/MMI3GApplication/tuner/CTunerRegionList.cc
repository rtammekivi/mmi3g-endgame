/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZN18CTunerRegionValuesC1Ev=0x08445d98 _ZN18CTunerRegionValuesD1Ev=0x08445e74 _ZN17STunerRegionEntryC1ERKiRK18CTunerRegionValues=0x0834bbc4 _ZN17STunerRegionEntryD1Ev=0x0834ba78 _ZN22CTunerRegionEntryArrayC2ERKS_=0x0834c6c8 _ZN20CTunerRegionComparerC1ERKS_=0x0834c000 _ZN21CTunerRegionEntryListC1ERKS_=0x0834c75c */
struct CTunerRegionValues {
    CTunerRegionValues();
    ~CTunerRegionValues();

    int m_ranges[20];
};

struct STunerRegionEntry {
    STunerRegionEntry(const int &region, const CTunerRegionValues &values);
    ~STunerRegionEntry();

    int m_region;
    CTunerRegionValues m_values;
};

struct CTunerRegionEntryArray {
    CTunerRegionEntryArray(const CTunerRegionEntryArray &other);

    int m_0[24];
};

struct CTunerRegionComparer {
    CTunerRegionComparer(const CTunerRegionComparer &other);
};

struct CTunerRegionEntryList : CTunerRegionEntryArray {
    CTunerRegionEntryList(const CTunerRegionEntryList &other);
    int find(const STunerRegionEntry &entry) const __asm__("FUN_0834c368");
    int findRegion(const int &region) const __asm__("FUN_0834c3c0");

    int m_sorted;
    CTunerRegionComparer m_comparer;
};

CTunerRegionEntryList::CTunerRegionEntryList(const CTunerRegionEntryList &other)
    : CTunerRegionEntryArray(other), m_sorted(other.m_sorted), m_comparer(other.m_comparer)
{
}

int CTunerRegionEntryList::findRegion(const int &region) const
{
    return find(STunerRegionEntry(region, CTunerRegionValues()));
}
