/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CSerialDeviceNameC1EPKc=0x08078040 */

class CSerialDeviceName {
public:
    CSerialDeviceName(const char *name);
    ~CSerialDeviceName() {}

    char *m_text;
};

class CSerialDevice {
public:
    void construct(const CSerialDeviceName &name) __asm__("FUN_085e4d98");
    void destroy() __asm__("FUN_085e4dc0");
};

extern CSerialDevice serialDevice5 __asm__("d_09ce1f04");
extern CSerialDevice serialDevice4 __asm__("d_09ce1efc");
extern CSerialDevice serialDevice3 __asm__("d_09ce1ef4");
extern const char pathSerial5[] __asm__("s_09594944");
extern const char pathSerial4[] __asm__("s_09594954");
extern const char pathSerial3[] __asm__("s_09594964");

void staticInitPDiagSerialDevices(int initialize, int priority) __asm__("FUN_085e4e34");

void staticInitPDiagSerialDevices(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        serialDevice5.construct(pathSerial5);
    if (int now = priority == 0xffff && initialize == 1)
        serialDevice4.construct(pathSerial4);
    if (int now = priority == 0xffff && initialize == 1)
        serialDevice3.construct(pathSerial3);
    if (int now = priority == 0xffff && initialize == 0)
        serialDevice3.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        serialDevice4.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        serialDevice5.destroy();
}
