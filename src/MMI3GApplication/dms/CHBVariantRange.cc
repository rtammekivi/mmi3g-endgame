/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
class CVariantRange {
public:
    int bound(int *other) const __asm__("FUN_083224e8");

private:
    unsigned m_kind;
    int m_first;
    int m_last;
};

int CVariantRange::bound(int *other) const
{
    int result = 0;
    if (m_kind - 1 <= 1) {
        result = m_first;
        *other = m_last;
    } else {
        *other = result;
    }
    return result;
}
