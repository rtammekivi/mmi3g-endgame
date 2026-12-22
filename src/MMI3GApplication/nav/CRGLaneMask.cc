/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN11CRGLaneMaskC1Ev=0x08295d98 */

class CRGLaneMask {
public:
    CRGLaneMask();
    void add(const short &lanes) __asm__("FUN_0828c574");

    short m_all;
    short m_added;
};

int getLanes(int kind) __asm__("FUN_0828c546");
short getAddedLanes(int kind, int previous) __asm__("FUN_0828c588");

short getAddedLanes(int kind, int previous)
{
    CRGLaneMask mask;
    int before = getLanes(previous);
    int lanes = getLanes(kind);
    if (before != lanes) {
        mask.m_added = (lanes ^ before) & lanes;
        mask.add(mask.m_added);
    }
    return mask.m_all;
}
