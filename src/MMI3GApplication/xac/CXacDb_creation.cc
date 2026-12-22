/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/xac */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZTV6CXacDb=0x0982c020 _ZN6CXacDbC1EPviiP15CHeapManagementP18CXacHeapFileLoader=0x08cf3ba4 _ZN8CXacGridC1Ev=0x08cf18ac _ZN10CXacBufferC1Ej=0x0924b5dc _ZN10CXacBufferD1Ev=0x0924b5ec _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN14CBlockIteratorC1EPKvj=0x080b625e __sdivsi3_i4=0x08048e3c sprintf=0x0804bf58 strcat=0x0804a8ec strcmp=0x0804bcd4 strncmp=0x0804b0cc memset=0x0804b7cc memcpy=0x08049910 */
#include "CXacDb.h"
#include "CBlockIterator.h"
#include "CHeapLock.h"

extern "C" int sprintf(char *text, const char *format, ...);
extern "C" char *strcat(char *target, const char *source);
extern "C" int strcmp(const char *a, const char *b);
extern "C" int strncmp(const char *a, const char *b, unsigned size);
extern "C" void *memset(void *memory, int value, unsigned size);

void setIteratorData(CBlockIterator *iterator, const void *data, unsigned size) __asm__("FUN_080b6264");
char *alignPointer(char *pointer, int alignment) __asm__("FUN_08cf31e0");
SXacFeature *alignFeatures(void *pointer) __asm__("FUN_08cf31a4");
UInt16 *alignBlockFeatures(void *pointer) __asm__("FUN_08cf31bc");
SXacFeatureGroup *alignFeatureGroups(void *pointer) __asm__("FUN_08cf31d4");
char *alignLevel3Groups(char *pointer) __asm__("FUN_08cf31ec");

extern const CGnTraceContext traceGetFeAtGeoPos __asm__("d_0982ca70");
extern const CGnTraceContext traceConstructor __asm__("d_0982cb18");
extern const char *const xacSectionNames[] __asm__("d_09a5ae74");
extern const char s_empty[] __asm__("s_0982c06c");
extern const char s_outOfBounds[] __asm__("s_0982c0bc");
extern const char s_noGridMemory[] __asm__("s_0982c0e0");
extern const char s_gridExtension[] __asm__("s_0982c11c");
extern const char s_gridNotLoaded[] __asm__("s_0982c124");
extern const char s_magic[] __asm__("s_0982c150");
extern const char s_headerFile[] __asm__("s_0982c1f0");
extern const char s_noBufferMemory[] __asm__("s_0982c944");
extern const char s_noGlobalGrid[] __asm__("s_0982c980");
extern const char s_gridMagic[] __asm__("s_0982c9a4");
extern const char s_invalidGridHeader[] __asm__("s_0982c9b8");
extern const char s_hasEntrySize[] __asm__("s_0982c9e8");
extern const char s_canNotCreate[] __asm__("s_0982ca00");
extern const char s_headerExtension[] __asm__("s_0982ca68");

SXacGridNeighbours CXacDb::getFeAtGeoPos(int x, int y)
{
    CGnTraceScope trace(&traceGetFeAtGeoPos);
    CHeapLock lock(m_grid.m_mutex);
    if (x < m_grid.m_minX || x > m_grid.m_maxX || y < m_grid.m_minY || y > m_grid.m_maxY) {
        GN_TRACE(&traceGetFeAtGeoPos, GnError, (s_outOfBounds));
        memset(&m_grid.m_neighbours, 0, sizeof(m_grid.m_neighbours));
        m_grid.m_currentCell = -1;
        return m_grid.m_neighbours;
    }
    x = (x - m_grid.m_minX) / m_grid.m_cellWidth;
    y = (y - m_grid.m_minY) / m_grid.m_cellHeight;
    if (x > m_grid.m_columns || y > m_grid.m_rows) {
        GN_TRACE(&traceGetFeAtGeoPos, GnError, (s_outOfBounds));
        memset(&m_grid.m_neighbours, 0, sizeof(m_grid.m_neighbours));
        m_grid.m_currentCell = -1;
        return m_grid.m_neighbours;
    }
    int cell = x * m_grid.m_rows + y;
    if (cell == m_grid.m_currentCell)
        return m_grid.m_neighbours;
    memset(&m_grid.m_neighbours, 0, sizeof(m_grid.m_neighbours));
    m_grid.m_currentCell = -1;
    int first = cell - m_grid.m_rows - 1;
    int last = cell + m_grid.m_rows + 1;
    if (first < 0)
        first = 0;
    if (last > m_grid.m_lastCell)
        last = m_grid.m_lastCell;
    int size = (last - first) * 2 + 2;
    char fileName[MaximumPathSize];
    CXacBuffer buffer(0);
    if (!buffer.getSize() && !buffer.resize(m_grid.m_rows * 4 + 6)) {
        GN_TRACE(&traceGetFeAtGeoPos, GnError, (s_noGridMemory));
        return m_grid.m_neighbours;
    }
    m_fileLoader->getDirectory(fileName, MaximumPathSize + 4);
    strcat(fileName, s_gridExtension);
    char *data = buffer.getData();
    memset(data, 0, buffer.getSize());
    if (!CXacFileJob::readFromFile(m_fileLoader, m_heap, fileName, size, first * 2 + 56, buffer.getData())) {
        GN_TRACE(&traceGetFeAtGeoPos, GnError, (s_gridNotLoaded));
        return m_grid.m_neighbours;
    }
    CBlockIterator iterator(buffer.getData(), 0);
    int position = 0;
    SXacGridFeature *features = m_grid.m_neighbours.m_features;
    int amount = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int neighbourColumn = x + i;
            int neighbourRow = y + j;
            if (neighbourColumn < 0)
                neighbourColumn = 0;
            if (neighbourColumn >= m_grid.m_columns)
                neighbourColumn = m_grid.m_columns - 1;
            if (neighbourRow < 0)
                neighbourRow = 0;
            if (neighbourRow >= m_grid.m_rows)
                neighbourRow = m_grid.m_rows - 1;
            int neighbour = neighbourColumn * m_grid.m_rows + neighbourRow - first;
            int distance = (neighbour - position) * 2;
            iterator.m_data += distance;
            iterator.m_size -= distance;
            features[amount].m_feature = static_cast<short>(iterator.readUInt16());
            position = neighbour + 1;
            amount++;
        }
    }
    for (int i = 0; i < SXacGridNeighbours::Amount; i++) {
        int feature = features[i].m_feature;
        for (int j = 0; j < SXacGridNeighbours::Amount; j++) {
            if (feature == features[j].m_feature)
                features[i].m_amount++;
        }
    }
    m_grid.m_currentCell = cell;
    return m_grid.m_neighbours;
}

Bool CXacDb::findSections(void *header)
{
    if (!header)
        return false;
    char fileName[MaximumPathSize];
    sprintf(fileName, s_headerFile, m_name);
    CBlockIterator iterator(header, 0);
    int offset = 0;
    m_sections[0] = 0;
    for (int i = 1; i < SectionAmount;) {
        const char *section = xacSectionNames[i - 1];
        setIteratorData(&iterator, static_cast<char *>(header) + 16, 0);
        offset += iterator.readUInt32() + 20;
        if (!CXacFileJob::readFromFile(m_fileLoader, m_heap, fileName, 20, offset, header) || !section)
            return false;
        if (!strcmp(static_cast<char *>(header), section)) {
            m_sections[i] = offset;
            i++;
        }
    }
    return true;
}

char *alignLevel3Groups(char *pointer)
{
    return alignPointer(pointer, 4);
}

CXacDb::CXacDb(void *header, int featureAmount, int blockAmount, CHeapManagement *const heap,
               CXacHeapFileLoader *const fileLoader)
    : CHeapObject(Type, 0), m_heap(heap), m_fileLoader(fileLoader), m_moveAmount(0),
      m_featureAmount(featureAmount), m_blockAmount(blockAmount), m_hasLayerGroups(true)
{
    CGnTraceScope trace(&traceConstructor);
    char fileName[MaximumPathSize];
    CXacBuffer buffer(0);
    if (!buffer.resize(64)) {
        GN_TRACE(&traceConstructor, GnError, (s_noBufferMemory));
    } else {
        fileLoader->getDirectory(fileName, MaximumPathSize + 4);
        strcat(fileName, s_gridExtension);
        CHeapLock lock(m_grid.m_mutex);
        m_isValid = CXacFileJob::readFromFile(fileLoader, heap, fileName, 56, 0, buffer.getData());
        if (!m_isValid) {
            GN_TRACE(&traceConstructor, GnError, (s_noGlobalGrid));
        } else {
            CBlockIterator iterator(buffer.getData(), 0);
            if (strncmp(buffer.getData(), s_gridMagic, 16)) {
                GN_TRACE(&traceConstructor, GnError, (s_invalidGridHeader));
            } else {
                iterator.m_data += 24;
                iterator.m_size -= 24;
                m_grid.m_minX = iterator.readUInt32();
                m_grid.m_minY = iterator.readUInt32();
                m_grid.m_maxX = iterator.readUInt32();
                m_grid.m_maxY = iterator.readUInt32();
                m_grid.m_columns = iterator.readUInt32();
                m_grid.m_rows = iterator.readUInt32();
                m_grid.m_cellWidth = iterator.readUInt32();
                m_grid.m_cellHeight = iterator.readUInt32();
                m_grid.m_lastCell = m_grid.m_columns * m_grid.m_rows - 1;
            }
        }
    }
    m_features = alignFeatures(this + 1);
    m_blockFeatures = alignBlockFeatures(m_features + m_featureAmount);
    m_featureGroups = alignFeatureGroups(m_blockFeatures + m_blockAmount);
    fileLoader->getDirectory(m_name, MaximumPathSize);
    sprintf(fileName, s_headerFile, m_name);
    m_isValid = findSections(header);
    m_isValid = m_isValid && initFeTable();
    if (m_isValid)
        shrinkTo(sizeof(CXacDb) + getAdditionalSize(m_featureAmount, m_blockAmount, m_featureGroupAmount,
                                                    m_level3GroupAmount),
                 heap);
    char featureHeader[24];
    m_isValid = m_isValid && CXacFileJob::readFromFile(fileLoader, heap, fileName, sizeof(featureHeader),
                                                       m_sections[1], featureHeader);
    if (m_isValid) {
        CBlockIterator iterator(featureHeader, 0);
        setIteratorData(&iterator, featureHeader + 22, 0);
        short &target = m_featureEntrySize;
        int entrySize = static_cast<short>(iterator.readUInt16());
        target = entrySize;
        if (entrySize <= 0)
            GN_ASSERT(&traceConstructor, GnError, 212, s_hasEntrySize, (s_empty));
        GN_DISABLED_TRACE(&traceConstructor);
    } else {
        GN_TRACE(&traceConstructor, GnError, (s_canNotCreate));
    }
}

CXacDb *CXacDb::create(CHeapManagement *heap, CXacHeapFileLoader *fileLoader)
{
    GN_DISABLED_TRACE(&traceConstructor);
    CXacBuffer buffer(0);
    if (!buffer.resize(160))
        return 0;
    char fileName[MaximumPathSize];
    fileLoader->getDirectory(fileName, MaximumPathSize + 4);
    strcat(fileName, s_headerExtension);
    if (!CXacFileJob::readFromFile(fileLoader, heap, fileName, 160, 0, buffer.getData()))
        return 0;
    GN_DISABLED_TRACE(&traceConstructor);
    CBlockIterator iterator(buffer.getData(), 0);
    if (strncmp(buffer.getData(), s_magic, 16))
        return 0;
    iterator.m_data += 16;
    iterator.m_size -= 16;
    if (iterator.readUInt32() < 80)
        return 0;
    iterator.m_data += 52;
    iterator.m_size -= 52;
    UInt16 featureAmount = iterator.readUInt32();
    UInt16 blockAmount = iterator.readUInt32();
    int size = getAdditionalSize(featureAmount, blockAmount, 128, 128);
    void *header = buffer.getData();
    CXacDb *database = new (heap, size) CXacDb(header, featureAmount, blockAmount, heap, fileLoader);
    if (database && database->m_isValid)
        return database;
    return 0;
}
