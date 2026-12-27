/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

extern const signed char g_nameKinds[] __asm__("d_09437f70");

int xacGetNameKind(unsigned name) __asm__("FUN_08282770");

int xacGetNameKind(unsigned name)
{
    return g_nameKinds[(name >> 28) & 15];
}
