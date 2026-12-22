/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CGtmTourFileC1EP11CGtmManager=0x08230fa0 _ZN14CGtmFileReaderC1EPKc=0x08232d52 memcpy=0x08049910 memset=0x0804b7cc strncpy=0x0804b1ac */
#include "CNavTrace.h"
#include "CGtmFileReader.h"

extern "C" char *strncpy(char *to, const char *from, unsigned int size);
extern "C" void *memset(void *data, int value, unsigned int size);

class CGtmChunk;

struct CGtmTourHeader {
    int m_type;
    CGtmChunk *m_entry;
    int m_values[2];
    unsigned int m_size;
    int m_end;
};

extern const char s_readStarted[] __asm__("s_09424e28");
extern const char s_readFinished[] __asm__("s_09424e54");
extern "C" void *memcpy(void *to, const void *from, unsigned int size);

class CGtmManager {
public:
    int select(CGtmChunk *entry, int mode) __asm__("FUN_082325e4");
    const CGtmFileReader *getReader() __asm__("FUN_08232d40");
    CGtmChunk *getEntry() __asm__("FUN_08230f32");
    CGtmChunk *findEntry(char *path, int size) __asm__("FUN_08232bd0");
    CGtmChunk *findByName(int name) __asm__("FUN_08232760");
};

class CGtmTourFile {
public:
    CGtmTourFile(CGtmManager *manager);
    bool find() __asm__("FUN_08231018");
    bool deserialize() __asm__("FUN_0823120c");
    bool isCurrent() __asm__("FUN_08231130");
    void close() __asm__("FUN_0822fbc8");
    void open(CGtmChunk *entry, int mode) __asm__("FUN_08231170");

private:
    CGtmManager *m_manager;
    CGtmFileReader m_reader;
    CGtmChunk *m_entry;
    int m_values[3];
    int m_type;
    CGtmTourHeader m_header;
    char m_path[1024];
    char m_name[1024];
};

CGtmTourFile::CGtmTourFile(CGtmManager *manager)
    : m_manager(manager), m_reader(0)
{
    m_type = 0;
    m_entry = 0;
    m_values[0] = 0;
    m_values[1] = 0;
    m_values[2] = 0;
    memset(&m_header, 0, sizeof(m_header));
    m_name[0] = 0;
    m_path[0] = 0;
}

bool CGtmTourFile::find()
{
    m_entry = m_manager ? m_manager->findEntry(m_path, sizeof(m_path)) : 0;
    return m_entry != 0;
}

bool CGtmTourFile::isCurrent()
{
    return m_manager && m_entry && m_manager->getEntry() == m_entry;
}

void CGtmTourFile::close()
{
    m_entry = 0;
    if (m_reader.isOpen())
        m_reader.close();
}

inline void *operator new(unsigned int, void *place) { return place; }

struct CGtmTourOpener {
    void openCurrent() __asm__("FUN_08234098");

    CGtmManager *m_manager;
    CGtmTourFile m_file;
    int m_name;
};

void CGtmTourOpener::openCurrent()
{
    if (m_manager) {
        new (&m_file) CGtmTourFile(m_manager);
        CGtmChunk *entry;
        do {
            entry = m_manager->findByName(m_name);
            m_file.open(entry, 0);
        } while (entry && !m_file.isCurrent());
    }
}

void CGtmTourFile::open(CGtmChunk *entry, int mode)
{
    if (entry && m_manager && (m_manager->getEntry() == entry || m_manager->select(entry, mode))) {
        m_entry = entry;
        m_reader = *m_manager->getReader();
        strncpy(m_path, m_manager->getReader()->getPath(), sizeof(m_path));
    }
}

bool CGtmTourFile::deserialize()
{
    char path[2048];
    int isRead = false;
    m_reader.getFullPath(path, sizeof(path));
    navTrace(guidedTourTrace, s_readStarted, m_entry);
    if (m_reader.isOpen() || m_reader.open()) {
        const void *data = m_reader.read(0, sizeof(m_header));
        if (data) {
            memcpy(&m_header, data, sizeof(m_header));
            unsigned int size = m_header.m_size - sizeof(m_header);
            if (size <= sizeof(m_name) - 1) {
                data = m_reader.read(28, size);
                if (data) {
                    memcpy(m_name, data, size);
                    m_values[0] = m_header.m_size;
                    m_values[2] = m_header.m_end;
                    m_values[1] = m_header.m_end;
                    m_type = isRead;
                    m_header.m_entry = m_entry;
                    isRead = true;
                }
            }
        }
    }
    m_reader.close();
    navTrace(guidedTourTrace, s_readFinished, m_entry);
    return isRead;
}
