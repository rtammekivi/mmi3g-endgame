/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZN17CAbbreviationListD1Ev=0x09384228 _ZN11CFileReaderD1Ev=0x0938402c _ZN10CMemoryMapD1Ev=0x09384064 _ZN18CAbbreviationEntryD1Ev=0x0938569a */
#pragma interface

class CFileReader {
public:
    ~CFileReader();

private:
    int m_0;
};

class CMemoryMap {
public:
    ~CMemoryMap();

private:
    int m_0;
};

class CAbbreviationEntry {
public:
    ~CAbbreviationEntry();

private:
    int m_0[23];
};

class CAbbreviationList {
public:
    ~CAbbreviationList();

private:
    enum { EntryAmount = 64 };

    int m_0[68];
    char *m_buffer;
    int m_276[783];
    CAbbreviationEntry m_entries[EntryAmount];
    int m_9296[64];
    CMemoryMap m_map;
    CFileReader m_reader;
};

CAbbreviationList::~CAbbreviationList()
{
    if (m_buffer) {
        delete[] m_buffer;
        m_buffer = 0;
    }
}
