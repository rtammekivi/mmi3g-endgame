/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CUsbStubMsg0x202C1ERKiij=0x089becfc _ZN16CUsbStubMsg0x202nwEj=0x0807e738 */

struct CUsbStubMsg0x202 {
    CUsbStubMsg0x202(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[200];
};

struct CUsbStubReq {
    int m_id;
    int m_4;
    int m_8[2];
};

CUsbStubMsg0x202 *makeStubMsg(int unused, CUsbStubReq *req) __asm__("FUN_089c21fc");

CUsbStubMsg0x202 *makeStubMsg(int unused, CUsbStubReq *req)
{
    return new CUsbStubMsg0x202(req->m_8[0], 0x202, req->m_id);
}
