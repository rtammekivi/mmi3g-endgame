/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CGStyleColor {
public:
    const int *value() const __asm__("FUN_09244a18");

private:
    int m_color;
};

struct SGStyleEntry {
    int m_name;
    short m_type;
    char m_flags[10];
    CGStyleColor m_color;
};

class CGMapStylePropertyDB {
public:
    int findColor(const int *path, int depth, int *color) __asm__("FUN_08d1dd3c");

private:
    SGStyleEntry *find(void *root, const int *path, int depth) __asm__("FUN_08d1dc68");

    void *m_root;
};

int CGMapStylePropertyDB::findColor(const int *path, int depth, int *color)
{
    SGStyleEntry *entry = find(m_root, path, depth);
    if (!entry)
        return 0;
    if (entry->m_type != 1)
        return 0;
    const int *value = entry->m_color.value();
    if (int both = color && value)
        *color = *value;
    return 1;
}
