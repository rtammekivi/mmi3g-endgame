/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */
class CHBStream;

class CHBIPCEvent {
public:
    void read(CHBStream &stream) __asm__("FUN_0804eb1a");
    void write(CHBStream &stream) const __asm__("FUN_0804eaf4");
    void *castTo(const void *type) __asm__("FUN_0804e740");
    void *castToBase(const void *type) __asm__("FUN_0804ecc4");
};

extern const char ipcEventType[] __asm__("d_0808060c");
CHBStream &readEvent(CHBIPCEvent &event, CHBStream &stream) __asm__("FUN_0804e768");
CHBStream &writeEvent(const CHBIPCEvent &event, CHBStream &stream) __asm__("FUN_0804e788");

CHBStream &readEvent(CHBIPCEvent &event, CHBStream &stream)
{
    event.read(stream);
    return stream;
}

CHBStream &writeEvent(const CHBIPCEvent &event, CHBStream &stream)
{
    event.write(stream);
    return stream;
}

void *CHBIPCEvent::castTo(const void *type)
{
    if (type == ipcEventType)
        return this;
    return castToBase(type);
}
