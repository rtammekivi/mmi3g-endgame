/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGHydraClientD1Ev=0x092ac3f8 _ZdlPv=0x0807e414 */
#pragma interface

class CGHydraClient {
public:
    ~CGHydraClient();

    int m_0[15];
    int m_isClosing;
};

class CGHydraClientServer {
public:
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
    virtual void abandon(CGHydraClient *client);
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void release(CGHydraClient *client);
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
    virtual void remove(CGHydraClient *client);
};

class CGHydraClientHandle {
public:
    void close(CGHydraClientServer *server) __asm__("FUN_09346d40");

private:
    CGHydraClient *m_client;
    int m_state;
    int m_keepsRequests;
};

void CGHydraClientHandle::close(CGHydraClientServer *server)
{
    switch (m_state) {
    case 0:
        if (m_client) {
            server->abandon(m_client);
            m_client = 0;
        }
        break;
    case 1:
        if (m_client) {
            if (!m_keepsRequests)
                m_client->m_isClosing = 1;
            server->remove(m_client);
            delete m_client;
            m_client = 0;
        }
        break;
    case 2:
        if (m_client) {
            server->release(m_client);
            m_client = 0;
        }
        break;
    }
    m_state = 3;
}
