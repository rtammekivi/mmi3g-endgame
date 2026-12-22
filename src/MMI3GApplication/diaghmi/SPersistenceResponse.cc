/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20SPersistenceResponseC1Ev=0x088cb534 _ZN17SPersistenceValueC1Ev=0x088cb508 */
struct SPersistenceValue {
    SPersistenceValue();
    int m_0[6];
};

struct SPersistenceResponse {
    SPersistenceResponse();
    int m_nameSpace;
    long long m_key;
    int m_result;
    int m_id;
    SPersistenceValue m_value;
};

SPersistenceResponse::SPersistenceResponse() : m_nameSpace(0), m_key(0), m_result(0), m_id(0)
{
}
