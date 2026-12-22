/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: sscanf=0x0804b4d8 strstr=0x0804ae2c */

extern "C" char *strstr(const char *text, const char *pattern);
extern "C" int sscanf(const char *text, const char *format, ...);

extern const char s_idPrefix[] __asm__("s_094253a4");
extern const char s_idFormat[] __asm__("s_09425358");

class CGtmDirectory {
public:
    int getGuidedTourId(const char *name) __asm__("FUN_0823271c");
};

int CGtmDirectory::getGuidedTourId(const char *name)
{
    int id = 0;
    if (name) {
        const char *text = strstr(name, s_idPrefix);
        if (text)
            sscanf(text, s_idFormat, &id);
    }
    return id;
}
