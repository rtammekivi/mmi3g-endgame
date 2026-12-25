/* cflags: -gcc=3.3 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _Flt=0x09a61148 _Dbl=0x09a611e8 _LDbl=0x09a61100 __fpscr_values=0x09a61230 */
struct SFloatLimits {
    char m_0[40];
    float m_maximum;
};

struct SDoubleLimits {
    char m_0[40];
    double m_maximum;
};

extern "C" const SFloatLimits _Flt;
extern "C" const SDoubleLimits _Dbl;
extern "C" const SDoubleLimits _LDbl;

extern float maximumFloat __asm__("d_09d0d208");
extern float minimumFloat __asm__("d_09d0d20c");
extern double maximumDouble __asm__("d_09d0d1f8");
extern double minimumDouble __asm__("d_09d0d200");
extern double maximumLongDouble __asm__("d_09d0d1e8");
extern double minimumLongDouble __asm__("d_09d0d1f0");

void staticInitLimits() __asm__("FUN_08d32f78");

void staticInitLimits()
{
    minimumFloat = -_Flt.m_maximum;
    maximumFloat = _Flt.m_maximum;
    minimumDouble = -_Dbl.m_maximum;
    maximumDouble = _Dbl.m_maximum;
    minimumLongDouble = -_LDbl.m_maximum;
    maximumLongDouble = _LDbl.m_maximum;
}
