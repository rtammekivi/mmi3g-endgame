/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
struct SProfile;

class CRouteOption {
public:
    int store(SProfile *profile) __asm__("FUN_0829b1a8");
    int write(SProfile *profile) __asm__("FUN_0829b140");
    void release() __asm__("FUN_0829b194");

    int m_0[6];
    int m_isOpen;
};

int CRouteOption::store(SProfile *profile)
{
    if (write(profile))
        return 1;
    release();
    m_isOpen = 0;
    return 0;
}
