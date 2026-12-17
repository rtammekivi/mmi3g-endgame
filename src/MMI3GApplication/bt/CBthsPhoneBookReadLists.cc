/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CHBDateTimeC1Ev=0x08c7c4a8 _ZN11CHBDateTimeD1Ev=0x08c7c572 _ZN7SItem28C1Ev=0x08837b9c _ZN7SItem28D1Ev=0x08839334 _ZN8CHBDateXC1Ethh=0x08c7c680 _ZN8CHBTimeXC1Ehhhj=0x08c7c69a _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c __udivdi3_i4=0x0804c428 _ZN9CHBStringaSERKS_=0x080641d0 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo tr_09cfd598 __asm__("d_09cfd598");
extern const CHBTraceInfo tr_09cfd5a4 __asm__("d_09cfd5a4");
extern const CHBTraceInfo tr_09cfd5b0 __asm__("d_09cfd5b0");
extern const CHBTraceInfo tr_09cfd5bc __asm__("d_09cfd5bc");
extern const CHBTraceInfo tr_09cfd5c8 __asm__("d_09cfd5c8");
extern const CHBTraceInfo tr_09cfd5d4 __asm__("d_09cfd5d4");

extern const char str_0966413c[] __asm__("s_0966413c");
extern const char str_0966415c[] __asm__("s_0966415c");
extern const char str_09664160[] __asm__("s_09664160");
extern const char str_09664194[] __asm__("s_09664194");
extern const char str_096641b4[] __asm__("s_096641b4");
extern const char str_096641d4[] __asm__("s_096641d4");
extern const char str_096641f4[] __asm__("s_096641f4");
extern const char str_09664214[] __asm__("s_09664214");
extern const char str_09664234[] __asm__("s_09664234");
extern const CHBString g_empty_09a6b4c0 __asm__("d_09a6b4c0");

struct CHBDateTime {
    unsigned long long m_us;
    CHBDateTime() __asm__("FUN_08c7c4a8");
    ~CHBDateTime() __asm__("FUN_08c7c572");
    void setDateTime(unsigned short, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char, unsigned int) __asm__("FUN_08c7c9d8");
    unsigned long long getMicroseconds() const __asm__("FUN_08c7c634");
};

struct CHBDateX {
    int m_d;
    CHBDateX(unsigned short, unsigned char, unsigned char);
    ~CHBDateX() {}
    bool isValid() const __asm__("FUN_08c7cc54");
};

struct CHBTimeX {
    int m_t[2];
    CHBTimeX(unsigned char, unsigned char, unsigned char, unsigned int);
    ~CHBTimeX() {}
    bool isValid() const __asm__("FUN_08c7cc68");
};

struct SItem28 {
    int m_0;
    CHBString m_4;
    int m_8;
    int m_c;
    CHBString m_10;
    int m_14;
    CHBString m_18;
    SItem28() __asm__("FUN_08837b9c");
    ~SItem28() __asm__("FUN_08839334");
};

struct SEnt24 {
    int m_0;
    CHBString m_4;
    CHBString m_8;
    int m_c;
    short m_10;
    unsigned char m_12;
    unsigned char m_13;
    unsigned char m_14;
    unsigned char m_15;
    unsigned char m_16;
    unsigned char m_17;
};

struct SList24 {
    int count;
    SEnt24 *at(int) __asm__("FUN_0883a074");
};

struct SM20 {
    char pad0[0x68];
    SList24 m_68;
    char pad1[0x8c - 0x6c];
    SList24 m_8c;
    char pad2[0xb0 - 0x90];
    SList24 m_b0;
    char pad3[0xd4 - 0xb4];
    SList24 m_d4;
    char pad4[0xf8 - 0xd8];
    SList24 m_f8;
    char pad5[0x11c - 0xfc];
    SList24 m_11c;
    char pad6[0x14c - 0x120];
    int m_14c;
    int m_150;
    int m_154;
    int m_158;
    int m_15c;
    int m_160;
};

struct SCb115 {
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
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(int, int, SItem28 *, int, int, int);
};

struct SM300 {
    char pad[0x134];
    SCb115 *m_134;
};

struct CBthsPB {
    char pad0[0x14];
    SM20 *m_14;
    char pad1[0x300 - 0x18];
    SM300 *m_300;
};

extern "C" int F08825314(SM300 *) __asm__("FUN_08825314");

static inline int bothPos(int a, int b) { return a > 0 && b > 0; }

extern "C" int FUN_0883a44c(CBthsPB *self, int start, int end) {
    CHBTrace trace(&tr_09cfd5a4);
    if (trace.isEnabled(64))
        trace.debug(str_09664194, F08825314(self->m_300));
    int ret = 1;
    CHBDateTime dt;
    int count;
    SItem28 *arr;
    SM20 *m20 = self->m_14;
    int st = m20->m_160;
    SList24 *list = &m20->m_f8;
    if (st == 2) {
        int cnt = list->count;
        if (cnt > 20)
            cnt = 20;
        if (bothPos(cnt, start) && end <= cnt) {
            count = end - start + 1;
            int n = count;
            arr = new SItem28[n];
            int idx = 0;
            for (int i = start - 1; i < end; ++i) {
                arr[idx].m_0 = i + 1;
                const CHBString &s1 = list->at(i)->m_4;
                arr[idx].m_4 = s1;
                arr[idx].m_8 = 0x81;
                arr[idx].m_c = 7;
                const CHBString &s2 = list->at(i)->m_8;
                arr[idx].m_10 = s2;
                arr[idx].m_14 = list->at(i)->m_0;
                unsigned short y = list->at(i)->m_10;
                unsigned char mo = list->at(i)->m_12;
                unsigned char d = list->at(i)->m_13;
                unsigned char h = list->at(i)->m_14;
                unsigned char mi = list->at(i)->m_15;
                unsigned char s = list->at(i)->m_16;
                dt.setDateTime(y, mo, d, h, mi, s, 0);
                arr[idx].m_18.format(str_0966415c, (int)(dt.getMicroseconds() / 1000000ULL));
                ++idx;
            }
            register char *h __asm__("r3") = (char *)self->m_300;
            register int k __asm__("r1") = 0x134;
            __asm__("" : "+r"(k));
            register char *h0 __asm__("r0") = h;
            SCb115 *p = *(SCb115 **)(h0 + k);
            if (p) {
                k -= 84;
                p->v115(2, *(int *)((char *)self + k), arr, count, 1, 0);
            }
            delete[] arr;
        } else {
            ret = 0;
        }
    }
    return ret;
}

extern "C" int FUN_0883aa98(CBthsPB *self, int start, int end) {
    CHBTrace trace(&tr_09cfd5bc);
    if (trace.isEnabled(64))
        trace.debug(str_096641d4, F08825314(self->m_300));
    int ret = 1;
    CHBDateTime dt;
    int count;
    SItem28 *arr;
    SM20 *m20 = self->m_14;
    int st = m20->m_154;
    SList24 *list = &m20->m_b0;
    if (st == 2) {
        int cnt = list->count;
        if (cnt > 20)
            cnt = 20;
        if (bothPos(cnt, start) && end <= cnt) {
            count = end - start + 1;
            int n = count;
            arr = new SItem28[n];
            int idx = 0;
            for (int i = start - 1; i < end; ++i) {
                arr[idx].m_0 = i + 1;
                const CHBString &s1 = list->at(i)->m_4;
                arr[idx].m_4 = s1;
                arr[idx].m_8 = 0x81;
                arr[idx].m_c = 7;
                const CHBString &s2 = list->at(i)->m_8;
                arr[idx].m_10 = s2;
                arr[idx].m_14 = list->at(i)->m_0;
                unsigned short y = list->at(i)->m_10;
                unsigned char mo = list->at(i)->m_12;
                unsigned char d = list->at(i)->m_13;
                unsigned char h = list->at(i)->m_14;
                unsigned char mi = list->at(i)->m_15;
                unsigned char s = list->at(i)->m_16;
                dt.setDateTime(y, mo, d, h, mi, s, 0);
                arr[idx].m_18.format(str_0966415c, (int)(dt.getMicroseconds() / 1000000ULL));
                ++idx;
            }
            register char *h __asm__("r3") = (char *)self->m_300;
            register int k __asm__("r1") = 0x134;
            __asm__("" : "+r"(k));
            register char *h0 __asm__("r0") = h;
            SCb115 *p = *(SCb115 **)(h0 + k);
            if (p) {
                k -= 60;
                p->v115(1, *(int *)((char *)self + k), arr, count, 1, 0);
            }
            delete[] arr;
        } else {
            ret = 0;
        }
    }
    return ret;
}

extern "C" int FUN_0883a0ac(CBthsPB *self, int start, int end) {
    CHBTrace trace(&tr_09cfd598);
    if (trace.isEnabled(64))
        trace.debug(str_0966413c, F08825314(self->m_300));
    int ret = 1;
    CHBDateTime dt;
    int count;
    SItem28 *arr;
    SM20 *m20 = self->m_14;
    int st = m20->m_15c;
    SList24 *list = &m20->m_11c;
    if (st == 2) {
        int cnt = list->count;
        if (cnt > 20)
            cnt = 20;
        if (bothPos(cnt, start) && end <= cnt) {
            count = end - start + 1;
            int n = count;
            arr = new SItem28[n];
            int idx = 0;
            for (int i = start - 1; i < end; ++i) {
                arr[idx].m_0 = i + 1;
                const CHBString &s1 = list->at(i)->m_4;
                arr[idx].m_4 = s1;
                arr[idx].m_8 = 0x81;
                arr[idx].m_c = 7;
                const CHBString &s2 = list->at(i)->m_8;
                arr[idx].m_10 = s2;
                arr[idx].m_14 = list->at(i)->m_0;
                unsigned short y0 = list->at(i)->m_10;
                unsigned char mo0 = list->at(i)->m_12;
                unsigned char d0 = list->at(i)->m_13;
                CHBDateX date(y0, mo0, d0);
                unsigned char h0 = list->at(i)->m_14;
                unsigned char mi0 = list->at(i)->m_15;
                unsigned char s0 = list->at(i)->m_16;
                CHBTimeX time(h0, mi0, s0, 0);
                if (date.isValid() && time.isValid()) {
                    unsigned short y = list->at(i)->m_10;
                    unsigned char mo = list->at(i)->m_12;
                    unsigned char d = list->at(i)->m_13;
                    unsigned char h = list->at(i)->m_14;
                    unsigned char mi = list->at(i)->m_15;
                    unsigned char s = list->at(i)->m_16;
                    dt.setDateTime(y, mo, d, h, mi, s, 0);
                    arr[idx].m_18.format(str_0966415c, (int)(dt.getMicroseconds() / 1000000ULL));
                } else {
                    if (trace.isEnabled(64))
                        trace.debug(str_09664160, F08825314(self->m_300));
                    arr[idx].m_18 = g_empty_09a6b4c0;
                }
                ++idx;
            }
            register char *h __asm__("r3") = (char *)self->m_300;
            register int k __asm__("r1") = 0x134;
            __asm__("" : "+r"(k));
            register char *h0 __asm__("r0") = h;
            SCb115 *p = *(SCb115 **)(h0 + k);
            if (p) {
                k -= 72;
                p->v115(9, *(int *)((char *)self + k), arr, count, 1, 0);
            }
            delete[] arr;
        } else {
            ret = 0;
        }
    }
    return ret;
}

extern "C" int FUN_0883a6f8(CBthsPB *self, int start, int end) {
    CHBTrace trace(&tr_09cfd5b0);
    if (trace.isEnabled(64))
        trace.debug(str_096641b4, F08825314(self->m_300));
    int ret = 1;
    CHBDateTime dt;
    int count;
    SItem28 *arr;
    SM20 *m20 = self->m_14;
    int st = m20->m_158;
    SList24 *list = &m20->m_d4;
    if (st == 2) {
        int cnt = list->count;
        if (cnt > 20)
            cnt = 20;
        if (bothPos(cnt, start) && end <= cnt) {
            count = end - start + 1;
            int n = count;
            arr = new SItem28[n];
            int idx = 0;
            for (int i = start - 1; i < end; ++i) {
                arr[idx].m_0 = i + 1;
                const CHBString &s1 = list->at(i)->m_4;
                arr[idx].m_4 = s1;
                arr[idx].m_8 = 0x81;
                arr[idx].m_c = 7;
                const CHBString &s2 = list->at(i)->m_8;
                arr[idx].m_10 = s2;
                arr[idx].m_14 = list->at(i)->m_0;
                unsigned short y0 = list->at(i)->m_10;
                unsigned char mo0 = list->at(i)->m_12;
                unsigned char d0 = list->at(i)->m_13;
                CHBDateX date(y0, mo0, d0);
                unsigned char h0 = list->at(i)->m_14;
                unsigned char mi0 = list->at(i)->m_15;
                unsigned char s0 = list->at(i)->m_16;
                CHBTimeX time(h0, mi0, s0, 0);
                if (date.isValid() && time.isValid()) {
                    unsigned short y = list->at(i)->m_10;
                    unsigned char mo = list->at(i)->m_12;
                    unsigned char d = list->at(i)->m_13;
                    unsigned char h = list->at(i)->m_14;
                    unsigned char mi = list->at(i)->m_15;
                    unsigned char s = list->at(i)->m_16;
                    dt.setDateTime(y, mo, d, h, mi, s, 0);
                    arr[idx].m_18.format(str_0966415c, (int)(dt.getMicroseconds() / 1000000ULL));
                } else {
                    if (trace.isEnabled(64))
                        trace.debug(str_09664160, F08825314(self->m_300));
                    arr[idx].m_18 = g_empty_09a6b4c0;
                }
                ++idx;
            }
            register char *h __asm__("r3") = (char *)self->m_300;
            register int k __asm__("r1") = 0x134;
            __asm__("" : "+r"(k));
            register char *h0 __asm__("r0") = h;
            SCb115 *p = *(SCb115 **)(h0 + k);
            if (p) {
                k -= 48;
                p->v115(10, *(int *)((char *)self + k), arr, count, 1, 0);
            }
            delete[] arr;
        } else {
            ret = 0;
        }
    }
    return ret;
}

extern "C" int FUN_0883ad44(CBthsPB *self, int start, int end) {
    CHBTrace trace(&tr_09cfd5c8);
    if (trace.isEnabled(64))
        trace.debug(str_096641f4, F08825314(self->m_300));
    int ret = 1;
    CHBDateTime dt;
    int count;
    SItem28 *arr;
    SM20 *m20 = self->m_14;
    int st = m20->m_150;
    SList24 *list = &m20->m_8c;
    if (st == 2) {
        int cnt = list->count;
        if (cnt > 20)
            cnt = 20;
        if (bothPos(cnt, start) && end <= cnt) {
            count = end - start + 1;
            int n = count;
            arr = new SItem28[n];
            int idx = 0;
            for (int i = start - 1; i < end; ++i) {
                arr[idx].m_0 = i + 1;
                const CHBString &s1 = list->at(i)->m_4;
                arr[idx].m_4 = s1;
                arr[idx].m_8 = 0x81;
                arr[idx].m_c = 7;
                const CHBString &s2 = list->at(i)->m_8;
                arr[idx].m_10 = s2;
                arr[idx].m_14 = list->at(i)->m_0;
                unsigned short y0 = list->at(i)->m_10;
                unsigned char mo0 = list->at(i)->m_12;
                unsigned char d0 = list->at(i)->m_13;
                CHBDateX date(y0, mo0, d0);
                unsigned char h0 = list->at(i)->m_14;
                unsigned char mi0 = list->at(i)->m_15;
                unsigned char s0 = list->at(i)->m_16;
                CHBTimeX time(h0, mi0, s0, 0);
                if (date.isValid() && time.isValid()) {
                    unsigned short y = list->at(i)->m_10;
                    unsigned char mo = list->at(i)->m_12;
                    unsigned char d = list->at(i)->m_13;
                    unsigned char h = list->at(i)->m_14;
                    unsigned char mi = list->at(i)->m_15;
                    unsigned char s = list->at(i)->m_16;
                    dt.setDateTime(y, mo, d, h, mi, s, 0);
                    arr[idx].m_18.format(str_0966415c, (int)(dt.getMicroseconds() / 1000000ULL));
                } else {
                    if (trace.isEnabled(64))
                        trace.debug(str_09664160, F08825314(self->m_300));
                    arr[idx].m_18 = g_empty_09a6b4c0;
                }
                ++idx;
            }
            register char *h __asm__("r3") = (char *)self->m_300;
            register int k __asm__("r1") = 0x134;
            __asm__("" : "+r"(k));
            register char *h0 __asm__("r0") = h;
            SCb115 *p = *(SCb115 **)(h0 + k);
            if (p) {
                k -= 96;
                p->v115(8, *(int *)((char *)self + k), arr, count, 1, 0);
            }
            delete[] arr;
        } else {
            ret = 0;
        }
    }
    return ret;
}

extern "C" int FUN_0883b0e4(CBthsPB *self, int start, int end) {
    CHBTrace trace(&tr_09cfd5d4);
    if (trace.isEnabled(64))
        trace.debug(str_09664214, F08825314(self->m_300));
    int ret = 1;
    CHBDateTime dt;
    int count;
    SItem28 *arr;
    SM20 *m20 = self->m_14;
    int st = m20->m_14c;
    SList24 *list = &m20->m_68;
    if (st == 2) {
        int cnt = list->count;
        if (cnt > 20)
            cnt = 20;
        if (bothPos(cnt, start) && end <= cnt) {
            count = end - start + 1;
            int n = count;
            arr = new SItem28[n];
            int idx = 0;
            for (int i = start - 1; i < end; ++i) {
                arr[idx].m_0 = i + 1;
                const CHBString &s1 = list->at(i)->m_4;
                arr[idx].m_4 = s1;
                arr[idx].m_8 = 0x81;
                arr[idx].m_c = 7;
                const CHBString &s2 = list->at(i)->m_8;
                arr[idx].m_10 = s2;
                arr[idx].m_14 = list->at(i)->m_0;
                unsigned short y = list->at(i)->m_10;
                unsigned char mo = list->at(i)->m_12;
                unsigned char d = list->at(i)->m_13;
                unsigned char h = list->at(i)->m_14;
                unsigned char mi = list->at(i)->m_15;
                unsigned char s = list->at(i)->m_16;
                dt.setDateTime(y, mo, d, h, mi, s, 0);
                arr[idx].m_18.format(str_0966415c, (int)(dt.getMicroseconds() / 1000000ULL));
                ++idx;
                if (trace.isEnabled(64)) {
                    short y2 = list->at(i)->m_10;
                    unsigned char mo2 = list->at(i)->m_12;
                    unsigned char d2 = list->at(i)->m_13;
                    unsigned char h2 = list->at(i)->m_14;
                    unsigned char mi2 = list->at(i)->m_15;
                    trace.debug(str_09664234, F08825314(self->m_300), y2, mo2, d2, h2, mi2);
                }
            }
            register char *h __asm__("r3") = (char *)self->m_300;
            register int k __asm__("r1") = 0x134;
            __asm__("" : "+r"(k));
            register char *h0 __asm__("r0") = h;
            SCb115 *p = *(SCb115 **)(h0 + k);
            if (p) {
                k -= 108;
                p->v115(0, *(int *)((char *)self + k), arr, count, 1, 0);
            }
            delete[] arr;
        } else {
            ret = 0;
        }
    }
    return ret;
}
