/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti */

class CLibResMgr {
public:
    int getStatus(int *read, int *written, int *pending) __asm__("FUN_08f5634c");

private:
    int m_manager[2];
    int m_read;
    int m_written;
    int m_pending;
};

int CLibResMgr::getStatus(int *read, int *written, int *pending)
{
    *read = m_read;
    *written = m_written;
    if (pending)
        *pending = m_pending;
    return 0;
}
