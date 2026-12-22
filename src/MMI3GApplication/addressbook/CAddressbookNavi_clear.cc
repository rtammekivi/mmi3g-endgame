/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
class CAddressbookNavi {
public:
    virtual ~CAddressbookNavi();
    void clear() __asm__("FUN_085c005c");
    void clearContainer() __asm__("FUN_085c002c");

private:
    long long m_id;
    unsigned m_type;
    int m_topDestination;
};

void CAddressbookNavi::clear()
{
    m_id = 0;
    m_type = 0;
    m_topDestination = 0;
    clearContainer();
}
