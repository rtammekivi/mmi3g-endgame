/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN29CSGExternalMediaPlayerServiceD2Ev=0x08f90bbc _ZN34CSGExternalMediaPlayerMultiServiceD1Ev=0x085d1ac4 _ZN34CSGExternalMediaPlayerMultiServiceD0Ev=0x085d1b28 _ZTV34CSGExternalMediaPlayerMultiService=0x0958bde4 _ZdlPv=0x0807e414 */
#pragma interface

class CSGExternalMediaPlayerServiceObject {
public:
    virtual ~CSGExternalMediaPlayerServiceObject();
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

private:
    int m_4[4];
};

class CSGExternalMediaPlayerRequests {
public:
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual void r5();
    virtual void r6();
    virtual void r7();
    virtual void r8();
    virtual void r9();
    virtual void r10();
    virtual void r11();
    virtual void r12();
    virtual void r13();
    virtual void r14();
    virtual void r15();
    virtual void r16();
    virtual void r17();
    virtual void r18();
    virtual void r19();
    virtual void r20();
    virtual void r21();
    virtual void r22();
    virtual void r23();
    virtual void r24();

private:
    int m_4[26];
};

class CSGExternalMediaPlayerService : public CSGExternalMediaPlayerServiceObject, public CSGExternalMediaPlayerRequests {
public:
    virtual ~CSGExternalMediaPlayerService();
};

class CSGExternalMediaPlayerReplies {
public:
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
};

class CSGExternalMediaPlayerSignals {
public:
    virtual void s0();
};

class CSGExternalMediaPlayerMultiService : public CSGExternalMediaPlayerService, public CSGExternalMediaPlayerReplies, public CSGExternalMediaPlayerSignals {
public:
    virtual ~CSGExternalMediaPlayerMultiService();
};

CSGExternalMediaPlayerMultiService::~CSGExternalMediaPlayerMultiService()
{
}
