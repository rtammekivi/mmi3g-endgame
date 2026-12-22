/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct SSpellerRequest {
    char m_header[52];
    int m_requestId;
};

class CSpellerClient {
public:
    int request(const void *owner) __asm__("FUN_08f5a628");

private:
    void attach(unsigned event, int id, const void *owner) __asm__("FUN_08094130");
    SSpellerRequest *createRequest(int kind) __asm__("FUN_08f5a3d4");
    void post(SSpellerRequest *request) __asm__("FUN_08093164");

    int m_client[4];
    int m_requestId;
};

int CSpellerClient::request(const void *owner)
{
    m_requestId++;
    attach(0x80000007, m_requestId, owner);
    SSpellerRequest *request = createRequest(10);
    request->m_requestId = m_requestId;
    post(request);
    return m_requestId;
}
