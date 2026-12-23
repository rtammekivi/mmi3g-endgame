/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CGHeapReferenceD1Ev=0x08cc48ec */
#include "../hb/CGHydraContainerServer.h"
#include "atlasHeapObjects.h"

struct SSurfaceField {
    int m_type;
    int m_width;
    int m_offset;
};

struct SSurfaceContainer {
    int m_0[5];
    unsigned long long m_key;
    int m_28[99];
    int m_count;
    int m_428;
    int m_dataOffset;
    int m_436;
    SSurfaceField m_format;
    SSurfaceField m_size;
    SSurfaceField m_level;
};

typedef unsigned char (*ReadByteField)(const char *data, int width, const char *field);
typedef int (*ReadIntField)(const char *data, int width, const char *field);

extern const ReadByteField byteFieldReaders[] __asm__("d_09a5a07c");
extern const ReadIntField intFieldReaders[] __asm__("d_09a5a2cc");
extern const unsigned long long serviceContainerKey __asm__("d_09816010");
extern const CGTraceInfo loadInfo __asm__("d_09816138");
extern const char oneText[] __asm__("s_09815e68");
extern const char noText[] __asm__("s_09815e6c");
extern const char yesText[] __asm__("s_09815ea4");
extern const char foundText[] __asm__("s_09815e70");
extern const char versionText[] __asm__("s_09815ea8");
extern const char levelText[] __asm__("s_09815ef4");
extern const char sizeText[] __asm__("s_09815f3c");
extern const char formatText[] __asm__("s_09815f84");
extern const char successText[] __asm__("s_09815fbc");
extern const char failureText[] __asm__("s_09815fcc");
extern const char loadedText[] __asm__("s_09815fe0");

class CSurfaceContainerReader {
public:
    CSurfaceContainerReader(const SSurfaceContainer *container) : m_container(container), m_data(0)
    {
        const char *start = reinterpret_cast<const char *>(m_container);
        m_data = start + *reinterpret_cast<const int *>(start + m_container->m_dataOffset);
    }

    ~CSurfaceContainerReader() {}

    unsigned char readByte(const SSurfaceField &field) const { return byteFieldReaders[field.m_type](m_data, field.m_width, reinterpret_cast<const char *>(m_container) + field.m_offset); }
    int readInt(const SSurfaceField &field) const { return intFieldReaders[field.m_type](m_data, field.m_width, reinterpret_cast<const char *>(m_container) + field.m_offset); }
    unsigned char level() const { return readByte(m_container->m_level); }
    int size() const { return readInt(m_container->m_size); }
    unsigned char format() const { return readByte(m_container->m_format); }

private:
    const SSurfaceContainer *m_container;
    const char *m_data;
};

int CAtlasSurfaceModule::loadServiceContainer()
{
    CGTraceScope scope(&loadInfo);
    CGHeapReference reference;
    const unsigned long long key = serviceContainerKey;
    int isLoaded = 1;
    isLoaded = m_source.get()->loadContainer(key, reference, 1);
    if (isLoaded) {
        isLoaded = reference.isUsed();
        if (isLoaded) {
            const SSurfaceContainer *container = reinterpret_cast<const SSurfaceContainer *>(reinterpret_cast<const char *>(reference.get()) + 36);
            isLoaded = container != 0;
            if (isLoaded) {
                isLoaded = container->m_key == key;
                if (isLoaded) {
                    isLoaded = container->m_count == 1;
                    CGTRACE(64, &loadInfo, (foundText, isLoaded ? oneText : noText));
                    if (isLoaded) {
                        CSurfaceContainerReader reader(container);
                        m_version = 0x1000000;
                        m_capacity = reader.level();
                        m_44 = reader.size();
                        int format = reader.format();
                        switch (format) {
                        case 1:
                            m_limit = 130;
                            break;
                        case 7:
                            m_limit = 98;
                            break;
                        default:
                            m_limit = format;
                        }
                        unsigned version = m_version;
                        unsigned major = version >> 24;
                        unsigned minor = (version & 0xff0000) >> 16;
                        unsigned patch = version & 0xffff;
                        int isCompatible = major == 1 & minor == 0;
                        isCompatible &= isLoaded;
                        CGTRACE(64, &loadInfo, (versionText, major, minor, patch, isCompatible ? noText : yesText));
                        isLoaded = isCompatible & m_capacity <= 31;
                        CGTRACE(64, &loadInfo, (levelText, m_capacity, isLoaded ? noText : yesText));
                        isLoaded &= m_44 >= 32 && m_44 <= 1024;
                        CGTRACE(64, &loadInfo, (sizeText, m_44, isLoaded ? noText : yesText));
                        isLoaded &= m_limit != 255;
                        CGTRACE(64, &loadInfo, (formatText, m_limit, isLoaded ? noText : yesText));
                    }
                }
            }
        }
    }
    CGTRACE(64, &loadInfo, (loadedText, isLoaded ? successText : failureText));
    return isLoaded;
}
