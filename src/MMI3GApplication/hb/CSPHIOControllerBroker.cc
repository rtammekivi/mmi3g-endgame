/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CSPHPersistenceData {
public:
    CSPHPersistenceData &operator=(const CSPHPersistenceData &other) __asm__("FUN_08444368");
    char m_data[1];
};

struct CIoctrlKey {
    unsigned char type;
    unsigned char id;
    unsigned char command;
};

struct CIoctrlRequest {
    char m_header[56];
    CIoctrlKey key;
    unsigned char pad;
    CSPHPersistenceData data;
};

class CSPHIOControllerBroker {
public:
    void requestIoctrl(unsigned char type, unsigned char id, unsigned char command, const CSPHPersistenceData &data)
        __asm__("FUN_09181874");
    CIoctrlRequest *createRequest(int kind) __asm__("FUN_09181460");
    void post(CIoctrlRequest *request) __asm__("FUN_08093164");
};

void CSPHIOControllerBroker::requestIoctrl(unsigned char type, unsigned char id, unsigned char command,
                                           const CSPHPersistenceData &data)
{
    CIoctrlKey key;
    *(volatile unsigned char *)&key.type = type;
    key.id = id;
    key.command = command;
    CIoctrlRequest *request = createRequest(0);
    request->key.type = key.type;
    request->key.id = id;
    request->key.command = command;
    request->data = data;
    post(request);
    __asm__ volatile ("" : : "r" (command));
}
