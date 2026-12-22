/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
class CEmptyRange {
public:
    void clear() __asm__("FUN_091c9cf4");

private:
    int m_first;
    int m_count;
    int m_selected;
    int m_flags;
};

void CEmptyRange::clear()
{
    m_first = 0;
    m_count = 0;
    m_selected = -1;
    m_flags = 0;
}
