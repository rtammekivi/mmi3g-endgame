/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct Node {
    int m_item;
    Node *m_next;
};
extern Node *gHead __asm__("d_09a33534");
int kind(int p) __asm__("FUN_0836f3d8");
int f0836d6b0() __asm__("FUN_0836d6b0");

int f0836d6b0()
{
    int r = 0;
    Node *head = gHead;
    while (gHead) {
        if (kind(gHead->m_item) != 13) {
            r = gHead->m_item;
            break;
        }
        gHead = gHead->m_next;
    }
    gHead = head;
    return r;
}
