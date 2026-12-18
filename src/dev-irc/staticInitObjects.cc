/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern char d_08075750_[] __asm__("d_08075750");
extern char d_08074e50_[] __asm__("d_08074e50");
void FUN_08067e04_w(const void *) __asm__("FUN_08067e04");
extern char d_080761ac_[] __asm__("d_080761ac");
void FUN_080466b0_w(const void *) __asm__("FUN_080466b0");
extern char d_080761c0_[] __asm__("d_080761c0");
void FUN_080466d8_w(const void *) __asm__("FUN_080466d8");
void FUN_08068848_ww(const void *, const void *) __asm__("FUN_08068848");
extern char d_0807620c_[] __asm__("d_0807620c");
extern char s_08072948_[] __asm__("s_08072948");
extern char d_08076200_[] __asm__("d_08076200");
extern char s_08072978_[] __asm__("s_08072978");
extern char d_080761fc_[] __asm__("d_080761fc");
void FUN_080688e4_w(const void *) __asm__("FUN_080688e4");
void FUN_080696c8_wwww(const void *, const void *, const void *, const void *) __asm__("FUN_080696c8");
void FUN_0806bc90_wiii(const void *, int, int, int) __asm__("FUN_0806bc90");
void FUN_08069708_w(const void *) __asm__("FUN_08069708");
extern char d_08076274_[] __asm__("d_08076274");
void FUN_080694d4_() __asm__("FUN_080694d4");
extern char s_08072bc0_[] __asm__("s_08072bc0");
void FUN_08069784_w(const void *) __asm__("FUN_08069784");
extern char d_08076290_[] __asm__("d_08076290");
void FUN_080697a8_w(const void *) __asm__("FUN_080697a8");
void FUN_08069c1c_w(const void *) __asm__("FUN_08069c1c");
extern char d_08076294_[] __asm__("d_08076294");
void FUN_08069e7c_w(const void *) __asm__("FUN_08069e7c");
void FUN_0806ade4_w(const void *) __asm__("FUN_0806ade4");
extern char d_080762a0_[] __asm__("d_080762a0");
void *FUN_080424cc_wwi(const void *, const void *, int) __asm__("FUN_080424cc");
extern char d_08074eac_[] __asm__("d_08074eac");
extern char s_08072f24_[] __asm__("s_08072f24");
void FUN_0806a29c_ww(const void *, const void *) __asm__("FUN_0806a29c");
extern char d_080762a1_[] __asm__("d_080762a1");
void FUN_0806a1d0_() __asm__("FUN_0806a1d0");
void FUN_0806a4fc_w(const void *) __asm__("FUN_0806a4fc");
void FUN_0806ad90_w(const void *) __asm__("FUN_0806ad90");
extern char d_080762a4_[] __asm__("d_080762a4");
void FUN_0806ada8_w(const void *) __asm__("FUN_0806ada8");
extern char d_080762ac_[] __asm__("d_080762ac");
extern char s_08072fc4_[] __asm__("s_08072fc4");
void FUN_0806b060_ww(const void *, const void *) __asm__("FUN_0806b060");
extern char d_080762b8_[] __asm__("d_080762b8");
void FUN_0806ae44_() __asm__("FUN_0806ae44");
void FUN_0806b098_w(const void *) __asm__("FUN_0806b098");
extern char d_080762dc_[] __asm__("d_080762dc");
extern char d_080763b0_[] __asm__("d_080763b0");
extern char s_08073384_[] __asm__("s_08073384");
void FUN_0806c174_ww(const void *, const void *) __asm__("FUN_0806c174");
extern char d_080762e4_[] __asm__("d_080762e4");
extern char s_080733cc_[] __asm__("s_080733cc");
void FUN_0806c3c0_w(const void *) __asm__("FUN_0806c3c0");
extern char d_080763cc_[] __asm__("d_080763cc");
extern char s_0807345c_[] __asm__("s_0807345c");
void FUN_0806c5e4_w(const void *) __asm__("FUN_0806c5e4");
extern char d_080763bc_[] __asm__("d_080763bc");
void FUN_0806c598_w(const void *) __asm__("FUN_0806c598");
extern char d_0807641c_[] __asm__("d_0807641c");
void FUN_0806d49c_w(const void *) __asm__("FUN_0806d49c");
extern char d_080763fc_[] __asm__("d_080763fc");
void FUN_0806d4b4_w(const void *) __asm__("FUN_0806d4b4");

void staticInit08044c6c(int initialize, int priority) __asm__("FUN_08044c6c");

void staticInit08044c6c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        *(const void **)d_08075750_ = d_08074e50_;
    g = priority == k && initialize == 0;
    if (int c = g)
        FUN_08067e04_w(d_08075750_);
}

void globalInit08044c6c() __asm__("FUN_08044cb8");

void globalInit08044c6c()
{
    staticInit08044c6c(1, 0xffff);
}

void globalFini08044c6c() __asm__("FUN_08044cd4");

void globalFini08044c6c()
{
    staticInit08044c6c(0, 0xffff);
}


void staticInit08045b18(int initialize, int priority) __asm__("FUN_08045b18");

void staticInit08045b18(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        *(const void **)d_080761ac_ = d_08074e50_;
    g = priority == k && initialize == 0;
    if (int c = g)
        FUN_08067e04_w(d_080761ac_);
}

void globalInit08045b18() __asm__("FUN_08045b64");

void globalInit08045b18()
{
    staticInit08045b18(1, 0xffff);
}

void globalFini08045b18() __asm__("FUN_08045b80");

void globalFini08045b18()
{
    staticInit08045b18(0, 0xffff);
}


void staticInit08045e54(int initialize, int priority) __asm__("FUN_08045e54");

void staticInit08045e54(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        FUN_080466b0_w(d_080761c0_);
    g = priority == k && initialize == 0;
    if (int c = g)
        FUN_080466d8_w(d_080761c0_);
}

void globalInit08045e54() __asm__("FUN_08045eb0");

void globalInit08045e54()
{
    staticInit08045e54(1, 0xffff);
}

void globalFini08045e54() __asm__("FUN_08045ecc");

void globalFini08045e54()
{
    staticInit08045e54(0, 0xffff);
}


void staticInit08052eb8(int initialize, int priority) __asm__("FUN_08052eb8");


void globalInit08052eb8() __asm__("FUN_08061934");

void globalInit08052eb8()
{
    staticInit08052eb8(1, 0xffff);
}

void globalFini08052eb8() __asm__("FUN_08061950");

void globalFini08052eb8()
{
    staticInit08052eb8(0, 0xffff);
}


void staticInit080685c4(int initialize, int priority) __asm__("FUN_080685c4");

void staticInit080685c4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        FUN_08068848_ww(d_0807620c_, s_08072948_);
    if (int c = g)
        FUN_08068848_ww(d_08076200_, s_08072978_);
    if (int c = g)
        *(const void **)d_080761fc_ = d_08074e50_;
    g = priority == k && initialize == 0;
    if (int c = g)
        FUN_08067e04_w(d_080761fc_);
    if (int c = g)
        FUN_080688e4_w(d_08076200_);
    if (int c = g)
        FUN_080688e4_w(d_0807620c_);
}

void globalInit080685c4() __asm__("FUN_08068674");

void globalInit080685c4()
{
    staticInit080685c4(1, 0xffff);
}

void globalFini080685c4() __asm__("FUN_08068690");

void globalFini080685c4()
{
    staticInit080685c4(0, 0xffff);
}


void staticInit08069364(int initialize, int priority) __asm__("FUN_08069364");


void globalInit08069364() __asm__("FUN_08069460");

void globalInit08069364()
{
    staticInit08069364(1, 0xffff);
}

void globalFini08069364() __asm__("FUN_0806947c");

void globalFini08069364()
{
    staticInit08069364(0, 0xffff);
}


void staticInit08069628(int initialize, int priority) __asm__("FUN_08069628");

void staticInit08069628(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        FUN_080696c8_wwww(d_08076274_, (const void *)FUN_080694d4_, s_08072bc0_, s_08072bc0_);
    g = priority == k && initialize == 0;
    if (int c = g)
        FUN_08069708_w(d_08076274_);
}

void globalInit08069628() __asm__("FUN_08069690");

void globalInit08069628()
{
    staticInit08069628(1, 0xffff);
}

void globalFini08069628() __asm__("FUN_080696ac");

void globalFini08069628()
{
    staticInit08069628(0, 0xffff);
}


void staticInit08069830(int initialize, int priority) __asm__("FUN_08069830");

void staticInit08069830(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        FUN_08069784_w(d_08076290_);
    g = priority == k && initialize == 0;
    if (int c = g)
        FUN_080697a8_w(d_08076290_);
}

void globalInit08069830() __asm__("FUN_0806988c");

void globalInit08069830()
{
    staticInit08069830(1, 0xffff);
}

void globalFini08069830() __asm__("FUN_080698a8");

void globalFini08069830()
{
    staticInit08069830(0, 0xffff);
}


void staticInit08069ef4(int initialize, int priority) __asm__("FUN_08069ef4");

void staticInit08069ef4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        FUN_08069c1c_w(d_08076294_);
    g = priority == k && initialize == 0;
    if (int c = g)
        FUN_08069e7c_w(d_08076294_);
}

void globalInit08069ef4() __asm__("FUN_08069f50");

void globalInit08069ef4()
{
    staticInit08069ef4(1, 0xffff);
}

void globalFini08069ef4() __asm__("FUN_08069f6c");

void globalFini08069ef4()
{
    staticInit08069ef4(0, 0xffff);
}


void staticInit0806a50c(int initialize, int priority) __asm__("FUN_0806a50c");

void staticInit0806a50c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        FUN_0806ade4_w(d_080762a0_);
    if (int c = g)
        FUN_080424cc_wwi(d_08074eac_, s_08072f24_, 32);
    if (int c = g)
        FUN_0806a29c_ww(d_080762a1_, (const void *)FUN_0806a1d0_);
    g = priority == k && initialize == 0;
    if (int c = g)
        FUN_0806a4fc_w(d_080762a1_);
}

void globalInit0806a50c() __asm__("FUN_0806a5a8");

void globalInit0806a50c()
{
    staticInit0806a50c(1, 0xffff);
}

void globalFini0806a50c() __asm__("FUN_0806a5c4");

void globalFini0806a50c()
{
    staticInit0806a50c(0, 0xffff);
}


void staticInit0806aaac(int initialize, int priority) __asm__("FUN_0806aaac");

void staticInit0806aaac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        FUN_0806ad90_w(d_080762a4_);
    g = priority == k && initialize == 0;
    if (int c = g)
        FUN_0806ada8_w(d_080762a4_);
}

void globalInit0806aaac() __asm__("FUN_0806ab08");

void globalInit0806aaac()
{
    staticInit0806aaac(1, 0xffff);
}

void globalFini0806aaac() __asm__("FUN_0806ab24");

void globalFini0806aaac()
{
    staticInit0806aaac(0, 0xffff);
}


void staticInit0806acdc(int initialize, int priority) __asm__("FUN_0806acdc");

void staticInit0806acdc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        FUN_08068848_ww(d_080762ac_, s_08072fc4_);
    g = priority == k && initialize == 0;
    if (int c = g)
        FUN_080688e4_w(d_080762ac_);
}

void globalInit0806acdc() __asm__("FUN_0806ad40");

void globalInit0806acdc()
{
    staticInit0806acdc(1, 0xffff);
}

void globalFini0806acdc() __asm__("FUN_0806ad5c");

void globalFini0806acdc()
{
    staticInit0806acdc(0, 0xffff);
}


void staticInit0806b0a8(int initialize, int priority) __asm__("FUN_0806b0a8");

void staticInit0806b0a8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        FUN_0806b060_ww(d_080762b8_, (const void *)FUN_0806ae44_);
    g = priority == k && initialize == 0;
    if (int c = g)
        FUN_0806b098_w(d_080762b8_);
}

void globalInit0806b0a8() __asm__("FUN_0806b10c");

void globalInit0806b0a8()
{
    staticInit0806b0a8(1, 0xffff);
}

void globalFini0806b0a8() __asm__("FUN_0806b128");

void globalFini0806b0a8()
{
    staticInit0806b0a8(0, 0xffff);
}


void staticInit0806bcdc(int initialize, int priority) __asm__("FUN_0806bcdc");

void staticInit0806bcdc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        FUN_0806bc90_wiii(d_080762dc_, 0, 0, 0);
    g = priority == k && initialize == 0;
}

void staticInit0806b434(int initialize, int priority) __asm__("FUN_0806b434");


void globalInit0806b434() __asm__("FUN_0806b4c4");

void globalInit0806b434()
{
    staticInit0806b434(1, 0xffff);
}

void globalFini0806b434() __asm__("FUN_0806b4e0");

void globalFini0806b434()
{
    staticInit0806b434(0, 0xffff);
}

void globalInit0806bcdc() __asm__("FUN_0806bd14");

void globalInit0806bcdc()
{
    staticInit0806bcdc(1, 0xffff);
}

void globalFini0806bcdc() __asm__("FUN_0806bd30");

void globalFini0806bcdc()
{
    staticInit0806bcdc(0, 0xffff);
}


void staticInit0806c430(int initialize, int priority) __asm__("FUN_0806c430");

void staticInit0806c430(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        FUN_08068848_ww(d_080763b0_, s_08073384_);
    if (int c = g)
        FUN_0806c174_ww(d_080762e4_, s_080733cc_);
    g = priority == k && initialize == 0;
    if (int c = g)
        FUN_0806c3c0_w(d_080762e4_);
    if (int c = g)
        FUN_080688e4_w(d_080763b0_);
}

void globalInit0806c430() __asm__("FUN_0806c4c4");

void globalInit0806c430()
{
    staticInit0806c430(1, 0xffff);
}

void globalFini0806c430() __asm__("FUN_0806c4e0");

void globalFini0806c430()
{
    staticInit0806c430(0, 0xffff);
}


void staticInit0806c608(int initialize, int priority) __asm__("FUN_0806c608");

void staticInit0806c608(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        FUN_08068848_ww(d_080763cc_, s_0807345c_);
    if (int c = g)
        FUN_0806c5e4_w(d_080763bc_);
    g = priority == k && initialize == 0;
    if (int c = g)
        FUN_0806c598_w(d_080763bc_);
    if (int c = g)
        FUN_080688e4_w(d_080763cc_);
}

void globalInit0806c608() __asm__("FUN_0806c698");

void globalInit0806c608()
{
    staticInit0806c608(1, 0xffff);
}

void globalFini0806c608() __asm__("FUN_0806c6b4");

void globalFini0806c608()
{
    staticInit0806c608(0, 0xffff);
}


void staticInit0806cc08(int initialize, int priority) __asm__("FUN_0806cc08");


void globalInit0806cc08() __asm__("FUN_0806ccc0");

void globalInit0806cc08()
{
    staticInit0806cc08(1, 0xffff);
}

void globalFini0806cc08() __asm__("FUN_0806ccdc");

void globalFini0806cc08()
{
    staticInit0806cc08(0, 0xffff);
}


void staticInit0806d4cc(int initialize, int priority) __asm__("FUN_0806d4cc");

void staticInit0806d4cc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        FUN_0806ad90_w(d_0807641c_);
    if (int c = g)
        FUN_0806d49c_w(d_080763fc_);
    g = priority == k && initialize == 0;
    if (int c = g)
        FUN_0806d4b4_w(d_080763fc_);
    if (int c = g)
        FUN_0806ada8_w(d_0807641c_);
}

void globalInit0806d4cc() __asm__("FUN_0806d554");

void globalInit0806d4cc()
{
    staticInit0806d4cc(1, 0xffff);
}

void globalFini0806d4cc() __asm__("FUN_0806d570");

void globalFini0806d4cc()
{
    staticInit0806d4cc(0, 0xffff);
}

