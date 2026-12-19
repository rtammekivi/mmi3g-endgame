/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9C08fb7f2cC2EPv=0x08fb7f2c _ZN9C08fb7f2cD2Ev=0x08fb7f98 _ZN9C08fb7f2cD1Ev=0x08fb8018 _ZN9C08fb7f2cD0Ev=0x08fb8098 _ZTV9C08fb7f2c=0x099523c8 _ZN9B08fb7f2cC2Ev=0x084709d4 _ZN9B08fb7f2cD2Ev=0x084709f8 _ZN9L08fb7f2cC2Ev=0x08071044 _ZN9L08fb7f2cD2Ev=0x0807105c _ZdlPv=0x0807e414 _ZN9C08fe0c70C2EPv=0x08fe0c70 _ZN9C08fe0c70D2Ev=0x08fe0cdc _ZN9C08fe0c70D1Ev=0x08fe0d5c _ZN9C08fe0c70D0Ev=0x08fe0ddc _ZTV9C08fe0c70=0x0997050c _ZN9B08fe0c70C2Ev=0x084d9348 _ZN9B08fe0c70D2Ev=0x084d936c _ZN9L08fe0c70C2Ev=0x08071044 _ZN9L08fe0c70D2Ev=0x0807105c _ZdlPv=0x0807e414 _ZN9C09032aecC2EPv=0x09032aec _ZN9C09032aecD2Ev=0x09032b58 _ZN9C09032aecD1Ev=0x09032bd8 _ZN9C09032aecD0Ev=0x09032c58 _ZTV9C09032aec=0x0997d448 _ZN9B09032aecC2Ev=0x0852ce94 _ZN9B09032aecD2Ev=0x0852ceb8 _ZN9L09032aecC2Ev=0x08071044 _ZN9L09032aecD2Ev=0x0807105c _ZdlPv=0x0807e414 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class B08fb7f2c;
class L08fb7f2c;
class K08fb7f2c {
public:
    static K08fb7f2c *attach(void *context, L08fb7f2c *listener) __asm__("FUN_0846f8a0");
    void detach(B08fb7f2c *client) __asm__("FUN_0846f970");
    void removeListener(L08fb7f2c *listener) __asm__("FUN_0846f900");
    void request(int id, B08fb7f2c *client) __asm__("FUN_0846f948");
    void cancel(int id, B08fb7f2c *client) __asm__("FUN_0846f95c");
};
class B08fb7f2c {
public:
    B08fb7f2c();
    virtual ~B08fb7f2c();
    virtual void onMessage(void *msg) = 0;
private:
    int m_4;
    int m_8;
    int m_12;
};
class L08fb7f2c {
public:
    L08fb7f2c();
    virtual ~L08fb7f2c();
    virtual void notify1() = 0;
    virtual void notify2() = 0;
};
class C08fb7f2c : public B08fb7f2c, public L08fb7f2c {
public:
    C08fb7f2c(void *context);
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual ~C08fb7f2c();
    void request(int id, bool start) __asm__("FUN_08fb8148");
private:
    K08fb7f2c *m_broker;
    int m_24;
};
extern const char sourceFile08fb7f2c[] __asm__("s_09952550");
C08fb7f2c::C08fb7f2c(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = K08fb7f2c::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile08fb7f2c);
}
C08fb7f2c::~C08fb7f2c()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile08fb7f2c);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}
void C08fb7f2c::request(int id, bool start)
{
    if (m_broker == 0) {
        hbAssertFailed(73, sourceFile08fb7f2c);
        return;
    }
    if (start)
        m_broker->request(id, this);
    else
        m_broker->cancel(id, this);
}

class B08fe0c70;
class L08fe0c70;
class K08fe0c70 {
public:
    static K08fe0c70 *attach(void *context, L08fe0c70 *listener) __asm__("FUN_084d78f4");
    void detach(B08fe0c70 *client) __asm__("FUN_084d79c4");
    void removeListener(L08fe0c70 *listener) __asm__("FUN_084d7954");
    void request(int id, B08fe0c70 *client) __asm__("FUN_084d799c");
    void cancel(int id, B08fe0c70 *client) __asm__("FUN_084d79b0");
};
class B08fe0c70 {
public:
    B08fe0c70();
    virtual ~B08fe0c70();
    virtual void onMessage(void *msg) = 0;
private:
    int m_4;
    int m_8;
    int m_12;
};
class L08fe0c70 {
public:
    L08fe0c70();
    virtual ~L08fe0c70();
    virtual void notify1() = 0;
    virtual void notify2() = 0;
};
class C08fe0c70 : public B08fe0c70, public L08fe0c70 {
public:
    C08fe0c70(void *context);
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual ~C08fe0c70();
    void request(int id, bool start) __asm__("FUN_08fe0e8c");
private:
    K08fe0c70 *m_broker;
    int m_24;
};
extern const char sourceFile08fe0c70[] __asm__("s_099706f4");
C08fe0c70::C08fe0c70(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = K08fe0c70::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile08fe0c70);
}
C08fe0c70::~C08fe0c70()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile08fe0c70);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}
void C08fe0c70::request(int id, bool start)
{
    if (m_broker == 0) {
        hbAssertFailed(73, sourceFile08fe0c70);
        return;
    }
    if (start)
        m_broker->request(id, this);
    else
        m_broker->cancel(id, this);
}

class B09032aec;
class L09032aec;
class K09032aec {
public:
    static K09032aec *attach(void *context, L09032aec *listener) __asm__("FUN_0852bc88");
    void detach(B09032aec *client) __asm__("FUN_0852bd58");
    void removeListener(L09032aec *listener) __asm__("FUN_0852bce8");
    void request(int id, B09032aec *client) __asm__("FUN_0852bd30");
    void cancel(int id, B09032aec *client) __asm__("FUN_0852bd44");
};
class B09032aec {
public:
    B09032aec();
    virtual ~B09032aec();
    virtual void onMessage(void *msg) = 0;
private:
    int m_4;
    int m_8;
    int m_12;
};
class L09032aec {
public:
    L09032aec();
    virtual ~L09032aec();
    virtual void notify1() = 0;
    virtual void notify2() = 0;
};
class C09032aec : public B09032aec, public L09032aec {
public:
    C09032aec(void *context);
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual ~C09032aec();
    void request(int id, bool start) __asm__("FUN_09032d08");
private:
    K09032aec *m_broker;
    int m_24;
};
extern const char sourceFile09032aec[] __asm__("d_0997d538");
C09032aec::C09032aec(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = K09032aec::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile09032aec);
}
C09032aec::~C09032aec()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile09032aec);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}
void C09032aec::request(int id, bool start)
{
    if (m_broker == 0) {
        hbAssertFailed(73, sourceFile09032aec);
        return;
    }
    if (start)
        m_broker->request(id, this);
    else
        m_broker->cancel(id, this);
}

