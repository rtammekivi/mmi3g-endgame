/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-optimize-sibling-calls -fno-rerun-cse-after-loop */
enum EWindowAttribute {
    WindowAttributeNone = 0,
    WindowAttributeLast = 0x7FFFFFFF
};

struct SDisplayRequest {
    int m_header[9];
    int m_context;
    int m_displayable;
};

struct SAttributeRequest {
    int m_header[2];
    EWindowAttribute m_value;
};

class CSGDisplayManagementProxy {
public:
    void requestAttribute1(const int &displayable, int context, EWindowAttribute value) __asm__("FUN_085f5834");
    void requestAttribute2(const int &displayable, int context, EWindowAttribute value) __asm__("FUN_085f58e0");
    void requestAttribute3(const int &displayable, int context, EWindowAttribute value) __asm__("FUN_085f598c");
    void requestAttribute4(const int &displayable, int context, EWindowAttribute value) __asm__("FUN_085f5a38");

private:
    char *newMessage(int kind) __asm__("FUN_085f54d0");
    void send(void *message) __asm__("FUN_08093164");
};

void CSGDisplayManagementProxy::requestAttribute1(const int &displayable, int context, EWindowAttribute value)
{
    char *message = newMessage(10);
    SDisplayRequest *request = reinterpret_cast<SDisplayRequest *>(message + 56);
    request->m_displayable = displayable;
    request->m_context = context;
    reinterpret_cast<SAttributeRequest *>(message + 120)->m_value = value;
    send(message);
}

void CSGDisplayManagementProxy::requestAttribute2(const int &displayable, int context, EWindowAttribute value)
{
    char *message = newMessage(11);
    SDisplayRequest *request = reinterpret_cast<SDisplayRequest *>(message + 56);
    request->m_displayable = displayable;
    request->m_context = context;
    reinterpret_cast<SAttributeRequest *>(message + 120)->m_value = value;
    send(message);
}

void CSGDisplayManagementProxy::requestAttribute3(const int &displayable, int context, EWindowAttribute value)
{
    char *message = newMessage(12);
    SDisplayRequest *request = reinterpret_cast<SDisplayRequest *>(message + 56);
    request->m_displayable = displayable;
    request->m_context = context;
    reinterpret_cast<SAttributeRequest *>(message + 120)->m_value = value;
    send(message);
}

void CSGDisplayManagementProxy::requestAttribute4(const int &displayable, int context, EWindowAttribute value)
{
    char *message = newMessage(13);
    SDisplayRequest *request = reinterpret_cast<SDisplayRequest *>(message + 56);
    request->m_displayable = displayable;
    request->m_context = context;
    reinterpret_cast<SAttributeRequest *>(message + 120)->m_value = value;
    send(message);
}
