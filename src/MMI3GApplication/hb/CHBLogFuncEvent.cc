/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CHBLogFuncEventC1Eittt=0x0808e760 */
class CHBLogFuncEvent {
public:
    CHBLogFuncEvent(int type, unsigned short device, unsigned short functionId, unsigned short handle);

private:
    int m_type;
    unsigned short m_device;
    unsigned short m_functionId;
    int m_8;
    int m_12;
    int m_16;
};

CHBLogFuncEvent::CHBLogFuncEvent(int type, unsigned short device, unsigned short functionId, unsigned short handle)
    : m_type(type), m_device(device), m_functionId(functionId), m_8(0), m_12(0), m_16(handle)
{
}
