#ifndef CPIPODFOLDERIDMAPPER_H
#define CPIPODFOLDERIDMAPPER_H

int entryOffset(const unsigned long long &entryID) __asm__("FUN_0878bd78");

struct SMappedFolder {
    long long m_id;
    int m_sequence;
};

class CMappedFolderList {
public:
    SMappedFolder &operator[](int i) __asm__("FUN_0878bf84");
    int count() const { return m_count; }

private:
    int m_count;
};

class CPIPodFolderIDMapper {
public:
    void split(const long long &id, int &kind, int &folder, int &index) __asm__("FUN_0878bfbc");
    void splitEntryID(const long long &id, int &folder, int &offset, int &level) { split(id, offset, level, folder); }
    static void makeEntryID(unsigned long long &id, int offset, int folder, const char *name) __asm__("FUN_0878bc9c");
    static const unsigned long long &entryID(int offset, int folder, const char *name) __asm__("FUN_0878bd90");

private:
    int m_0;
    CMappedFolderList m_folders;
};

#endif
