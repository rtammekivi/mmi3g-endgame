/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char fileCGGlobeRenderer[] __asm__("s_09a094c0");
extern float globeViewX __asm__("d_09d89cec");
extern float globeViewY __asm__("d_09d89ce8");

struct SGGlobeLabel {
    int m_label[5];
    float m_x;
    float m_y;
};

int compareGlobeLabels(SGGlobeLabel *const *first, SGGlobeLabel *const *second) __asm__("FUN_092e052c");

int compareGlobeLabels(SGGlobeLabel *const *first, SGGlobeLabel *const *second)
{
    if (int both = first && second) {
        float viewX = globeViewX;
        float viewY = globeViewY;
        const SGGlobeLabel *a = *first;
        const SGGlobeLabel *b = *second;
        return a->m_x * viewX + a->m_y * viewY < b->m_x * viewX + b->m_y * viewY ? 1 : -1;
    }
    hbAssertFailed(199, fileCGGlobeRenderer);
    return 0;
}
