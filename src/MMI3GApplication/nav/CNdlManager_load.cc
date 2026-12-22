/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CNdlHandleD1Ev=0x08cc48ec */
#include "CNavTrace.h"
#include "CNdlHandle.h"

class CNdlContext {
public:
    bool isValid() __asm__("FUN_0823422c");
};

class CNdlTable;

int getNdlDatabase() __asm__("FUN_08210c08");
CNdlTable *getNdlTable(int database) __asm__("FUN_0823423e");
CNdlHandle loadNdlBlock(CNdlTable *table, int id, int count) __asm__("FUN_08cf20ac");
CNdlHandle loadNdlPart(CNdlBlock *block, int part, int count) __asm__("FUN_08cf5f6c");
int registerNdlHandle(CNdlContext *context, CNdlHandle &handle) __asm__("FUN_0823494c");

int findGlobalZipCode(int id) __asm__("FUN_08ea3a04");
CNdlHandle loadGlobalZipCodeBlock(CNdlTable *table, int id, int count) __asm__("FUN_08cf25ec");
extern bool hasGlobalZipCodeDatabase __asm__("d_09bde0fc");
extern int globalZipCodeDatabase __asm__("d_09bde1c8");
extern const char s_globalZipCodeError[] __asm__("s_09425a3c");

int findGlobalPoi(int id) __asm__("FUN_08ea39e0");
CNdlHandle loadGlobalPoiBlock(CNdlTable *table, int id, int count) __asm__("FUN_08cf24c0");
extern bool hasGlobalPoiDatabase __asm__("d_09bde104");
extern int globalPoiDatabase __asm__("d_09bde1cc");
extern const char s_globalPoiError[] __asm__("s_09425a60");

int findGlobalPlace(int id) __asm__("FUN_08ea39bc");
CNdlHandle loadGlobalPlaceBlock(CNdlTable *table, int id, int count) __asm__("FUN_08cf2394");
extern bool hasGlobalPlaceDatabase __asm__("d_09bde10c");
extern int globalPlaceDatabase __asm__("d_09bde1d0");
extern const char s_globalPlaceError[] __asm__("s_09425a84");

int findPoi(int id) __asm__("FUN_08ea397c");
extern bool hasPoiDatabase __asm__("d_09bde114");
extern int poiDatabase __asm__("d_09bde1d4");
extern const char s_poiError[] __asm__("s_09425aa8");

int findPoiCategory(int id) __asm__("FUN_08ea393c");
extern bool hasPoiCategoryDatabase __asm__("d_09bde11c");
extern int poiCategoryDatabase __asm__("d_09bde1d8");

int findHouseNumber(int id) __asm__("FUN_08ea38fc");
extern bool hasHouseNumberDatabase __asm__("d_09bde124");
extern int houseNumberDatabase __asm__("d_09bde1dc");
extern const char s_houseNumberError[] __asm__("s_09425ac4");

int findCityCenter(int id) __asm__("FUN_08ea38bc");
extern bool hasCityCenterDatabase __asm__("d_09bde12c");
extern int cityCenterDatabase __asm__("d_09bde1e0");
extern const char s_cityCenterError[] __asm__("s_09425ae0");

int findCenter(int id) __asm__("FUN_08ea387c");
extern bool hasCenterDatabase __asm__("d_09bde134");
extern int centerDatabase __asm__("d_09bde1e4");
extern const char s_centerError[] __asm__("s_09425afc");

class CNdlManager {
public:
    int loadGlobalZipCode(int id) __asm__("FUN_082349dc");
    int loadGlobalPoi(int id) __asm__("FUN_08234ab0");
    int loadGlobalPlace(int id) __asm__("FUN_08234b84");
    int loadPoi(int id) __asm__("FUN_08234c58");
    int loadPoiCategory(int id) __asm__("FUN_08234d64");
    int loadHouseNumber(int id) __asm__("FUN_08234e70");
    int loadCityCenter(int id) __asm__("FUN_08234f7c");
    int loadCenter(int id) __asm__("FUN_08235088");
    CNdlContext *getContext() __asm__("FUN_082343d4");
};

int CNdlManager::loadGlobalZipCode(int id)
{
    int found = findGlobalZipCode(id);
    if (found)
        return found;
    if (!hasGlobalZipCodeDatabase) {
        globalZipCodeDatabase = getNdlDatabase();
        hasGlobalZipCodeDatabase = true;
    }
    CNdlTable *table = getNdlTable(globalZipCodeDatabase);
    if (!table)
        return 0;
    CNdlContext *context = getContext();
    if (!context || !context->isValid())
        return 0;
    CNdlHandle handle = loadGlobalZipCodeBlock(table, id, 1);
    int size = registerNdlHandle(context, handle);
    if (!size)
        navTrace(ndlErrorTrace, s_globalZipCodeError, id);
    return size;
}

int CNdlManager::loadGlobalPoi(int id)
{
    int found = findGlobalPoi(id);
    if (found)
        return found;
    if (!hasGlobalPoiDatabase) {
        globalPoiDatabase = getNdlDatabase();
        hasGlobalPoiDatabase = true;
    }
    CNdlTable *table = getNdlTable(globalPoiDatabase);
    if (!table)
        return 0;
    CNdlContext *context = getContext();
    if (!context || !context->isValid())
        return 0;
    CNdlHandle handle = loadGlobalPoiBlock(table, id, 1);
    int size = registerNdlHandle(context, handle);
    if (!size)
        navTrace(ndlErrorTrace, s_globalPoiError, id);
    return size;
}

int CNdlManager::loadGlobalPlace(int id)
{
    int found = findGlobalPlace(id);
    if (found)
        return found;
    if (!hasGlobalPlaceDatabase) {
        globalPlaceDatabase = getNdlDatabase();
        hasGlobalPlaceDatabase = true;
    }
    CNdlTable *table = getNdlTable(globalPlaceDatabase);
    if (!table)
        return 0;
    CNdlContext *context = getContext();
    if (!context || !context->isValid())
        return 0;
    CNdlHandle handle = loadGlobalPlaceBlock(table, id, 1);
    int size = registerNdlHandle(context, handle);
    if (!size)
        navTrace(ndlErrorTrace, s_globalPlaceError, id);
    return size;
}

int CNdlManager::loadPoi(int id)
{
    int found = findPoi(id);
    if (found)
        return found;
    if (!hasPoiDatabase) {
        poiDatabase = getNdlDatabase();
        hasPoiDatabase = true;
    }
    CNdlTable *table = getNdlTable(poiDatabase);
    if (!table)
        return 0;
    CNdlContext *context = getContext();
    if (!context || !context->isValid())
        return 0;
    CNdlHandle block = loadNdlBlock(table, id, 1);
    if (!block.isValid())
        return 0;
    CNdlHandle part = loadNdlPart(block.getBlock(), 5, 1);
    int size = registerNdlHandle(context, part);
    if (!size)
        navTrace(ndlErrorTrace, s_poiError, id);
    return size;
}

int CNdlManager::loadPoiCategory(int id)
{
    int found = findPoiCategory(id);
    if (found)
        return found;
    if (!hasPoiCategoryDatabase) {
        poiCategoryDatabase = getNdlDatabase();
        hasPoiCategoryDatabase = true;
    }
    CNdlTable *table = getNdlTable(poiCategoryDatabase);
    if (!table)
        return 0;
    CNdlContext *context = getContext();
    if (!context || !context->isValid())
        return 0;
    CNdlHandle block = loadNdlBlock(table, id, 1);
    if (!block.isValid())
        return 0;
    CNdlHandle part = loadNdlPart(block.getBlock(), 3, 1);
    int size = registerNdlHandle(context, part);
    if (!size)
        navTrace(ndlErrorTrace, s_poiError, id);
    return size;
}

int CNdlManager::loadHouseNumber(int id)
{
    int found = findHouseNumber(id);
    if (found)
        return found;
    if (!hasHouseNumberDatabase) {
        houseNumberDatabase = getNdlDatabase();
        hasHouseNumberDatabase = true;
    }
    CNdlTable *table = getNdlTable(houseNumberDatabase);
    if (!table)
        return 0;
    CNdlContext *context = getContext();
    if (!context || !context->isValid())
        return 0;
    CNdlHandle block = loadNdlBlock(table, id, 1);
    if (!block.isValid())
        return 0;
    CNdlHandle part = loadNdlPart(block.getBlock(), 2, 1);
    int size = registerNdlHandle(context, part);
    if (!size)
        navTrace(ndlErrorTrace, s_houseNumberError, id);
    return size;
}

int CNdlManager::loadCityCenter(int id)
{
    int found = findCityCenter(id);
    if (found)
        return found;
    if (!hasCityCenterDatabase) {
        cityCenterDatabase = getNdlDatabase();
        hasCityCenterDatabase = true;
    }
    CNdlTable *table = getNdlTable(cityCenterDatabase);
    if (!table)
        return 0;
    CNdlContext *context = getContext();
    if (!context || !context->isValid())
        return 0;
    CNdlHandle block = loadNdlBlock(table, id, 1);
    if (!block.isValid())
        return 0;
    CNdlHandle part = loadNdlPart(block.getBlock(), 1, 1);
    int size = registerNdlHandle(context, part);
    if (!size)
        navTrace(ndlErrorTrace, s_cityCenterError, id);
    return size;
}

int CNdlManager::loadCenter(int id)
{
    int found = findCenter(id);
    if (found)
        return found;
    if (!hasCenterDatabase) {
        centerDatabase = getNdlDatabase();
        hasCenterDatabase = true;
    }
    CNdlTable *table = getNdlTable(centerDatabase);
    if (!table)
        return 0;
    CNdlContext *context = getContext();
    if (!context || !context->isValid())
        return 0;
    CNdlHandle block = loadNdlBlock(table, id, 1);
    if (!block.isValid())
        return 0;
    CNdlHandle part = loadNdlPart(block.getBlock(), 0, 1);
    int size = registerNdlHandle(context, part);
    if (!size)
        navTrace(ndlErrorTrace, s_centerError, id);
    return size;
}
