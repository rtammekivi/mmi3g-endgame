/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
struct SLaneInfo;

unsigned int isHidden(const SLaneInfo *lane) __asm__("FUN_0829b6b4");
int isOpposite(const SLaneInfo *lane) __asm__("FUN_0828afcc");
int isLaneVisible(const SLaneInfo *lane) __asm__("FUN_0829bab0");

int isLaneVisible(const SLaneInfo *lane)
{
    int result = 0;
    if (isHidden(lane) && !isOpposite(lane))
        result = 1;
    return result;
}
