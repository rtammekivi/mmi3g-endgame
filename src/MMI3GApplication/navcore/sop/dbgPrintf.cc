/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fdefer-pop */
/* asmtree-syms: memcpy=0x08049910 */
class CDbgChannel {
public:
    virtual void unknown0();
    virtual void unknown1();
    virtual void unknown2();
    virtual void unknown3();
    virtual void unknown4();
    virtual void unknown5();
    virtual void unknown6();
    virtual void unknown7();
    virtual void unknown8();
    virtual void unknown9();
    virtual void print(int level, const char *format, __builtin_va_list arguments);
};

void dbgPrintf(CDbgChannel *channel, int level, const char *format, ...) __asm__("FUN_08ede47c");

void dbgPrintf(CDbgChannel *channel, int level, const char *format, ...)
{
    __builtin_va_list arguments;
    __builtin_stdarg_start(arguments, format);
    channel->print(level, format, arguments);
    __builtin_va_end(arguments);
}
