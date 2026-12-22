/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CTIMTunerEngineeringProxy {
public:
    static CTIMTunerEngineeringProxy *getProxy(const char *roleName) __asm__("FUN_091baba8");
    void requestTriggerDebugCommand(int command, int param1, int param2) __asm__("FUN_091bacf8");
};

struct CTIMDebugParameter;

extern int readDebugParameter(const char *section, const CTIMDebugParameter &name, int *value) __asm__("FUN_0807c07c");
extern const char d_09d07b30[] __asm__("d_09d07b30");
extern const CTIMDebugParameter d_09d07b20 __asm__("d_09d07b20");
extern const CTIMDebugParameter d_09d07b10 __asm__("d_09d07b10");
extern const CTIMDebugParameter d_09d07b00 __asm__("d_09d07b00");
extern CTIMTunerEngineeringProxy *debugProxy __asm__("d_09a5046c");
extern const char s_0970eb58[] __asm__("s_0970eb58");
int triggerTIMDebugCommand() __asm__("FUN_089a4b60");

int triggerTIMDebugCommand()
{
    int command = 0;
    int param1 = 0;
    int param2 = 0;
    readDebugParameter(d_09d07b30, d_09d07b20, &command);
    readDebugParameter(d_09d07b30, d_09d07b10, &param1);
    readDebugParameter(d_09d07b30, d_09d07b00, &param2);
    if (!debugProxy)
        debugProxy = CTIMTunerEngineeringProxy::getProxy(s_0970eb58);
    if (debugProxy)
        debugProxy->requestTriggerDebugCommand(command, param1, param2);
    return 0;
}
