/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */

int isValidId(int id) __asm__("FUN_08282790");
int isSameNode(int left, int right) __asm__("FUN_082235cc");

class CNodeIds {
public:
    unsigned size() const __asm__("FUN_0820eb2c");
    const int &operator[](unsigned index) const __asm__("FUN_0820eb52");

private:
    int m_data[6];
};

class CNodeList {
public:
    int contains(int id) const __asm__("FUN_0820eba8");

private:
    int m_name;
    CNodeIds m_ids;
};

int CNodeList::contains(int id) const
{
    int found = 0;
    for (unsigned i = 0; i < m_ids.size() && isValidId(m_ids[i]) && !found; i++)
        found = isSameNode(m_ids[i], id);
    return found;
}
