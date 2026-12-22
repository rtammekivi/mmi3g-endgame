/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CPointerArrayILi4EEixEj=0x08229f3a _ZNK13CPointerArrayILi4EE4sizeEv=0x08229f18 */
class CVectorArea {
public:
    bool isValid() __asm__("FUN_08229800");
    bool isVisible() __asm__("FUN_082297c8");
    bool isDrawable() __asm__("FUN_08229820");
};

bool CVectorArea::isDrawable()
{
    return isValid() && isVisible();
}

template<int N> class CPointerArray {
public:
    unsigned int size() const __asm__("FUN_08229f18");
    void *&operator[](unsigned int index) __asm__("FUN_08229f3a");

    int m_count;
    void *m_entries[N];
};

bool isIndexValid(unsigned int index, unsigned int size) __asm__("FUN_08229f28");

class CVectorTable {
public:
    void *getEntry(unsigned int index) __asm__("FUN_08229f50");

private:
    int m_values[51];
    CPointerArray<4> m_entries;
};

void *CVectorTable::getEntry(unsigned int index)
{
    void *entry = 0;
    if (isIndexValid(index, m_entries.size()))
        entry = m_entries[index];
    return entry;
}
