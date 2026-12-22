/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CGtmTourFileC1EP11CGtmManager=0x08230fa0 _ZN14CGtmFileReaderC1EPKc=0x08232d52 memset=0x0804b7cc */
#include "CGtmFileReader.h"

extern "C" void *memset(void *data, int value, unsigned int size);

class CGtmChunk;

class CGtmManager {
public:
    CGtmChunk *getEntry() __asm__("FUN_08230f32");
    CGtmChunk *findEntry(char *path, int size) __asm__("FUN_08232bd0");
};

class CGtmTourFile {
public:
    CGtmTourFile(CGtmManager *manager);
    bool find() __asm__("FUN_08231018");
    bool isCurrent() __asm__("FUN_08231130");
    void close() __asm__("FUN_0822fbc8");

private:
    CGtmManager *m_manager;
    CGtmFileReader m_reader;
    CGtmChunk *m_entry;
    int m_values[3];
    int m_type;
    char m_header[24];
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
    memset(m_header, 0, sizeof(m_header));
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
