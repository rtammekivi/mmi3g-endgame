/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN16SManeuverOptionsC1Ei=0x082d2b98 _ZN16SManeuverOptionsC1Ev=0x082d2844 */
struct SManeuverOptions {
    SManeuverOptions();
    SManeuverOptions(int flags);
    int m_flags;
};

struct SManeuverConfig {
    int m_action;
    int m_flags;
    void (*m_function)();
};


extern SManeuverConfig s_mapConfigs[3] __asm__("d_09cd11c4");
extern SManeuverConfig s_arrowConfigs[4] __asm__("d_09cd1194");
extern SManeuverConfig s_quietConfigs[5] __asm__("d_09cd1158");

void setConfig(SManeuverConfig *config, int action, SManeuverOptions options, void (*function)()) __asm__("FUN_082d27e4");

void initManeuverConfigs() __asm__("FUN_082d2bb0");

void initManeuverConfigs()
{
    setConfig(&s_mapConfigs[0], 21, SManeuverOptions(8), 0);
    setConfig(&s_mapConfigs[1], 8, SManeuverOptions(8), 0);
    setConfig(&s_mapConfigs[2], 0, SManeuverOptions(), 0);
    setConfig(&s_arrowConfigs[0], 21, SManeuverOptions(8), 0);
    setConfig(&s_arrowConfigs[1], 8, SManeuverOptions(8), 0);
    setConfig(&s_arrowConfigs[2], 31, SManeuverOptions(1), 0);
    setConfig(&s_arrowConfigs[3], 0, SManeuverOptions(), 0);
    setConfig(&s_quietConfigs[0], 31, SManeuverOptions(1), 0);
    setConfig(&s_quietConfigs[1], 31, SManeuverOptions(2), 0);
    setConfig(&s_quietConfigs[2], 31, SManeuverOptions(4), 0);
    setConfig(&s_quietConfigs[3], 31, SManeuverOptions(8), 0);
    setConfig(&s_quietConfigs[4], 0, SManeuverOptions(), 0);
}
