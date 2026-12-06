/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern const char nameDefault[] __asm__("s_095f74e4");
extern const char name0[] __asm__("s_095f74ec");
extern const char name1[] __asm__("s_095f74f4");
extern const char name2[] __asm__("s_095f74fc");
extern const char name3[] __asm__("s_095f7508");
extern const char name4[] __asm__("s_095f7514");
extern const char name5[] __asm__("s_095f751c");

const char *ipodStateName(unsigned id) __asm__("FUN_08790838");

const char *ipodStateName(unsigned id)
{
    const char *name = nameDefault;
    switch (id) {
    case 0:
        name = name0;
        break;
    case 1:
        name = name1;
        break;
    case 2:
        name = name2;
        break;
    case 3:
        name = name3;
        break;
    case 4:
        name = name4;
        break;
    case 5:
        name = name5;
        break;
    }
    return name;
}
