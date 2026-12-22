/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CHBMOSTConfigManagerStatic {
public:
    void construct() __asm__("FUN_08c58fe4");
    void destroy() __asm__("FUN_08c59afc");
};

class CHBDmsSqlFacadeMux {
public:
    void construct() __asm__("FUN_08f603b4");
    void destroy() __asm__("FUN_08f60df4");
};

extern CHBMOSTConfigManagerStatic mostConfigManager __asm__("d_09d0a818");
extern CHBDmsSqlFacadeMux hBDmsSqlFacadeMux __asm__("d_09d7695c");

void staticInitHBMOSTConfigManager(int initialize, int priority) __asm__("FUN_08c59b1c");

void staticInitHBMOSTConfigManager(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        mostConfigManager.construct();
    if (int now = priority == 0xffff && initialize == 0)
        mostConfigManager.destroy();
}

void staticInitHBDmsSqlFacadeMux(int initialize, int priority) __asm__("FUN_08f60e14");

void staticInitHBDmsSqlFacadeMux(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        hBDmsSqlFacadeMux.construct();
    if (int now = priority == 0xffff && initialize == 0)
        hBDmsSqlFacadeMux.destroy();
}
