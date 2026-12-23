/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
extern const char ircSourceFile[] __asm__("s_0806ed64");

#include "irc.h"

extern "C" int main(int argc, char **argv) __asm__("FUN_08042f3c");
int main(int argc, char **argv)
{
    CGIrcConfig *config = ircReadConfig(argc, argv);
    if (config) {
        config->section("DevIrc");
        ircSetupLogs(config);
        config->section("SLogReader");
        ircStartSlogReader(config, 1);
        config->section("USBSD");
        ircStartUsbSdReader(config, 1);
        config->section("DRIVE");
        ircStartDriveReader(config, 1);
        config->section("DevIrc");
        ircStart(config, 0);
    } else
        ircError("configuration missing\n");
    ircError("terminating with code %d\n", ircExitCode());
    return ircExitCode();
}
