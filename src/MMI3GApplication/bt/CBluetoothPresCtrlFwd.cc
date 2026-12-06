/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFilePresCtrl[] __asm__("s_0963a30c");

class CBluetoothPresCtrlFwd;

class CBluetoothPresCtrlProxy {
public:
    int req(CBluetoothPresCtrlFwd *l, int a, int b) __asm__("FUN_0848a880");
};

class CBluetoothPresCtrlFwd {
public:
    int fwd(int a, int b) __asm__("FUN_087f3fd8");

private:
    int m_0[5];
    CBluetoothPresCtrlProxy *m_proxy;
};

int CBluetoothPresCtrlFwd::fwd(int a, int b)
{
    if (m_proxy)
        return m_proxy->req(this, a, b);
    hbAssertFailed(0x200, sourceFilePresCtrl);
    return 0;
}
