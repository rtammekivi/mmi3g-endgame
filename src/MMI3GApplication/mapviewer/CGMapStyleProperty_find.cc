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
    char m_6[6];
    SGStyleEntry *m_children;
    CGStyleColor m_color;
};

class CGMapStylePropertyDB {
public:
    int findColor(const int *path, int depth, int *color) __asm__("FUN_08d1dd3c");

private:
    static int isMissing(const SGStyleEntry *node, const int *path) { return node->m_children == 0 || path == 0; }
    SGStyleEntry *findChild(SGStyleEntry *node, int name) __asm__("FUN_08d1dc2e");
    SGStyleEntry *find(SGStyleEntry *node, const int *path, int depth) __asm__("FUN_08d1dc68");

    SGStyleEntry *m_root;
};

SGStyleEntry *CGMapStylePropertyDB::find(SGStyleEntry *node, const int *path, int depth)
{
    if (!node || isMissing(node, path))
        return 0;
    int rest = depth;
    SGStyleEntry *child = findChild(node, *path++);
    rest--;
    if (child) {
        if (rest) {
            SGStyleEntry *found = find(child, path, rest);
            if (found)
                return found;
            child = findChild(node, '*');
            if (!child)
                return 0;
            while (rest > 0) {
                SGStyleEntry *found = find(child, path, rest);
                if (found)
                    return found;
                rest--;
                path++;
            }
            return 0;
        } else {
            return child;
        }
    } else {
        if (rest) {
            child = findChild(node, '*');
            if (!child)
                return 0;
            while (rest > 0) {
                SGStyleEntry *found = find(child, path, rest);
                if (found)
                    return found;
                rest--;
                path++;
            }
            return 0;
        } else {
            return 0;
        }
    }
}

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
