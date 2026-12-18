/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9S3040DataC1EPv=0x091a5ec8 _ZN9S3040DataD1Ev=0x091a5edc _ZN14FolderList4764C1EPv=0x088343e4 _ZN14FolderList4764D1Ev=0x08834018 memset=0x0804b7cc */
#include "CHBTrace.h"
#include "CHBString.h"

extern "C" void *memset(void *, int, unsigned int);

class CBthsHmiSmsB {
public:
    int bthsId() const __asm__("FUN_08825314");
    char m_0[0x57c];
    int m_57c[3];
    int m_busy;
    int m_id;
};

struct WrapSmsB {
    int m_0[3];
    CBthsHmiSmsB *m_hmi;
};

struct State2c98 {
    char m_0[0x68];
    int m_68;
    char m_6c[0x74 - 0x6c];
    int m_74;
    char m_78[0xb8 - 0x78];
    int m_b8;
    CHBString m_bc;
    char m_c0[0xc8 - 0xc0];
    int m_c8;
    int m_cc;
    int m_d0;
    int m_d4;
    int m_d8;
};

struct Sub20_4764 {
    char m_0[20];
    State2c98 *m_14;
};

struct S3040Data {
    unsigned char m_0;
    char m_pad[3];
    int m_4;
    int m_8;
    S3040Data(void *p);
    ~S3040Data();
};

class CSmsProxy3040 {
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
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89();
    virtual int v90(int flag, int a, int b, int status, int reqId);
};

struct StorageEntry45d4 {
    int m_type;
    unsigned short m_4;
    unsigned short m_6;
};

struct StorageList45d4 {
    int m_count;
    StorageEntry45d4 *at(int i) const __asm__("FUN_0883446c");
};

struct StorageOut45d4 {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
};

struct FolderList4764 {
    int m_count;
    int m_pad[4];
    FolderList4764(void *src);
    ~FolderList4764();
    StorageEntry45d4 *at(int i) __asm__("FUN_0883446c");
};

extern const CHBTraceInfo trace_2c98 __asm__("d_09cfd298");
extern const char msg_2c98a[] __asm__("s_0966140c");
extern const char msg_2c98b[] __asm__("s_09661428");
extern const char msg_2c98c[] __asm__("s_09661458");
extern const char msg_2c98d[] __asm__("s_0966145c");

extern const CHBTraceInfo trace_3040 __asm__("d_09cfd268");
extern const char msg_3040a[] __asm__("s_09661504");
extern const char msg_3040c[] __asm__("s_09661528");

extern const CHBTraceInfo trace_45d4 __asm__("d_09cfd1e4");
extern const char msg_45d4a[] __asm__("s_09661ae4");
extern const char msg_45d4b[] __asm__("s_09661b08");
extern const char msg_45d4c[] __asm__("s_09661b44");

extern const CHBTraceInfo trace_4764 __asm__("d_09cfd28c");
extern const char msg_4764a[] __asm__("s_09661b74");
extern const char msg_4764b[] __asm__("s_09661b98");
extern const char msg_4764c[] __asm__("s_09661bd0");
extern const char msg_4764d[] __asm__("s_09661c0c");

typedef int (*VFn2c98)(char *, CHBString, int, int, int);

class CBthsSMSParkedB {
public:
    int onGetSmsc(int reqId) __asm__("FUN_08832c98");
    int onGetSmsSettings(int reqId) __asm__("FUN_08833040");
    void onSMStoragesUpdate(const StorageList45d4 *lst, const int *state) __asm__("FUN_088345d4");
    int onSMSBufferState() __asm__("FUN_08834764");

private:
    char m_0[20];
    Sub20_4764 m_14;
    char m_2c[0x40 - 0x2c];
    WrapSmsB m_40;
};

int CBthsSMSParkedB::onGetSmsc(int reqId)
{
    CHBTrace trace(&trace_2c98);
    if (trace.isEnabled(64))
        trace.debug(msg_2c98a, m_40.m_hmi->bthsId());
    register int t0 __asm__("r0") = 145;
    int type = t0;
    int st = m_14.m_14->m_d8;
    if (st == 2) {
        CHBString num(m_14.m_14->m_bc);
        __asm__("" : "+r"(st) : "r"(this), "r"(this), "r"(this), "r"(this));
        const char *s = num.c_str();
        if (s == 0 || *s != '+')
            type = 129;
        if (st != 2) {
            if (trace.isEnabled(64))
                trace.debug(msg_2c98b, m_40.m_hmi->bthsId());
            register char *h __asm__("r0") = (char *)m_40.m_hmi;
            register int k __asm__("r1") = 0x134;
            __asm__("" : "+r"(k));
            char *p = *(char **)(h + k);
            if (p != 0) {
                k += 8;
                char *vt = *(char **)p + k;
                __asm__("" : "+r"(vt));
                (*(VFn2c98 *)(vt + 28))(p, CHBString(msg_2c98c), type, 1, reqId);
            }
        } else {
            register char *h __asm__("r0") = (char *)m_40.m_hmi;
            register int k __asm__("r1") = 0x134;
            __asm__("" : "+r"(k));
            char *p = *(char **)(h + k);
            if (p != 0) {
                k += 8;
                (*(VFn2c98 *)(*(char **)p + k + 28))(p, num, type, 1, reqId);
            }
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(msg_2c98d, m_40.m_hmi->bthsId());
        register char *h __asm__("r0") = (char *)m_40.m_hmi;
        register int k __asm__("r1") = 0x134;
        __asm__("" : "+r"(k));
        char *p = *(char **)(h + k);
        if (p != 0) {
            k += 8;
            char *vt = *(char **)p + k;
            (*(VFn2c98 *)(vt + 28))(p, CHBString(msg_2c98c), 145, 1, reqId);
        }
    }
    __asm__("" : : "m"(type));
    return 1;
}

int CBthsSMSParkedB::onGetSmsSettings(int reqId)
{
    CHBTrace trace(&trace_3040);
    if (trace.isEnabled(64))
        trace.debug(msg_3040a, m_40.m_hmi->bthsId());
    int a = 0;
    int b = 0;
    int st = m_14.m_14->m_c8;
    if (st == 2) {
        S3040Data d(&m_14.m_14->m_68);
        if (d.m_4 == 1)
            a = 1;
        if (d.m_8 == 1)
            b = 1;
        unsigned char fl = d.m_0;
        __asm__("" : "+r"(st) : "r"(this), "r"(this), "r"(this), "r"(this));
        if (st != 2) {
            if (trace.isEnabled(64))
                trace.debug(msg_2c98b, m_40.m_hmi->bthsId());
            register char *h __asm__("r0") = (char *)m_40.m_hmi;
            register int k __asm__("r1") = 0x134;
            __asm__("" : "+r"(k));
            CSmsProxy3040 *p = *(CSmsProxy3040 **)(h + k);
            if (p != 0)
                p->v90(fl, a, b, 4, reqId);
        } else {
            register char *h __asm__("r0") = (char *)m_40.m_hmi;
            register int k __asm__("r1") = 0x134;
            __asm__("" : "+r"(k));
            CSmsProxy3040 *p = *(CSmsProxy3040 **)(h + k);
            if (p != 0)
                p->v90(fl, a, b, 1, reqId);
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(msg_3040c, m_40.m_hmi->bthsId());
        register char *h __asm__("r0") = (char *)m_40.m_hmi;
        register int k __asm__("r1") = 0x134;
        __asm__("" : "+r"(k));
        CSmsProxy3040 *p = *(CSmsProxy3040 **)(h + k);
        if (p != 0)
            p->v90(0, 0, 0, 4, reqId);
    }
    return 1;
}

void CBthsSMSParkedB::onSMStoragesUpdate(const StorageList45d4 *lst, const int *state)
{
    CHBTrace trace(&trace_45d4);
    if (trace.isEnabled(64))
        trace.debug(msg_45d4a, m_40.m_hmi->bthsId());
    StorageOut45d4 arr[3];
    memset(arr, 0, sizeof(arr));
    int i = 0;
    arr[1].m_4 = 1;
    arr[2].m_4 = 2;
    if (*state == 2) {
    loop:
        if (i < lst->m_count) {
            int t = lst->at(i)->m_type;
            __asm__("" : "+r"(i), "+r"(lst) : "r"(t));
            i++;
            if (t != 1) goto loop;
            i--;
            __asm__("" : : "r"(lst), "r"(lst) : "memory");
        }
        if (i < lst->m_count) {
            for (unsigned int j = 0; j < 3; j++) {
                arr[j].m_8 = lst->at(i)->m_4;
                arr[j].m_c = lst->at(i)->m_6;
                if (lst->at(i)->m_4 < lst->at(i)->m_6) {
                    register char *h __asm__("r0") = (char *)m_40.m_hmi;
                    register int k __asm__("r1") = 0x134;
                    __asm__("" : "+r"(k));
                    char *p = *(char **)(h + k);
                    if (p != 0) {
                        register char *vt __asm__("r0") = *(char **)p;
                        k += 32;
                        typedef void (*Fn)(char *, int);
                        register Fn fn __asm__("r0") = *(Fn *)(vt + k);
                        fn(p, 0);
                    }
                } else {
                    register char *h __asm__("r0") = (char *)m_40.m_hmi;
                    register int k __asm__("r1") = 0x134;
                    __asm__("" : "+r"(k));
                    char *p = *(char **)(h + k);
                    if (p != 0) {
                        register char *vt __asm__("r0") = *(char **)p;
                        k += 32;
                        typedef void (*Fn)(char *, int);
                        register Fn fn __asm__("r0") = *(Fn *)(vt + k);
                        fn(p, 1);
                    }
                }
            }
        } else {
            if (trace.isEnabled(64))
                trace.debug(msg_45d4b, m_40.m_hmi->bthsId());
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(msg_45d4c, m_40.m_hmi->bthsId());
    }
}

int CBthsSMSParkedB::onSMSBufferState()
{
    CHBTrace trace(&trace_4764);
    if (trace.isEnabled(64))
        trace.debug(msg_4764a, m_40.m_hmi->bthsId());
    register Sub20_4764 *sub __asm__("r13") = &m_14;
    __asm__("" : "+r"(sub));
    int status = 1;
    int state = 0;
    register State2c98 *s __asm__("r5") = sub->m_14;
    int kcc = 0xcc;
    __asm__("" : "+r"(kcc) : "r"(s));
    if (*(int *)((char *)s + kcc) == 2) {
        FolderList4764 lst(&s->m_74);
        int i = 0;
        while (i < lst.m_count && lst.at(i)->m_type != 1)
            i++;
        if (i < lst.m_count) {
            if (lst.at(i)->m_4 < lst.at(i)->m_6) {
                state = 0;
            } else if (sub->m_14->m_d4 == 2) {
                int kb8 = 0xb8;
                __asm__("" : "+r"(kb8));
                state = (*(int *)((char *)sub->m_14 + kb8) != 0) ? 2 : 1;
            } else {
                status = 4;
                if (trace.isEnabled(64))
                    trace.debug(msg_4764b, m_40.m_hmi->bthsId());
            }
        } else {
            status = 4;
            if (trace.isEnabled(64))
                trace.debug(msg_4764c, m_40.m_hmi->bthsId());
        }
    } else {
        status = 4;
        if (trace.isEnabled(64))
            trace.debug(msg_4764d, m_40.m_hmi->bthsId());
    }
    char *h = (char *)m_40.m_hmi;
    register int k __asm__("r1") = 0x134;
    __asm__("" : "+r"(k));
    char *p = *(char **)(h + k);
    if (p != 0) {
        register char *vt __asm__("r0") = *(char **)p;
        k += 28;
        typedef void (*Fn)(char *, int, int, int);
        register Fn fn __asm__("r3") = *(Fn *)(vt + k);
        register int g __asm__("r1") = 0x588;
        register char *h0 __asm__("r0") = h;
        fn(p, state, status, *(int *)(h0 + g));
    }
    CBthsHmiSmsB *hm = m_40.m_hmi;
    hm->m_busy = 0;
    hm->m_id = -1;
    __asm__("" : : "r"(sub));
    return 1;
}
