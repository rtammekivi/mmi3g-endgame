/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

class CNavConfigFile {
public:
    void constructGeoIndex(const char *name) __asm__("FUN_08f05fec");
    void constructLinearizer(const char *name) __asm__("FUN_08f0c530");
};

extern CNavConfigFile geoIndexConfig __asm__("d_09d46a54");
extern CNavConfigFile linearizerConfig __asm__("d_09d5e734");
extern const char geoIndexConfigName[] __asm__("s_0991d7c4");
extern const char linearizerConfigName[] __asm__("s_0991e670");

void initializeGeoIndexConfig(int initialize, int priority) __asm__("FUN_08f06188");
void initializeLinearizerConfig(int initialize, int priority) __asm__("FUN_08f0c600");

void initializeGeoIndexConfig(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        geoIndexConfig.constructGeoIndex(geoIndexConfigName);
}

void initializeLinearizerConfig(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        linearizerConfig.constructLinearizer(linearizerConfigName);
}
