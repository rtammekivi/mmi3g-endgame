/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CPIPodCtrl.h"
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

extern const CHBTraceInfo traceFolderResp __asm__("d_09cf89bc");
extern const char msgFolderRespA[] __asm__("s_095f46ec");
extern const char msgFolderRespB[] __asm__("s_095f4744");
extern const char msgFolderRespC[] __asm__("s_095f4768");
extern const char msgFolderRespD[] __asm__("s_095f4788");

class CPIPodFolderResponses {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7(int a);
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void responseFolder(const unsigned long long &a, const unsigned long long &b, const CHBString &c,
                                const CPFolderPath &d, const long long &e);
};

class CPIPodListFolder {
public:
    void setFolder(CPFolderPath &path, int a, const CPFolderPathEntry &e, const CHBString &n) __asm__("FUN_0878a014");
};

class CPIPodCtrlFolder {
public:
    void folderResult(int kind, const CPFolderPathEntry &e, const CHBString &q, CPFolderPath &path, int a)
        __asm__("FUN_0878adf4");

    int m_0[10];
    CPIPodFolderResponses *m_responses;
};

void CPIPodCtrlFolder::folderResult(int kind, const CPFolderPathEntry &e, const CHBString &q, CPFolderPath &path, int a)
{
    CHBTrace trace(&traceFolderResp);
    CPIPodData &data = *(CPIPodData *)((char *)this + 52);
    if (data.m_status == 3) {
        data.setStatus(0);
        switch (kind) {
        case 1:
            if (trace.isEnabled(64))
                trace.debug(msgFolderRespA, q.c_str(), e.m_title.c_str(), e.m_id, path.last().m_name.c_str(),
                            path.last().m_id);
            ((CPIPodListFolder *)((char *)this + 0x29c))->setFolder(path, a, e, e.m_name);
            *(CHBString *)((char *)this + 0x42c) = e.m_title;
            m_responses->responseFolder(e.m_id, path.last().m_id, q, path, (long long)a);
            *(int *)((char *)this + 0x428) = 0;
            break;
        case 2:
            trace.info(msgFolderRespB);
            m_responses->vf7(0);
            break;
        default:
            trace.error(msgFolderRespC);
            m_responses->vf7(1);
        }
    } else {
        trace.error(msgFolderRespD, CPIPodData::statusName(data.m_status));
    }
}
