/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
struct CHBThreadAttributes {
    int m_0[3];
};

extern const CHBThreadAttributes defaultAttributes __asm__("d_093d604c");
int hbSendCommand(const CHBThreadAttributes *attributes, int command, int p2, int p3) __asm__("FUN_08080908");

int hbRequestShutdown() __asm__("FUN_08081b24");

int hbRequestShutdown()
{
    CHBThreadAttributes attributes = defaultAttributes;
    return hbSendCommand(&attributes, 3, 0, 2) != -1;
}
