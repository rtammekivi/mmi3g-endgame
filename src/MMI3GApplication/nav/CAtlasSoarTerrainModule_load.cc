/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CGHeapReferenceD1Ev=0x08cc48ec */
#include "../hb/CGHydraContainerServer.h"
#include "atlasHeapObjects.h"

struct STerrainField {
    int m_type;
    int m_width;
    int m_offset;
};

struct STerrainContainer {
    int m_0[5];
    unsigned long long m_key;
    int m_28[99];
    int m_count;
    int m_428;
    int m_dataOffset;
    int m_436;
    STerrainField m_indexMode;
    STerrainField m_height;
    STerrainField m_sizeShift;
    STerrainField m_terrainWidth;
    STerrainField m_terrainHeight;
    STerrainField m_firstRow;
    STerrainField m_lastRow;
    STerrainField m_firstColumn;
    STerrainField m_lastColumn;
    STerrainField m_containerSize;
};

typedef unsigned char (*ReadByteField)(const char *data, int width, const char *field);
typedef float (*ReadFloatField)(const char *data, int width, const char *field);
typedef int (*ReadIntField)(const char *data, int width, const char *field);

extern const ReadByteField byteFieldReaders[] __asm__("d_09a5a07c");
extern const ReadFloatField floatFieldReaders[] __asm__("d_09a5a1a4");
extern const ReadIntField intFieldReaders[] __asm__("d_09a5a2cc");
extern const ReadIntField spanFieldReaders[] __asm__("d_09a5a3f4");
extern const unsigned long long serviceContainerKey __asm__("d_09815b48");
extern const CGTraceInfo loadInfo __asm__("d_09815c10");
extern const char oneText[] __asm__("s_09815aac");
extern const char noText[] __asm__("s_09815ab0");
extern const char foundText[] __asm__("s_09815ab4");
extern const char sizeText[] __asm__("s_09815aec");
extern const char stateText[] __asm__("s_09815b0c");
extern const char indexModeText[] __asm__("s_09815b14");
extern const char containerSizeText[] __asm__("s_09815b30");

class CTerrainContainerReader {
public:
    CTerrainContainerReader(const STerrainContainer *container) : m_container(container), m_data(0)
    {
        const char *start = reinterpret_cast<const char *>(m_container);
        m_data = start + *reinterpret_cast<const int *>(start + m_container->m_dataOffset);
    }

    ~CTerrainContainerReader() {}

    unsigned char readByte(const STerrainField &field) const { return byteFieldReaders[field.m_type](m_data, field.m_width, value(field)); }
    float readFloat(const STerrainField &field) const { return floatFieldReaders[field.m_type](m_data, field.m_width, value(field)); }
    int readInt(const STerrainField &field) const { return intFieldReaders[field.m_type](m_data, field.m_width, value(field)); }
    int readSpan(const STerrainField &field) const { return spanFieldReaders[field.m_type](m_data, field.m_width, value(field)); }
    unsigned char indexMode() const { return readByte(m_container->m_indexMode); }
    float height() const { return readFloat(m_container->m_height); }
    int sizeShift() const { return readInt(m_container->m_sizeShift); }
    int terrainWidth() const { return readInt(m_container->m_terrainWidth); }
    int terrainHeight() const { return readInt(m_container->m_terrainHeight); }
    int firstRow() const { return readSpan(m_container->m_firstRow); }
    int lastRow() const { return readSpan(m_container->m_lastRow); }
    int firstColumn() const { return readSpan(m_container->m_firstColumn); }
    int lastColumn() const { return readSpan(m_container->m_lastColumn); }
    int containerSize() const { return readInt(m_container->m_containerSize); }

private:
    const char *value(const STerrainField &field) const { return reinterpret_cast<const char *>(m_container) + field.m_offset; }

    const STerrainContainer *m_container;
    const char *m_data;
};

int CAtlasSoarTerrainModule::loadServiceContainer()
{
    CGTraceScope scope(&loadInfo);
    CGHeapReference reference;
    const unsigned long long key = serviceContainerKey;
    int isLoaded = 1;
    isLoaded = m_source.get()->loadContainer(key, reference, 1);
    if (isLoaded) {
        isLoaded = reference.isUsed();
        if (isLoaded) {
            const STerrainContainer *container = reinterpret_cast<const STerrainContainer *>(reinterpret_cast<const char *>(reference.get()) + 36);
            isLoaded = container != 0;
            if (isLoaded) {
                isLoaded = container->m_key == key;
                if (isLoaded) {
                    isLoaded = container->m_count == 1;
                    CGTRACE(64, &loadInfo, (foundText, isLoaded ? oneText : noText));
                    if (isLoaded) {
                        CTerrainContainerReader reader(container);
                        m_indexMode = reader.indexMode();
                        m_height = reader.height();
                        m_44 = reader.sizeShift();
                        m_48 = reader.terrainWidth();
                        m_52 = reader.terrainHeight();
                        m_rows.m_first = reader.firstRow();
                        m_rows.m_last = reader.lastRow();
                        m_columns.m_first = reader.firstColumn();
                        m_columns.m_last = reader.lastColumn();
                        m_72 = reader.containerSize();
                        int size = 1 << m_44;
                        int hasSize = isLoaded & (size == m_48 && size == m_52);
                        if (!hasSize)
                            CGCHECK(2, &loadInfo, 222, stateText, (sizeText));
                        isLoaded = hasSize & m_indexMode == 1;
                        if (!isLoaded)
                            CGCHECK(2, &loadInfo, 229, stateText, (indexModeText));
                        isLoaded &= m_72 > 0 && m_72 <= 65535;
                        if (!isLoaded)
                            CGCHECK(2, &loadInfo, 236, stateText, (containerSizeText));
                    }
                }
            }
        }
    }
    return isLoaded;
}
