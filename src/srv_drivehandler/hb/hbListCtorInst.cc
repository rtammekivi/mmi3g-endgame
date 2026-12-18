/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _Znaj=0x080550c8 _ZN7CHBListI9E08044970EC1Ei=0x08044970 _ZN7CHBListI9E08052b8cEC1Ei=0x08052b8c _ZN7CHBListI9E0805c200EC1Ei=0x0805c200 _ZN9E0804b134C1ERK10CHBChanneli=0x0804ae20 _ZN7CHBListI9E0804b134EC1Ei=0x0804b134 _ZN9E08072158C1Eiii=0x08071a54 _ZN7CHBListI9E08072158EC1Ei=0x08072158 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E08044970 { int m; };
template CHBList<E08044970>::CHBList(int capacity);

struct E08052b8c { int m; };
template CHBList<E08052b8c>::CHBList(int capacity);

struct E0805c200 { int m; };
template CHBList<E0805c200>::CHBList(int capacity);

struct CHBChannel;
extern const CHBChannel hbInvalidChannel __asm__("d_08080504");

struct E0804b134 {
    E0804b134(const CHBChannel &channel = hbInvalidChannel, int id = -1);
    ~E0804b134();
    char m_d[12];
};
template <> CHBList<E0804b134>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0804b134[m_capacity])), m_default()
{
}

struct E08072158 {
    E08072158(int a = 0, int b = 0, int c = 0);
    char m_d[12];
};
template <> CHBList<E08072158>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08072158[m_capacity])), m_default()
{
}
