/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV13CVts_Ptt_Srpt, 0x082c0e38 - 8");
__asm__(".global FUN_082682e0\n.set FUN_082682e0, _ZN13CVts_Ptt_SrptC2EP8sr_title");
__asm__(".global FUN_08268300\n.set FUN_08268300, _ZN13CVts_Ptt_SrptC1EP8sr_title");
struct sr_title;
struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};
struct CVts_Ptt_Srpt : CBase {
    CVts_Ptt_Srpt(sr_title *o);
};
CVts_Ptt_Srpt::CVts_Ptt_Srpt(sr_title *o) : CBase(o)
{
}
