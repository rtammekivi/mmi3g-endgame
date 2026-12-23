/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "xacDatabase.h"

enum { STREET_KIND = 44, MAX_PART = 3 };

int findStreet(int chunk, int part) __asm__("FUN_08ea36f0");
int findStreetPart(int chunk, int part) __asm__("FUN_08ea3760");
int findNamePage(int chunk, int part) __asm__("FUN_08ea37c4");
int findPage(int chunk, int part) __asm__("FUN_08ea3820");
int findCenter(short chunk) __asm__("FUN_08ea387c");
int findCityCenter(short chunk) __asm__("FUN_08ea38bc");
int findHouseNumber(short chunk) __asm__("FUN_08ea38fc");
int findPoiCategory(short chunk) __asm__("FUN_08ea393c");
int findPoi(short chunk) __asm__("FUN_08ea397c");
int findGlobalPlace(short index) __asm__("FUN_08ea39bc");
int findGlobalPoi(short index) __asm__("FUN_08ea39e0");
int findGlobalZipCode(short index) __asm__("FUN_08ea3a04");
int findRecord(const SXacRecord *records, int id, int part) __asm__("FUN_08ea3a54");
int getRecord(const SXacRecord *records, unsigned int index) __asm__("FUN_08ea3a8e");

int findStreet(int chunk, int part)
{
    if (chunk < 0 || xacHeader->m_chunkCount < chunk)
        return 0;
    if ((unsigned short)(part - 1) > MAX_PART)
        return 0;
    if (xacChunks[chunk].m_records[XAC_STREET].m_kind == STREET_KIND) {
        if (xacChunks[chunk].m_records[XAC_STREET].m_part == part)
            return *(const int *)&xacChunks[chunk].m_records[XAC_STREET];
    } else if (part == 1) {
        return *(const int *)&xacChunks[chunk].m_records[XAC_STREET];
    }
    return 0;
}

int findStreetPart(int chunk, int part)
{
    if (chunk < 0 || xacHeader->m_chunkCount < chunk)
        return 0;
    if ((unsigned short)(part - 1) > MAX_PART)
        return 0;
    if (xacChunks[chunk].m_records[XAC_STREET].m_kind == STREET_KIND && xacChunks[chunk].m_records[XAC_STREET].m_part == part)
        return *(const int *)&xacChunks[chunk].m_records[XAC_STREET];
    return 0;
}

int findNamePage(int chunk, int part)
{
    if (chunk < 0 || xacHeader->m_chunkCount < chunk)
        return 0;
    if ((unsigned short)(part - 1) > MAX_PART)
        return 0;
    if (xacChunks[chunk].m_records[XAC_NAME].m_part == part)
        return *(const int *)&xacChunks[chunk].m_records[XAC_NAME];
    return 0;
}

int findPage(int chunk, int part)
{
    if (chunk < 0 || xacHeader->m_chunkCount < chunk)
        return 0;
    if ((unsigned short)(part - 1) > MAX_PART)
        return 0;
    if (xacChunks[chunk].m_records[XAC_PAGE].m_part == part)
        return *(const int *)&xacChunks[chunk].m_records[XAC_PAGE];
    return 0;
}

int findCenter(short chunk)
{
    if (chunk < 0 || xacHeader->m_chunkCount < chunk)
        return 0;
    const SXacChunk *data = &xacChunks[chunk];
    return data->m_records[XAC_CENTER].m_data;
}

int findCityCenter(short chunk)
{
    if (chunk < 0 || xacHeader->m_chunkCount < chunk)
        return 0;
    const SXacChunk *data = &xacChunks[chunk];
    return data->m_records[XAC_CITY_CENTER].m_data;
}

int findHouseNumber(short chunk)
{
    if (chunk < 0 || xacHeader->m_chunkCount < chunk)
        return 0;
    const SXacChunk *data = &xacChunks[chunk];
    return data->m_records[XAC_HOUSE_NUMBER].m_data;
}

int findPoiCategory(short chunk)
{
    if (chunk < 0 || xacHeader->m_chunkCount < chunk)
        return 0;
    const SXacChunk *data = &xacChunks[chunk];
    return data->m_records[XAC_POI_CATEGORY].m_data;
}

int findPoi(short chunk)
{
    if (chunk < 0 || xacHeader->m_chunkCount < chunk)
        return 0;
    const SXacChunk *data = &xacChunks[chunk];
    return data->m_records[XAC_POI].m_data;
}

int findGlobalPlace(short index)
{
    const SXacPlaces *place = &xacHeader->m_places[index];
    return place->m_place.m_data;
}

int findGlobalPoi(short index)
{
    const SXacPlaces *place = &xacHeader->m_places[index];
    return place->m_poi.m_data;
}

int findGlobalZipCode(short index)
{
    const SXacPlaces *place = &xacHeader->m_places[index];
    return place->m_zipCode.m_data;
}

int findRecord(const SXacRecord *records, int id, int part)
{
    if (records) {
        for (int i = 0; i < 100; i++) {
            const SXacRecord *record = &records[i];
            if (record->m_data && record->m_id == id && record->m_part == part)
                return record->m_data;
        }
    }
    return 0;
}

int getRecord(const SXacRecord *records, unsigned int index)
{
    if (index <= 3) {
        const SXacRecord *record = &records[index];
        if (record->m_data && record->m_id == (short)index)
            return record->m_data;
    }
    return 0;
}
