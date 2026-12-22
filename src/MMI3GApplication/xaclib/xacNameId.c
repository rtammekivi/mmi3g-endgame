/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */

#define XAC_HAS_SHORT_NUMBER(id) \
    (((id) & 0xc0000000) == 0x40000000 || ((id) & 0xc0000000) == 0x80000000 || ((id) & 0xe0000000) == 0xc0000000)

unsigned xacIsNameId(unsigned id) __asm__("FUN_08282790");
unsigned xacMakeNameId(unsigned kind, unsigned area, unsigned number) __asm__("FUN_082828dc");

unsigned xacIsNameId(unsigned id)
{
    if (XAC_HAS_SHORT_NUMBER(id))
        return (id & 0xffff) != 0xffff;
    return (id & 0x3ffff) != 0x3ffff;
}

unsigned xacMakeNameId(unsigned kind, unsigned area, unsigned number)
{
    if (XAC_HAS_SHORT_NUMBER(kind))
        return (area & 0xfff) << 16 | (number & 0xffff) | kind;
    return (area & 0x3ff) << 18 | (number & 0x3ffff) | kind;
}
