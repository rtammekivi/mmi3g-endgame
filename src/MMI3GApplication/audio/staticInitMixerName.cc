/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBString;
void stringInit(CHBString *s, const char *text) __asm__("FUN_08078040");
void stringFini(CHBString *s) __asm__("FUN_08077774");

extern CHBString mixerName __asm__("d_09cd90cc");
extern const char mixerNameText[] __asm__("s_09493fdc");

void staticInitMixerName(int initialize, int priority) __asm__("FUN_08363ebc");

void staticInitMixerName(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        stringInit(&mixerName, mixerNameText);
    g = priority == k && initialize == 0;
    if (int c = g)
        stringFini(&mixerName);
}
