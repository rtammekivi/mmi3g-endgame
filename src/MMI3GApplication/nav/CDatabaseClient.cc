/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#pragma interface

class IDatabaseAccess {
public:
    virtual int open() = 0;
};

IDatabaseAccess *getDatabaseAccess() __asm__("FUN_08ea9b94");

class CDatabaseClient {
public:
    virtual void initialize() = 0;
    virtual void refresh() = 0;
    virtual void notify() = 0;

    void open() __asm__("FUN_08ebbbac");

private:
    char m_4[23776];
    int m_connection;
};

void CDatabaseClient::open()
{
    if ((m_connection = getDatabaseAccess()->open()) != 0)
        notify();
}
