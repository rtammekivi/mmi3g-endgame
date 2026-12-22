/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct SLitIndexes {
    char m_header[200];
    char m_cities[32];
    char m_citiesMmi[32];
    char m_houseNumbers[32];
    char m_localPois[32];
    char m_brands[32];
    char m_reserved[40];
};

struct SLitRegion {
    short m_index;
};

extern SLitIndexes *litIndexes __asm__("d_09a5bea8");

int searchLitIndex(const SLitRegion *region, const char *text, void *result, const char *index, int mode)
    __asm__("FUN_08eb87f4");

int searchCities(const SLitRegion *region, const char *text, void *result) __asm__("FUN_08eb8e54");

int searchCitiesMmi(const SLitRegion *region, const char *text, void *result) __asm__("FUN_08eb8eb0");

int searchHouseNumbers(const SLitRegion *region, const char *text, void *result) __asm__("FUN_08eb8ee8");

int searchLocalPois(const SLitRegion *region, const char *text, void *result) __asm__("FUN_08eb8f40");

int searchBrands(const SLitRegion *region, const char *text, void *result) __asm__("FUN_08eb9030");

int searchCities(const SLitRegion *region, const char *text, void *result)
{
    return searchLitIndex(region, text, result, litIndexes[region->m_index].m_cities, 3);
}

int searchCitiesMmi(const SLitRegion *region, const char *text, void *result)
{
    return searchLitIndex(region, text, result, litIndexes[region->m_index].m_citiesMmi, 3);
}

int searchHouseNumbers(const SLitRegion *region, const char *text, void *result)
{
    return searchLitIndex(region, text, result, litIndexes[region->m_index].m_houseNumbers, 3);
}

int searchLocalPois(const SLitRegion *region, const char *text, void *result)
{
    return searchLitIndex(region, text, result, litIndexes[region->m_index].m_localPois, 3);
}

int searchBrands(const SLitRegion *region, const char *text, void *result)
{
    return searchLitIndex(region, text, result, litIndexes[region->m_index].m_brands, 3);
}
