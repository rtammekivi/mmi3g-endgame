/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct SInvalidJobId {
    int m_thread;
    int m_id;
};

extern SInvalidJobId invalidJobId __asm__("d_09d0ad54");

void initializeInvalidJobId(int initialize, int priority) __asm__("FUN_08c77fd0");

void initializeInvalidJobId(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1) {
        invalidJobId.m_thread = 0;
        invalidJobId.m_id = 0;
    }
}
