/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringaSERKS_=0x080641d0 _ZN11CNetOp84aa3C1Ev=0x08f7bf24 _ZN11CNetOp84aa3D1Ev=0x08f7bfd8 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CTelDevApi.h"

extern const CHBTraceInfo trace_phone5 __asm__("d_09cddca4");
extern const char msg_evnt_netop[] __asm__("s_0952ff44");
extern const char msg_resp_netop[] __asm__("s_0952eac4");

class CNetOp84aa3 {
public:
    CNetOp84aa3();
    ~CNetOp84aa3();
    CHBString m_code;
    CHBString m_name;
    CHBString m_shortName;
    int m_12;
    int m_mode;
};

class CPhoneBase5 {
public:
    virtual ~CPhoneBase5();
    char m_4[16];
};

class CPhoneSub5 {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5();
    virtual void s6(const CNetOp84aa3 &op);
    virtual void s7(const int &mode);
};

class CPhoneNetOp : public CPhoneBase5, public CPhoneSub5 {
public:
    void Evnt_PhoneEvNetworkoperator(const CHBString &code, const CHBString &name, const CHBString &shortName, const int &mode, int gcf) __asm__("FUN_084aa344");
    void Resp_GetNetworkOperator(const CHBString &code, const CHBString &name, const CHBString &shortName, const int &mode, const int &res, int gcf) __asm__("FUN_084a7388");
};

void CPhoneNetOp::Evnt_PhoneEvNetworkoperator(const CHBString &code, const CHBString &name, const CHBString &shortName, const int &mode, int gcf)
{
    CHBTrace trace(&trace_phone5);
    trace.info(msg_evnt_netop, code.c_str(), name.c_str(), shortName.c_str(), mode, gcf);
    CNetOp84aa3 op;
    op.m_12 = 0;
    if (gcf == 0) {
        op.m_code = code;
        op.m_name = name;
        op.m_shortName = shortName;
        op.m_mode = mode;
        s6(op);
        s7(mode);
    }
}

void CPhoneNetOp::Resp_GetNetworkOperator(const CHBString &code, const CHBString &name, const CHBString &shortName, const int &mode, const int &res, int gcf)
{
    CHBTrace trace(&trace_phone5);
    trace.info(msg_resp_netop, code.c_str(), name.c_str(), shortName.c_str(), mode, res, gcf);
    CNetOp84aa3 op;
    op.m_12 = 0;
    if (res == 0 && gcf == 0) {
        op.m_code = code;
        op.m_name = name;
        op.m_shortName = shortName;
        op.m_mode = mode;
        s6(op);
        s7(mode);
    }
}

extern const CHBTraceInfo trace_ussd __asm__("d_09cddcec");
extern const char msg_ussd[] __asm__("s_0953323c");
extern const char nm_data[] __asm__("s_09532a6c");
extern const char nm_dcs[] __asm__("s_09533268");
extern const char nm_state[] __asm__("s_0953322c");

class CPhoneApiUssd {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69();
    virtual void Evnt_PhoneEvUssd(const CHBString &data, const int &dcs, const int &state, int err);
    void HandleEvnt_PhoneEvUssd(CBSSArgs *msg) __asm__("FUN_084b0164");
};

void CPhoneApiUssd::HandleEvnt_PhoneEvUssd(CBSSArgs *msg)
{
    CHBTrace trace(&trace_ussd);
    trace.info(msg_ussd);
    register int err __asm__("r10") = 0;
    CHBString data;
    int dcs = err;
    int state = err;
    int ok0 = 0;
    if (msg->getString(nm_data, &data))
        ok0 = 1;
    int ok1 = 0;
    if (ok0 && msg->getInt(nm_dcs, &dcs))
        ok1 = 1;
    int good1 = ok1 != 0;
    if (!good1 || !msg->getInt(nm_state, &state))
        err = 1;
    Evnt_PhoneEvUssd(data, dcs, state, err);
}
