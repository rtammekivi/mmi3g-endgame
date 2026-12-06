/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CEvTime;

void evTimeInit(CEvTime *t, int a, int b) __asm__("FUN_08084d62");
void evTimeFini(CEvTime *t) __asm__("FUN_08084da2");

extern CEvTime time08608b68 __asm__("d_09ce30bc");
void staticInit08608b68(int initialize, int priority) __asm__("FUN_08608b64");

void staticInit08608b68(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08608b68, 0, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08608b68);
}

extern CEvTime time0907fc70 __asm__("d_09d7e3ec");
void staticInit0907fc70(int initialize, int priority) __asm__("FUN_0907fc6c");

void staticInit0907fc70(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0907fc70, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0907fc70);
}

extern CEvTime time09080ee0 __asm__("d_09d7e440");
void staticInit09080ee0(int initialize, int priority) __asm__("FUN_09080edc");

void staticInit09080ee0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09080ee0, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09080ee0);
}

extern CEvTime time09082ba0 __asm__("d_09d7e498");
void staticInit09082ba0(int initialize, int priority) __asm__("FUN_09082b9c");

void staticInit09082ba0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09082ba0, 2, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09082ba0);
}

extern CEvTime time09084e94 __asm__("d_09d7e4c4");
void staticInit09084e94(int initialize, int priority) __asm__("FUN_09084e90");

void staticInit09084e94(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09084e94, 0, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09084e94);
}

extern CEvTime time0908583c __asm__("d_09d7e4ca");
void staticInit0908583c(int initialize, int priority) __asm__("FUN_09085838");

void staticInit0908583c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0908583c, 0, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0908583c);
}

extern CEvTime time09087818 __asm__("d_09d7e514");
void staticInit09087818(int initialize, int priority) __asm__("FUN_09087814");

void staticInit09087818(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09087818, 0, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09087818);
}

extern CEvTime time09087e00 __asm__("d_09d7e51a");
void staticInit09087e00(int initialize, int priority) __asm__("FUN_09087dfc");

void staticInit09087e00(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09087e00, 0, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09087e00);
}

extern CEvTime time09089de8 __asm__("d_09d7e5b0");
void staticInit09089de8(int initialize, int priority) __asm__("FUN_09089de4");

void staticInit09089de8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09089de8, 2, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09089de8);
}

extern CEvTime time091227f4 __asm__("d_09d80224");
void staticInit091227f4(int initialize, int priority) __asm__("FUN_091227f0");

void staticInit091227f4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091227f4, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091227f4);
}

extern CEvTime time091256fc __asm__("d_09d8022a");
void staticInit091256fc(int initialize, int priority) __asm__("FUN_091256f8");

void staticInit091256fc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091256fc, 10, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091256fc);
}

extern CEvTime time09126bcc __asm__("d_09d80230");
void staticInit09126bcc(int initialize, int priority) __asm__("FUN_09126bc8");

void staticInit09126bcc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09126bcc, 10, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09126bcc);
}

extern CEvTime time0912bb3c __asm__("d_09d802cc");
void staticInit0912bb3c(int initialize, int priority) __asm__("FUN_0912bb38");

void staticInit0912bb3c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0912bb3c, 8, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0912bb3c);
}

extern CEvTime time0912c62c __asm__("d_09d802d2");
void staticInit0912c62c(int initialize, int priority) __asm__("FUN_0912c628");

void staticInit0912c62c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0912c62c, 8, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0912c62c);
}

extern CEvTime time0912f2e0 __asm__("d_09d8031c");
void staticInit0912f2e0(int initialize, int priority) __asm__("FUN_0912f2dc");

void staticInit0912f2e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0912f2e0, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0912f2e0);
}

extern CEvTime time0912fe48 __asm__("d_09d80322");
void staticInit0912fe48(int initialize, int priority) __asm__("FUN_0912fe44");

void staticInit0912fe48(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0912fe48, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0912fe48);
}

extern CEvTime time09131c68 __asm__("d_09d8036c");
void staticInit09131c68(int initialize, int priority) __asm__("FUN_09131c64");

void staticInit09131c68(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09131c68, 8, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09131c68);
}

extern CEvTime time09132324 __asm__("d_09d80372");
void staticInit09132324(int initialize, int priority) __asm__("FUN_09132320");

void staticInit09132324(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09132324, 8, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09132324);
}

extern CEvTime time09135c8c __asm__("d_09d803bc");
void staticInit09135c8c(int initialize, int priority) __asm__("FUN_09135c88");

void staticInit09135c8c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09135c8c, 4, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09135c8c);
}

extern CEvTime time09136ce0 __asm__("d_09d803c2");
void staticInit09136ce0(int initialize, int priority) __asm__("FUN_09136cdc");

void staticInit09136ce0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09136ce0, 4, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09136ce0);
}

extern CEvTime time0913deb4 __asm__("d_09d804ac");
void staticInit0913deb4(int initialize, int priority) __asm__("FUN_0913deb0");

void staticInit0913deb4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0913deb4, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0913deb4);
}

extern CEvTime time0913e95c __asm__("d_09d804b2");
void staticInit0913e95c(int initialize, int priority) __asm__("FUN_0913e958");

void staticInit0913e95c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0913e95c, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0913e95c);
}

extern CEvTime time09142abc __asm__("d_09d8054c");
void staticInit09142abc(int initialize, int priority) __asm__("FUN_09142ab8");

void staticInit09142abc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09142abc, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09142abc);
}

extern CEvTime time09143244 __asm__("d_09d80552");
void staticInit09143244(int initialize, int priority) __asm__("FUN_09143240");

void staticInit09143244(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09143244, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09143244);
}

extern CEvTime time09148088 __asm__("d_09d8059c");
void staticInit09148088(int initialize, int priority) __asm__("FUN_09148084");

void staticInit09148088(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09148088, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09148088);
}

extern CEvTime time09149770 __asm__("d_09d805a2");
void staticInit09149770(int initialize, int priority) __asm__("FUN_0914976c");

void staticInit09149770(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09149770, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09149770);
}

extern CEvTime time0914e984 __asm__("d_09d805ec");
void staticInit0914e984(int initialize, int priority) __asm__("FUN_0914e980");

void staticInit0914e984(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0914e984, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0914e984);
}

extern CEvTime time0914f9f8 __asm__("d_09d805f2");
void staticInit0914f9f8(int initialize, int priority) __asm__("FUN_0914f9f4");

void staticInit0914f9f8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0914f9f8, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0914f9f8);
}

extern CEvTime time0915254c __asm__("d_09d8063c");
void staticInit0915254c(int initialize, int priority) __asm__("FUN_09152548");

void staticInit0915254c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0915254c, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0915254c);
}

extern CEvTime time0915303c __asm__("d_09d80642");
void staticInit0915303c(int initialize, int priority) __asm__("FUN_09153038");

void staticInit0915303c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0915303c, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0915303c);
}

extern CEvTime time09157844 __asm__("d_09d8068c");
void staticInit09157844(int initialize, int priority) __asm__("FUN_09157840");

void staticInit09157844(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09157844, 4, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09157844);
}

extern CEvTime time091586a0 __asm__("d_09d80692");
void staticInit091586a0(int initialize, int priority) __asm__("FUN_0915869c");

void staticInit091586a0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091586a0, 4, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091586a0);
}

extern CEvTime time0915b184 __asm__("d_09d806dc");
void staticInit0915b184(int initialize, int priority) __asm__("FUN_0915b180");

void staticInit0915b184(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0915b184, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0915b184);
}

extern CEvTime time0915badc __asm__("d_09d806e2");
void staticInit0915badc(int initialize, int priority) __asm__("FUN_0915bad8");

void staticInit0915badc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0915badc, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0915badc);
}

extern CEvTime time0915e18c __asm__("d_09d8072c");
void staticInit0915e18c(int initialize, int priority) __asm__("FUN_0915e188");

void staticInit0915e18c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0915e18c, 2, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0915e18c);
}

extern CEvTime time0915ebfc __asm__("d_09d80732");
void staticInit0915ebfc(int initialize, int priority) __asm__("FUN_0915ebf8");

void staticInit0915ebfc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0915ebfc, 2, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0915ebfc);
}

extern CEvTime time091621b8 __asm__("d_09d8077c");
void staticInit091621b8(int initialize, int priority) __asm__("FUN_091621b4");

void staticInit091621b8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091621b8, 3, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091621b8);
}

extern CEvTime time09162a8c __asm__("d_09d80782");
void staticInit09162a8c(int initialize, int priority) __asm__("FUN_09162a88");

void staticInit09162a8c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09162a8c, 3, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09162a8c);
}

extern CEvTime time09164f38 __asm__("d_09d807cc");
void staticInit09164f38(int initialize, int priority) __asm__("FUN_09164f34");

void staticInit09164f38(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09164f38, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09164f38);
}

extern CEvTime time0916596c __asm__("d_09d807d2");
void staticInit0916596c(int initialize, int priority) __asm__("FUN_09165968");

void staticInit0916596c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0916596c, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0916596c);
}

extern CEvTime time0916a358 __asm__("d_09d8086c");
void staticInit0916a358(int initialize, int priority) __asm__("FUN_0916a354");

void staticInit0916a358(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0916a358, 5, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0916a358);
}

extern CEvTime time0916b0c4 __asm__("d_09d80872");
void staticInit0916b0c4(int initialize, int priority) __asm__("FUN_0916b0c0");

void staticInit0916b0c4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0916b0c4, 5, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0916b0c4);
}

extern CEvTime time0916eae8 __asm__("d_09d808bc");
void staticInit0916eae8(int initialize, int priority) __asm__("FUN_0916eae4");

void staticInit0916eae8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0916eae8, 5, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0916eae8);
}

extern CEvTime time0916f6c4 __asm__("d_09d808c2");
void staticInit0916f6c4(int initialize, int priority) __asm__("FUN_0916f6c0");

void staticInit0916f6c4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0916f6c4, 5, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0916f6c4);
}

extern CEvTime time09171f70 __asm__("d_09d8090c");
void staticInit09171f70(int initialize, int priority) __asm__("FUN_09171f6c");

void staticInit09171f70(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09171f70, 5, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09171f70);
}

extern CEvTime time0917299c __asm__("d_09d80912");
void staticInit0917299c(int initialize, int priority) __asm__("FUN_09172998");

void staticInit0917299c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0917299c, 5, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0917299c);
}

extern CEvTime time091754d0 __asm__("d_09d809ac");
void staticInit091754d0(int initialize, int priority) __asm__("FUN_091754cc");

void staticInit091754d0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091754d0, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091754d0);
}

extern CEvTime time09175aa8 __asm__("d_09d809b2");
void staticInit09175aa8(int initialize, int priority) __asm__("FUN_09175aa4");

void staticInit09175aa8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09175aa8, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09175aa8);
}

extern CEvTime time09177874 __asm__("d_09d809fc");
void staticInit09177874(int initialize, int priority) __asm__("FUN_09177870");

void staticInit09177874(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09177874, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09177874);
}

extern CEvTime time091782d8 __asm__("d_09d80a02");
void staticInit091782d8(int initialize, int priority) __asm__("FUN_091782d4");

void staticInit091782d8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091782d8, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091782d8);
}

extern CEvTime time0917b2dc __asm__("d_09d80a74");
void staticInit0917b2dc(int initialize, int priority) __asm__("FUN_0917b2d8");

void staticInit0917b2dc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0917b2dc, 9, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0917b2dc);
}

extern CEvTime time0917be5c __asm__("d_09d80a7a");
void staticInit0917be5c(int initialize, int priority) __asm__("FUN_0917be58");

void staticInit0917be5c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0917be5c, 9, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0917be5c);
}

extern CEvTime time0917e244 __asm__("d_09d80b14");
void staticInit0917e244(int initialize, int priority) __asm__("FUN_0917e240");

void staticInit0917e244(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0917e244, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0917e244);
}

extern CEvTime time0917ec08 __asm__("d_09d80b1a");
void staticInit0917ec08(int initialize, int priority) __asm__("FUN_0917ec04");

void staticInit0917ec08(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0917ec08, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0917ec08);
}

extern CEvTime time091853a8 __asm__("d_09d80c04");
void staticInit091853a8(int initialize, int priority) __asm__("FUN_091853a4");

void staticInit091853a8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091853a8, 4, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091853a8);
}

extern CEvTime time09186778 __asm__("d_09d80c0a");
void staticInit09186778(int initialize, int priority) __asm__("FUN_09186774");

void staticInit09186778(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09186778, 4, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09186778);
}

extern CEvTime time0918a09c __asm__("d_09d80ca4");
void staticInit0918a09c(int initialize, int priority) __asm__("FUN_0918a098");

void staticInit0918a09c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0918a09c, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0918a09c);
}

extern CEvTime time0918a56c __asm__("d_09d80caa");
void staticInit0918a56c(int initialize, int priority) __asm__("FUN_0918a568");

void staticInit0918a56c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0918a56c, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0918a56c);
}

extern CEvTime time0918b51c __asm__("d_09d80cf4");
void staticInit0918b51c(int initialize, int priority) __asm__("FUN_0918b518");

void staticInit0918b51c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0918b51c, 0, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0918b51c);
}

extern CEvTime time0918ba34 __asm__("d_09d80cfa");
void staticInit0918ba34(int initialize, int priority) __asm__("FUN_0918ba30");

void staticInit0918ba34(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0918ba34, 0, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0918ba34);
}

extern CEvTime time0918d59c __asm__("d_09d80d44");
void staticInit0918d59c(int initialize, int priority) __asm__("FUN_0918d598");

void staticInit0918d59c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0918d59c, 0, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0918d59c);
}

extern CEvTime time0918dc68 __asm__("d_09d80d4a");
void staticInit0918dc68(int initialize, int priority) __asm__("FUN_0918dc64");

void staticInit0918dc68(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0918dc68, 0, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0918dc68);
}

extern CEvTime time09193628 __asm__("d_09d80de4");
void staticInit09193628(int initialize, int priority) __asm__("FUN_09193624");

void staticInit09193628(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09193628, 0, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09193628);
}

extern CEvTime time09193b44 __asm__("d_09d80dea");
void staticInit09193b44(int initialize, int priority) __asm__("FUN_09193b40");

void staticInit09193b44(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09193b44, 0, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09193b44);
}

extern CEvTime time09194f70 __asm__("d_09d80e34");
void staticInit09194f70(int initialize, int priority) __asm__("FUN_09194f6c");

void staticInit09194f70(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09194f70, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09194f70);
}

extern CEvTime time09195684 __asm__("d_09d80e3a");
void staticInit09195684(int initialize, int priority) __asm__("FUN_09195680");

void staticInit09195684(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09195684, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09195684);
}

extern CEvTime time0919a510 __asm__("d_09d80f4c");
void staticInit0919a510(int initialize, int priority) __asm__("FUN_0919a50c");

void staticInit0919a510(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0919a510, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0919a510);
}

extern CEvTime time0919ab58 __asm__("d_09d80f52");
void staticInit0919ab58(int initialize, int priority) __asm__("FUN_0919ab54");

void staticInit0919ab58(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0919ab58, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0919ab58);
}

extern CEvTime time0919c8f0 __asm__("d_09d80f9c");
void staticInit0919c8f0(int initialize, int priority) __asm__("FUN_0919c8ec");

void staticInit0919c8f0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0919c8f0, 10, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0919c8f0);
}

extern CEvTime time0919d19c __asm__("d_09d80fa2");
void staticInit0919d19c(int initialize, int priority) __asm__("FUN_0919d198");

void staticInit0919d19c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0919d19c, 3, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0919d19c);
}

extern CEvTime time0919d754 __asm__("d_09d80fa8");
void staticInit0919d754(int initialize, int priority) __asm__("FUN_0919d750");

void staticInit0919d754(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0919d754, 3, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0919d754);
}

extern CEvTime time091a00cc __asm__("d_09d80ff4");
void staticInit091a00cc(int initialize, int priority) __asm__("FUN_091a00c8");

void staticInit091a00cc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091a00cc, 6, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091a00cc);
}

extern CEvTime time091a0c08 __asm__("d_09d80ffa");
void staticInit091a0c08(int initialize, int priority) __asm__("FUN_091a0c04");

void staticInit091a0c08(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091a0c08, 6, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091a0c08);
}

extern CEvTime time091a2b34 __asm__("d_09d81044");
void staticInit091a2b34(int initialize, int priority) __asm__("FUN_091a2b30");

void staticInit091a2b34(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091a2b34, 2, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091a2b34);
}

extern CEvTime time091a4d7c __asm__("d_09d8109c");
void staticInit091a4d7c(int initialize, int priority) __asm__("FUN_091a4d78");

void staticInit091a4d7c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091a4d7c, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091a4d7c);
}

extern CEvTime time091a52b0 __asm__("d_09d810a2");
void staticInit091a52b0(int initialize, int priority) __asm__("FUN_091a52ac");

void staticInit091a52b0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091a52b0, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091a52b0);
}

extern CEvTime time091a7ffc __asm__("d_09d810ec");
void staticInit091a7ffc(int initialize, int priority) __asm__("FUN_091a7ff8");

void staticInit091a7ffc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091a7ffc, 4, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091a7ffc);
}

extern CEvTime time091a8c08 __asm__("d_09d810f2");
void staticInit091a8c08(int initialize, int priority) __asm__("FUN_091a8c04");

void staticInit091a8c08(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091a8c08, 4, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091a8c08);
}

extern CEvTime time091acd64 __asm__("d_09d8113c");
void staticInit091acd64(int initialize, int priority) __asm__("FUN_091acd60");

void staticInit091acd64(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091acd64, 8, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091acd64);
}

extern CEvTime time091ae468 __asm__("d_09d81142");
void staticInit091ae468(int initialize, int priority) __asm__("FUN_091ae464");

void staticInit091ae468(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091ae468, 8, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091ae468);
}

extern CEvTime time091b0168 __asm__("d_09d8118c");
void staticInit091b0168(int initialize, int priority) __asm__("FUN_091b0164");

void staticInit091b0168(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091b0168, 6, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091b0168);
}

extern CEvTime time091b07b8 __asm__("d_09d81192");
void staticInit091b07b8(int initialize, int priority) __asm__("FUN_091b07b4");

void staticInit091b07b8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091b07b8, 6, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091b07b8);
}

extern CEvTime time091b506c __asm__("d_09d811e2");
void staticInit091b506c(int initialize, int priority) __asm__("FUN_091b5068");

void staticInit091b506c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091b506c, 10, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091b506c);
}

extern CEvTime time091b5ae0 __asm__("d_09d811e8");
void staticInit091b5ae0(int initialize, int priority) __asm__("FUN_091b5adc");

void staticInit091b5ae0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091b5ae0, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091b5ae0);
}

extern CEvTime time091b5fa4 __asm__("d_09d811ee");
void staticInit091b5fa4(int initialize, int priority) __asm__("FUN_091b5fa0");

void staticInit091b5fa4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091b5fa4, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091b5fa4);
}

extern CEvTime time091b8c8c __asm__("d_09d81288");
void staticInit091b8c8c(int initialize, int priority) __asm__("FUN_091b8c88");

void staticInit091b8c8c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091b8c8c, 2, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091b8c8c);
}

extern CEvTime time091b93d0 __asm__("d_09d8128e");
void staticInit091b93d0(int initialize, int priority) __asm__("FUN_091b93cc");

void staticInit091b93d0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091b93d0, 2, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091b93d0);
}

extern CEvTime time091bd264 __asm__("d_09d81328");
void staticInit091bd264(int initialize, int priority) __asm__("FUN_091bd260");

void staticInit091bd264(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091bd264, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091bd264);
}

extern CEvTime time091c0e34 __asm__("d_09d81380");
void staticInit091c0e34(int initialize, int priority) __asm__("FUN_091c0e30");

void staticInit091c0e34(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091c0e34, 5, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091c0e34);
}

extern CEvTime time091c1bf8 __asm__("d_09d81386");
void staticInit091c1bf8(int initialize, int priority) __asm__("FUN_091c1bf4");

void staticInit091c1bf8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091c1bf8, 5, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091c1bf8);
}

extern CEvTime time091c46c0 __asm__("d_09d813d0");
void staticInit091c46c0(int initialize, int priority) __asm__("FUN_091c46bc");

void staticInit091c46c0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091c46c0, 5, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091c46c0);
}

extern CEvTime time091c5168 __asm__("d_09d813d6");
void staticInit091c5168(int initialize, int priority) __asm__("FUN_091c5164");

void staticInit091c5168(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091c5168, 5, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091c5168);
}

extern CEvTime time091c675c __asm__("d_09d81420");
void staticInit091c675c(int initialize, int priority) __asm__("FUN_091c6758");

void staticInit091c675c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091c675c, 5, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091c675c);
}

extern CEvTime time091c6d4c __asm__("d_09d81426");
void staticInit091c6d4c(int initialize, int priority) __asm__("FUN_091c6d48");

void staticInit091c6d4c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091c6d4c, 5, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091c6d4c);
}

extern CEvTime time091cb538 __asm__("d_09d81510");
void staticInit091cb538(int initialize, int priority) __asm__("FUN_091cb534");

void staticInit091cb538(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091cb538, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091cb538);
}

extern CEvTime time091cbb7c __asm__("d_09d81516");
void staticInit091cbb7c(int initialize, int priority) __asm__("FUN_091cbb78");

void staticInit091cbb7c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091cbb7c, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091cbb7c);
}

extern CEvTime time091cd52c __asm__("d_09d81560");
void staticInit091cd52c(int initialize, int priority) __asm__("FUN_091cd528");

void staticInit091cd52c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091cd52c, 2, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091cd52c);
}

extern CEvTime time091cdc58 __asm__("d_09d81566");
void staticInit091cdc58(int initialize, int priority) __asm__("FUN_091cdc54");

void staticInit091cdc58(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091cdc58, 2, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091cdc58);
}

