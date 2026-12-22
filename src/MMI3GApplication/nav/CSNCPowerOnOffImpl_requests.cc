/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CSNCStateMachine {
public:
    void trigger(int level, const char *name) __asm__("FUN_08df1e54");
};

extern const char textCancelRequestPowerDown[] __asm__("s_09412500");
extern const char textSecond[] __asm__("s_09412528");

class CSNCPowerOnOffImpl {
public:
    void cancelRequestPowerDown() __asm__("FUN_081e8ce0");
    void requestPowerDown() __asm__("FUN_081e8d24");
    void sendOrder(int order) __asm__("FUN_081e8b8c");

private:
    char m_state[152];
    CSNCStateMachine m_machine;
};

void CSNCPowerOnOffImpl::cancelRequestPowerDown()
{
    m_machine.trigger(2, textCancelRequestPowerDown);
    sendOrder(3031);
}

void CSNCPowerOnOffImpl::requestPowerDown()
{
    m_machine.trigger(2, textSecond);
    sendOrder(3028);
}
