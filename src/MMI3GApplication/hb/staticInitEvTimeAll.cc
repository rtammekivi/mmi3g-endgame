/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CEvTime;

void evTimeInit(CEvTime *t, int a, int b) __asm__("FUN_08084d62");
void evTimeFini(CEvTime *t) __asm__("FUN_08084da2");

extern CEvTime time08061afc __asm__("d_09a6af38");
void staticInit08061afc(int initialize, int priority) __asm__("FUN_08061af8");

void staticInit08061afc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08061afc, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08061afc);
}

extern CEvTime time08085040 __asm__("d_09a6b5ee");
void staticInit08085040(int initialize, int priority) __asm__("FUN_0808503c");

void staticInit08085040(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08085040, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08085040);
}

extern CEvTime time08088b24 __asm__("d_09a6b6b0");
void staticInit08088b24(int initialize, int priority) __asm__("FUN_08088b20");

void staticInit08088b24(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08088b24, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08088b24);
}

extern CEvTime time0808ac0c __asm__("d_09a6b6fc");
void staticInit0808ac0c(int initialize, int priority) __asm__("FUN_0808ac08");

void staticInit0808ac0c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0808ac0c, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0808ac0c);
}

extern CEvTime time08105a98 __asm__("d_09a6cb7c");
void staticInit08105a98(int initialize, int priority) __asm__("FUN_08105a94");

void staticInit08105a98(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08105a98, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08105a98);
}

extern CEvTime time08108940 __asm__("d_09a6cb82");
void staticInit08108940(int initialize, int priority) __asm__("FUN_0810893c");

void staticInit08108940(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08108940, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08108940);
}

extern CEvTime time08175454 __asm__("d_09a6dcf0");
void staticInit08175454(int initialize, int priority) __asm__("FUN_08175450");

void staticInit08175454(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08175454, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08175454);
}

extern CEvTime time08178c7c __asm__("d_09a6dcf6");
void staticInit08178c7c(int initialize, int priority) __asm__("FUN_08178c78");

void staticInit08178c7c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08178c7c, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08178c7c);
}

extern CEvTime time0817dd84 __asm__("d_09a6dd40");
void staticInit0817dd84(int initialize, int priority) __asm__("FUN_0817dd80");

void staticInit0817dd84(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0817dd84, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0817dd84);
}

extern CEvTime time08180148 __asm__("d_09a6dd68");
void staticInit08180148(int initialize, int priority) __asm__("FUN_08180144");

void staticInit08180148(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08180148, 1, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08180148);
}

extern CEvTime time0832dc48 __asm__("d_09cd8cb8");
void staticInit0832dc48(int initialize, int priority) __asm__("FUN_0832dc44");

void staticInit0832dc48(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0832dc48, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0832dc48);
}

extern CEvTime time0832f578 __asm__("d_09cd8ce0");
void staticInit0832f578(int initialize, int priority) __asm__("FUN_0832f574");

void staticInit0832f578(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0832f578, 1, 7);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0832f578);
}

extern CEvTime time08330c1c __asm__("d_09cd8d08");
void staticInit08330c1c(int initialize, int priority) __asm__("FUN_08330c18");

void staticInit08330c1c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08330c1c, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08330c1c);
}

extern CEvTime time0838dfb4 __asm__("d_09cd9698");
void staticInit0838dfb4(int initialize, int priority) __asm__("FUN_0838dfb0");

void staticInit0838dfb4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0838dfb4, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0838dfb4);
}

extern CEvTime time083906a4 __asm__("d_09cd96e4");
void staticInit083906a4(int initialize, int priority) __asm__("FUN_083906a0");

void staticInit083906a4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time083906a4, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time083906a4);
}

extern CEvTime time083918d4 __asm__("d_09cd96ea");
void staticInit083918d4(int initialize, int priority) __asm__("FUN_083918d0");

void staticInit083918d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time083918d4, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time083918d4);
}

extern CEvTime time0844277c __asm__("d_09cdc2d8");
void staticInit0844277c(int initialize, int priority) __asm__("FUN_08442778");

void staticInit0844277c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0844277c, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0844277c);
}

extern CEvTime time08443558 __asm__("d_09cdc300");
void staticInit08443558(int initialize, int priority) __asm__("FUN_08443554");

void staticInit08443558(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08443558, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08443558);
}

extern CEvTime time08444f44 __asm__("d_09cdc328");
void staticInit08444f44(int initialize, int priority) __asm__("FUN_08444f40");

void staticInit08444f44(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08444f44, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08444f44);
}

extern CEvTime time08447df8 __asm__("d_09cdc350");
void staticInit08447df8(int initialize, int priority) __asm__("FUN_08447df4");

void staticInit08447df8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08447df8, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08447df8);
}

extern CEvTime time0844e8e4 __asm__("d_09cdc418");
void staticInit0844e8e4(int initialize, int priority) __asm__("FUN_0844e8e0");

void staticInit0844e8e4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0844e8e4, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0844e8e4);
}

extern CEvTime time0844ee80 __asm__("d_09cdc41e");
void staticInit0844ee80(int initialize, int priority) __asm__("FUN_0844ee7c");

void staticInit0844ee80(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0844ee80, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0844ee80);
}

extern CEvTime time084540d4 __asm__("d_09cdc508");
void staticInit084540d4(int initialize, int priority) __asm__("FUN_084540d0");

void staticInit084540d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time084540d4, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time084540d4);
}

extern CEvTime time0845488c __asm__("d_09cdc50e");
void staticInit0845488c(int initialize, int priority) __asm__("FUN_08454888");

void staticInit0845488c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0845488c, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0845488c);
}

extern CEvTime time08455ebc __asm__("d_09cdc558");
void staticInit08455ebc(int initialize, int priority) __asm__("FUN_08455eb8");

void staticInit08455ebc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08455ebc, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08455ebc);
}

extern CEvTime time08456588 __asm__("d_09cdc55e");
void staticInit08456588(int initialize, int priority) __asm__("FUN_08456584");

void staticInit08456588(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08456588, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08456588);
}

extern CEvTime time08458e0c __asm__("d_09cdc5a8");
void staticInit08458e0c(int initialize, int priority) __asm__("FUN_08458e08");

void staticInit08458e0c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08458e0c, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08458e0c);
}

extern CEvTime time084597c4 __asm__("d_09cdc5ae");
void staticInit084597c4(int initialize, int priority) __asm__("FUN_084597c0");

void staticInit084597c4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time084597c4, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time084597c4);
}

extern CEvTime time0845bd08 __asm__("d_09cdc5f8");
void staticInit0845bd08(int initialize, int priority) __asm__("FUN_0845bd04");

void staticInit0845bd08(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0845bd08, 1, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0845bd08);
}

extern CEvTime time0845cb18 __asm__("d_09cdc5fe");
void staticInit0845cb18(int initialize, int priority) __asm__("FUN_0845cb14");

void staticInit0845cb18(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0845cb18, 1, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0845cb18);
}

extern CEvTime time0845ea78 __asm__("d_09cdc648");
void staticInit0845ea78(int initialize, int priority) __asm__("FUN_0845ea74");

void staticInit0845ea78(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0845ea78, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0845ea78);
}

extern CEvTime time0845f03c __asm__("d_09cdc64e");
void staticInit0845f03c(int initialize, int priority) __asm__("FUN_0845f038");

void staticInit0845f03c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0845f03c, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0845f03c);
}

extern CEvTime time08461ea0 __asm__("d_09cdc698");
void staticInit08461ea0(int initialize, int priority) __asm__("FUN_08461e9c");

void staticInit08461ea0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08461ea0, 1, 7);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08461ea0);
}

extern CEvTime time08462fc4 __asm__("d_09cdc69e");
void staticInit08462fc4(int initialize, int priority) __asm__("FUN_08462fc0");

void staticInit08462fc4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08462fc4, 1, 7);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08462fc4);
}

extern CEvTime time084659fc __asm__("d_09cdc6e8");
void staticInit084659fc(int initialize, int priority) __asm__("FUN_084659f8");

void staticInit084659fc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time084659fc, 1, 9);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time084659fc);
}

extern CEvTime time08466534 __asm__("d_09cdc6ee");
void staticInit08466534(int initialize, int priority) __asm__("FUN_08466530");

void staticInit08466534(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08466534, 1, 9);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08466534);
}

extern CEvTime time0846a2b4 __asm__("d_09cdc798");
void staticInit0846a2b4(int initialize, int priority) __asm__("FUN_0846a2b0");

void staticInit0846a2b4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0846a2b4, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0846a2b4);
}

extern CEvTime time0846b1f4 __asm__("d_09cdc7c0");
void staticInit0846b1f4(int initialize, int priority) __asm__("FUN_0846b1f0");

void staticInit0846b1f4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0846b1f4, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0846b1f4);
}

extern CEvTime time0846f77c __asm__("d_09cdc7e8");
void staticInit0846f77c(int initialize, int priority) __asm__("FUN_0846f778");

void staticInit0846f77c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0846f77c, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0846f77c);
}

extern CEvTime time08470828 __asm__("d_09cdc7ee");
void staticInit08470828(int initialize, int priority) __asm__("FUN_08470824");

void staticInit08470828(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08470828, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08470828);
}

extern CEvTime time08472d34 __asm__("d_09cdc838");
void staticInit08472d34(int initialize, int priority) __asm__("FUN_08472d30");

void staticInit08472d34(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08472d34, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08472d34);
}

extern CEvTime time08477ea8 __asm__("d_09cdc884");
void staticInit08477ea8(int initialize, int priority) __asm__("FUN_08477ea4");

void staticInit08477ea8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08477ea8, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08477ea8);
}

extern CEvTime time08478d48 __asm__("d_09cdc88a");
void staticInit08478d48(int initialize, int priority) __asm__("FUN_08478d44");

void staticInit08478d48(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08478d48, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08478d48);
}

extern CEvTime time0847b0b4 __asm__("d_09cdc8d4");
void staticInit0847b0b4(int initialize, int priority) __asm__("FUN_0847b0b0");

void staticInit0847b0b4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0847b0b4, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0847b0b4);
}

extern CEvTime time0848a4ac __asm__("d_09cdcfa4");
void staticInit0848a4ac(int initialize, int priority) __asm__("FUN_0848a4a8");

void staticInit0848a4ac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0848a4ac, 1, 9);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0848a4ac);
}

extern CEvTime time0848afa8 __asm__("d_09cdcfaa");
void staticInit0848afa8(int initialize, int priority) __asm__("FUN_0848afa4");

void staticInit0848afa8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0848afa8, 1, 9);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0848afa8);
}

extern CEvTime time0848e850 __asm__("d_09cdd040");
void staticInit0848e850(int initialize, int priority) __asm__("FUN_0848e84c");

void staticInit0848e850(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0848e850, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0848e850);
}

extern CEvTime time084cb708 __asm__("d_09cde9cc");
void staticInit084cb708(int initialize, int priority) __asm__("FUN_084cb704");

void staticInit084cb708(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time084cb708, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time084cb708);
}

extern CEvTime time084db840 __asm__("d_09cdeae4");
void staticInit084db840(int initialize, int priority) __asm__("FUN_084db83c");

void staticInit084db840(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time084db840, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time084db840);
}

extern CEvTime time0852b140 __asm__("d_09cdf714");
void staticInit0852b140(int initialize, int priority) __asm__("FUN_0852b13c");

void staticInit0852b140(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0852b140, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0852b140);
}

extern CEvTime time0852cce8 __asm__("d_09cdf760");
void staticInit0852cce8(int initialize, int priority) __asm__("FUN_0852cce4");

void staticInit0852cce8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0852cce8, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0852cce8);
}

extern CEvTime time08537f24 __asm__("d_09cdfb3c");
void staticInit08537f24(int initialize, int priority) __asm__("FUN_08537f20");

void staticInit08537f24(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08537f24, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08537f24);
}

extern CEvTime time085385f8 __asm__("d_09cdfb42");
void staticInit085385f8(int initialize, int priority) __asm__("FUN_085385f4");

void staticInit085385f8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time085385f8, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time085385f8);
}

extern CEvTime time0853c408 __asm__("d_09cdfb8c");
void staticInit0853c408(int initialize, int priority) __asm__("FUN_0853c404");

void staticInit0853c408(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0853c408, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0853c408);
}

extern CEvTime time0853f2c4 __asm__("d_09cdfcb8");
void staticInit0853f2c4(int initialize, int priority) __asm__("FUN_0853f2c0");

void staticInit0853f2c4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0853f2c4, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0853f2c4);
}

extern CEvTime time085401c8 __asm__("d_09cdfce0");
void staticInit085401c8(int initialize, int priority) __asm__("FUN_085401c4");

void staticInit085401c8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time085401c8, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time085401c8);
}

extern CEvTime time085423ac __asm__("d_09cdfdf4");
void staticInit085423ac(int initialize, int priority) __asm__("FUN_085423a8");

void staticInit085423ac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time085423ac, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time085423ac);
}

extern CEvTime time08542bfc __asm__("d_09cdfe20");
void staticInit08542bfc(int initialize, int priority) __asm__("FUN_08542bf8");

void staticInit08542bfc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08542bfc, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08542bfc);
}

extern CEvTime time08554f14 __asm__("d_09ce00e0");
void staticInit08554f14(int initialize, int priority) __asm__("FUN_08554f10");

void staticInit08554f14(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08554f14, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08554f14);
}

extern CEvTime time085f1ef8 __asm__("d_09ce27d8");
void staticInit085f1ef8(int initialize, int priority) __asm__("FUN_085f1ef4");

void staticInit085f1ef8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time085f1ef8, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time085f1ef8);
}

extern CEvTime time085f8ac0 __asm__("d_09ce28c8");
void staticInit085f8ac0(int initialize, int priority) __asm__("FUN_085f8abc");

void staticInit085f8ac0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time085f8ac0, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time085f8ac0);
}

extern CEvTime time0871e39c __asm__("d_09cf64a8");
void staticInit0871e39c(int initialize, int priority) __asm__("FUN_0871e398");

void staticInit0871e39c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0871e39c, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0871e39c);
}

extern CEvTime time08720b50 __asm__("d_09cf64f4");
void staticInit08720b50(int initialize, int priority) __asm__("FUN_08720b4c");

void staticInit08720b50(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08720b50, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08720b50);
}

extern CEvTime time08721938 __asm__("d_09cf64fa");
void staticInit08721938(int initialize, int priority) __asm__("FUN_08721934");

void staticInit08721938(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08721938, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08721938);
}

extern CEvTime time08723a98 __asm__("d_09cf6544");
void staticInit08723a98(int initialize, int priority) __asm__("FUN_08723a94");

void staticInit08723a98(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08723a98, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08723a98);
}

extern CEvTime time08724474 __asm__("d_09cf654a");
void staticInit08724474(int initialize, int priority) __asm__("FUN_08724470");

void staticInit08724474(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08724474, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08724474);
}

extern CEvTime time087268bc __asm__("d_09cf6594");
void staticInit087268bc(int initialize, int priority) __asm__("FUN_087268b8");

void staticInit087268bc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time087268bc, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time087268bc);
}

extern CEvTime time08727108 __asm__("d_09cf659a");
void staticInit08727108(int initialize, int priority) __asm__("FUN_08727104");

void staticInit08727108(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08727108, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08727108);
}

extern CEvTime time088d2a50 __asm__("d_09d01830");
void staticInit088d2a50(int initialize, int priority) __asm__("FUN_088d2a4c");

void staticInit088d2a50(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time088d2a50, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time088d2a50);
}

extern CEvTime time088d2e64 __asm__("d_09d01836");
void staticInit088d2e64(int initialize, int priority) __asm__("FUN_088d2e60");

void staticInit088d2e64(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time088d2e64, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time088d2e64);
}

extern CEvTime time088d3bd0 __asm__("d_09d01880");
void staticInit088d3bd0(int initialize, int priority) __asm__("FUN_088d3bcc");

void staticInit088d3bd0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time088d3bd0, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time088d3bd0);
}

extern CEvTime time088d4058 __asm__("d_09d01886");
void staticInit088d4058(int initialize, int priority) __asm__("FUN_088d4054");

void staticInit088d4058(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time088d4058, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time088d4058);
}

extern CEvTime time0895e0a4 __asm__("d_09d05244");
void staticInit0895e0a4(int initialize, int priority) __asm__("FUN_0895e0a0");

void staticInit0895e0a4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0895e0a4, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0895e0a4);
}

extern CEvTime time089695fc __asm__("d_09d05878");
void staticInit089695fc(int initialize, int priority) __asm__("FUN_089695f8");

void staticInit089695fc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time089695fc, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time089695fc);
}

extern CEvTime time089be71c __asm__("d_09d08ad0");
void staticInit089be71c(int initialize, int priority) __asm__("FUN_089be718");

void staticInit089be71c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time089be71c, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time089be71c);
}

extern CEvTime time089c2eb0 __asm__("d_09d08c10");
void staticInit089c2eb0(int initialize, int priority) __asm__("FUN_089c2eac");

void staticInit089c2eb0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time089c2eb0, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time089c2eb0);
}

extern CEvTime time089c81fc __asm__("d_09d08c7c");
void staticInit089c81fc(int initialize, int priority) __asm__("FUN_089c81f8");

void staticInit089c81fc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time089c81fc, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time089c81fc);
}

extern CEvTime time089c8540 __asm__("d_09d08c82");
void staticInit089c8540(int initialize, int priority) __asm__("FUN_089c853c");

void staticInit089c8540(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time089c8540, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time089c8540);
}

extern CEvTime time089c96a0 __asm__("d_09d08cd8");
void staticInit089c96a0(int initialize, int priority) __asm__("FUN_089c969c");

void staticInit089c96a0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time089c96a0, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time089c96a0);
}

extern CEvTime time089c9bd0 __asm__("d_09d08cde");
void staticInit089c9bd0(int initialize, int priority) __asm__("FUN_089c9bcc");

void staticInit089c9bd0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time089c9bd0, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time089c9bd0);
}

extern CEvTime time089cb678 __asm__("d_09d08d34");
void staticInit089cb678(int initialize, int priority) __asm__("FUN_089cb674");

void staticInit089cb678(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time089cb678, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time089cb678);
}

extern CEvTime time089d6ec8 __asm__("d_09d08d74");
void staticInit089d6ec8(int initialize, int priority) __asm__("FUN_089d6ec4");

void staticInit089d6ec8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time089d6ec8, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time089d6ec8);
}

extern CEvTime time089da484 __asm__("d_09d08dc0");
void staticInit089da484(int initialize, int priority) __asm__("FUN_089da480");

void staticInit089da484(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time089da484, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time089da484);
}

extern CEvTime time089dd594 __asm__("d_09d08e00");
void staticInit089dd594(int initialize, int priority) __asm__("FUN_089dd590");

void staticInit089dd594(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time089dd594, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time089dd594);
}

extern CEvTime time089ea628 __asm__("d_09d08e4c");
void staticInit089ea628(int initialize, int priority) __asm__("FUN_089ea624");

void staticInit089ea628(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time089ea628, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time089ea628);
}

extern CEvTime time089ee3bc __asm__("d_09d08ea8");
void staticInit089ee3bc(int initialize, int priority) __asm__("FUN_089ee3b8");

void staticInit089ee3bc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time089ee3bc, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time089ee3bc);
}

extern CEvTime time089eea74 __asm__("d_09d08eae");
void staticInit089eea74(int initialize, int priority) __asm__("FUN_089eea70");

void staticInit089eea74(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time089eea74, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time089eea74);
}

extern CEvTime time08c55850 __asm__("d_09d0a748");
void staticInit08c55850(int initialize, int priority) __asm__("FUN_08c5584c");

void staticInit08c55850(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08c55850, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08c55850);
}

extern CEvTime time08c55904 __asm__("d_09d0a74e");
void staticInit08c55904(int initialize, int priority) __asm__("FUN_08c55900");

void staticInit08c55904(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08c55904, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08c55904);
}

extern CEvTime time08c561d8 __asm__("d_09d0a778");
void staticInit08c561d8(int initialize, int priority) __asm__("FUN_08c561d4");

void staticInit08c561d8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08c561d8, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08c561d8);
}

extern CEvTime time08c56ed0 __asm__("d_09d0a77e");
void staticInit08c56ed0(int initialize, int priority) __asm__("FUN_08c56ecc");

void staticInit08c56ed0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08c56ed0, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08c56ed0);
}

extern CEvTime time08c7495c __asm__("d_09d0acf0");
void staticInit08c7495c(int initialize, int priority) __asm__("FUN_08c74958");

void staticInit08c7495c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08c7495c, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08c7495c);
}

extern CEvTime time08d22504 __asm__("d_09d0d020");
void staticInit08d22504(int initialize, int priority) __asm__("FUN_08d22500");

void staticInit08d22504(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08d22504, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08d22504);
}

extern CEvTime time08d2acb8 __asm__("d_09d0d180");
void staticInit08d2acb8(int initialize, int priority) __asm__("FUN_08d2acb4");

void staticInit08d2acb8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08d2acb8, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08d2acb8);
}

extern CEvTime time08d2cf98 __asm__("d_09d0d186");
void staticInit08d2cf98(int initialize, int priority) __asm__("FUN_08d2cf94");

void staticInit08d2cf98(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08d2cf98, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08d2cf98);
}

extern CEvTime time08dcd0c8 __asm__("d_09d0faa4");
void staticInit08dcd0c8(int initialize, int priority) __asm__("FUN_08dcd0c4");

void staticInit08dcd0c8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08dcd0c8, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08dcd0c8);
}

extern CEvTime time08dcdcac __asm__("d_09d0fad0");
void staticInit08dcdcac(int initialize, int priority) __asm__("FUN_08dcdca8");

void staticInit08dcdcac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08dcdcac, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08dcdcac);
}

extern CEvTime time08dd3060 __asm__("d_09d0fb48");
void staticInit08dd3060(int initialize, int priority) __asm__("FUN_08dd305c");

void staticInit08dd3060(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08dd3060, 1, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08dd3060);
}

extern CEvTime time08dd3b34 __asm__("d_09d0fb74");
void staticInit08dd3b34(int initialize, int priority) __asm__("FUN_08dd3b30");

void staticInit08dd3b34(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08dd3b34, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08dd3b34);
}

extern CEvTime time08dd3f80 __asm__("d_09d0fb7a");
void staticInit08dd3f80(int initialize, int priority) __asm__("FUN_08dd3f7c");

void staticInit08dd3f80(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08dd3f80, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08dd3f80);
}

extern CEvTime time08de7a90 __asm__("d_09d10030");
void staticInit08de7a90(int initialize, int priority) __asm__("FUN_08de7a8c");

void staticInit08de7a90(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08de7a90, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08de7a90);
}

extern CEvTime time08de830c __asm__("d_09d10036");
void staticInit08de830c(int initialize, int priority) __asm__("FUN_08de8308");

void staticInit08de830c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08de830c, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08de830c);
}

extern CEvTime time08dea0c0 __asm__("d_09d10080");
void staticInit08dea0c0(int initialize, int priority) __asm__("FUN_08dea0bc");

void staticInit08dea0c0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08dea0c0, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08dea0c0);
}

extern CEvTime time08dea7d4 __asm__("d_09d10086");
void staticInit08dea7d4(int initialize, int priority) __asm__("FUN_08dea7d0");

void staticInit08dea7d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08dea7d4, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08dea7d4);
}

extern CEvTime time08dec810 __asm__("d_09d100d0");
void staticInit08dec810(int initialize, int priority) __asm__("FUN_08dec80c");

void staticInit08dec810(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08dec810, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08dec810);
}

extern CEvTime time08dece48 __asm__("d_09d100d6");
void staticInit08dece48(int initialize, int priority) __asm__("FUN_08dece44");

void staticInit08dece48(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08dece48, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08dece48);
}

extern CEvTime time08dee4a8 __asm__("d_09d10120");
void staticInit08dee4a8(int initialize, int priority) __asm__("FUN_08dee4a4");

void staticInit08dee4a8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08dee4a8, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08dee4a8);
}

extern CEvTime time08def078 __asm__("d_09d10148");
void staticInit08def078(int initialize, int priority) __asm__("FUN_08def074");

void staticInit08def078(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08def078, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08def078);
}

extern CEvTime time08f5ab0c __asm__("d_09d76900");
void staticInit08f5ab0c(int initialize, int priority) __asm__("FUN_08f5ab08");

void staticInit08f5ab0c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08f5ab0c, 1, 7);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08f5ab0c);
}

extern CEvTime time08f5ffd0 __asm__("d_09d76930");
void staticInit08f5ffd0(int initialize, int priority) __asm__("FUN_08f5ffcc");

void staticInit08f5ffd0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08f5ffd0, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08f5ffd0);
}

extern CEvTime time08f80b0c __asm__("d_09d76b58");
void staticInit08f80b0c(int initialize, int priority) __asm__("FUN_08f80b08");

void staticInit08f80b0c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08f80b0c, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08f80b0c);
}

extern CEvTime time08fad5a0 __asm__("d_09d78134");
void staticInit08fad5a0(int initialize, int priority) __asm__("FUN_08fad59c");

void staticInit08fad5a0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08fad5a0, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08fad5a0);
}

extern CEvTime time08fade28 __asm__("d_09d78160");
void staticInit08fade28(int initialize, int priority) __asm__("FUN_08fade24");

void staticInit08fade28(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08fade28, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08fade28);
}

extern CEvTime time08faeafc __asm__("d_09d7818c");
void staticInit08faeafc(int initialize, int priority) __asm__("FUN_08faeaf8");

void staticInit08faeafc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08faeafc, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08faeafc);
}

extern CEvTime time08faf9e0 __asm__("d_09d781b8");
void staticInit08faf9e0(int initialize, int priority) __asm__("FUN_08faf9dc");

void staticInit08faf9e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08faf9e0, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08faf9e0);
}

extern CEvTime time08fb27fc __asm__("d_09d781e4");
void staticInit08fb27fc(int initialize, int priority) __asm__("FUN_08fb27f8");

void staticInit08fb27fc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08fb27fc, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08fb27fc);
}

extern CEvTime time08fb3bd4 __asm__("d_09d781ea");
void staticInit08fb3bd4(int initialize, int priority) __asm__("FUN_08fb3bd0");

void staticInit08fb3bd4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08fb3bd4, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08fb3bd4);
}

extern CEvTime time08fb5dc8 __asm__("d_09d78234");
void staticInit08fb5dc8(int initialize, int priority) __asm__("FUN_08fb5dc4");

void staticInit08fb5dc8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08fb5dc8, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08fb5dc8);
}

extern CEvTime time08fb6394 __asm__("d_09d7823a");
void staticInit08fb6394(int initialize, int priority) __asm__("FUN_08fb6390");

void staticInit08fb6394(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08fb6394, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08fb6394);
}

extern CEvTime time08fb7b48 __asm__("d_09d78284");
void staticInit08fb7b48(int initialize, int priority) __asm__("FUN_08fb7b44");

void staticInit08fb7b48(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08fb7b48, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08fb7b48);
}

extern CEvTime time08fb9d38 __asm__("d_09d782b0");
void staticInit08fb9d38(int initialize, int priority) __asm__("FUN_08fb9d34");

void staticInit08fb9d38(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08fb9d38, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08fb9d38);
}

extern CEvTime time08fba318 __asm__("d_09d782b6");
void staticInit08fba318(int initialize, int priority) __asm__("FUN_08fba314");

void staticInit08fba318(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08fba318, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08fba318);
}

extern CEvTime time08fd2f04 __asm__("d_09d78e5e");
void staticInit08fd2f04(int initialize, int priority) __asm__("FUN_08fd2f00");

void staticInit08fd2f04(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08fd2f04, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08fd2f04);
}

extern CEvTime time08fdd760 __asm__("d_09d7cbf8");
void staticInit08fdd760(int initialize, int priority) __asm__("FUN_08fdd75c");

void staticInit08fdd760(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08fdd760, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08fdd760);
}

extern CEvTime time08fe3468 __asm__("d_09d7cc7c");
void staticInit08fe3468(int initialize, int priority) __asm__("FUN_08fe3464");

void staticInit08fe3468(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08fe3468, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08fe3468);
}

extern CEvTime time09031594 __asm__("d_09d7d854");
void staticInit09031594(int initialize, int priority) __asm__("FUN_09031590");

void staticInit09031594(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09031594, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09031594);
}

extern CEvTime time09031ab0 __asm__("d_09d7d85a");
void staticInit09031ab0(int initialize, int priority) __asm__("FUN_09031aac");

void staticInit09031ab0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09031ab0, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09031ab0);
}

extern CEvTime time09032a58 __asm__("d_09d7d8a4");
void staticInit09032a58(int initialize, int priority) __asm__("FUN_09032a54");

void staticInit09032a58(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09032a58, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09032a58);
}

extern CEvTime time09050920 __asm__("d_09d7dd10");
void staticInit09050920(int initialize, int priority) __asm__("FUN_0905091c");

void staticInit09050920(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09050920, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09050920);
}

extern CEvTime time0905ec4c __asm__("d_09d7dfbc");
void staticInit0905ec4c(int initialize, int priority) __asm__("FUN_0905ec48");

void staticInit0905ec4c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0905ec4c, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0905ec4c);
}

extern CEvTime time0905f2e0 __asm__("d_09d7dfc2");
void staticInit0905f2e0(int initialize, int priority) __asm__("FUN_0905f2dc");

void staticInit0905f2e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0905f2e0, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0905f2e0);
}

extern CEvTime time0906063c __asm__("d_09d7e00c");
void staticInit0906063c(int initialize, int priority) __asm__("FUN_09060638");

void staticInit0906063c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0906063c, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0906063c);
}

extern CEvTime time09060cac __asm__("d_09d7e012");
void staticInit09060cac(int initialize, int priority) __asm__("FUN_09060ca8");

void staticInit09060cac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09060cac, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09060cac);
}

extern CEvTime time0906d56c __asm__("d_09d7e14c");
void staticInit0906d56c(int initialize, int priority) __asm__("FUN_0906d568");

void staticInit0906d56c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0906d56c, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0906d56c);
}

extern CEvTime time0906daec __asm__("d_09d7e152");
void staticInit0906daec(int initialize, int priority) __asm__("FUN_0906dae8");

void staticInit0906daec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0906daec, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0906daec);
}

extern CEvTime time090704f4 __asm__("d_09d7e1ec");
void staticInit090704f4(int initialize, int priority) __asm__("FUN_090704f0");

void staticInit090704f4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time090704f4, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time090704f4);
}

extern CEvTime time09070af8 __asm__("d_09d7e1f2");
void staticInit09070af8(int initialize, int priority) __asm__("FUN_09070af4");

void staticInit09070af8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09070af8, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09070af8);
}

extern CEvTime time09071e78 __asm__("d_09d7e23c");
void staticInit09071e78(int initialize, int priority) __asm__("FUN_09071e74");

void staticInit09071e78(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09071e78, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09071e78);
}

extern CEvTime time090723f8 __asm__("d_09d7e242");
void staticInit090723f8(int initialize, int priority) __asm__("FUN_090723f4");

void staticInit090723f8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time090723f8, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time090723f8);
}

extern CEvTime time09080810 __asm__("d_09d7e414");
void staticInit09080810(int initialize, int priority) __asm__("FUN_0908080c");

void staticInit09080810(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09080810, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09080810);
}

extern CEvTime time090822cc __asm__("d_09d7e46c");
void staticInit090822cc(int initialize, int priority) __asm__("FUN_090822c8");

void staticInit090822cc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time090822cc, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time090822cc);
}

extern CEvTime time09089038 __asm__("d_09d7e564");
void staticInit09089038(int initialize, int priority) __asm__("FUN_09089034");

void staticInit09089038(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09089038, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09089038);
}

extern CEvTime time09121cac __asm__("d_09d801fc");
void staticInit09121cac(int initialize, int priority) __asm__("FUN_09121ca8");

void staticInit09121cac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09121cac, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09121cac);
}

extern CEvTime time091292a4 __asm__("d_09d8027c");
void staticInit091292a4(int initialize, int priority) __asm__("FUN_091292a0");

void staticInit091292a4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091292a4, 1, 5);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091292a4);
}

extern CEvTime time09129984 __asm__("d_09d80282");
void staticInit09129984(int initialize, int priority) __asm__("FUN_09129980");

void staticInit09129984(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09129984, 1, 5);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09129984);
}

extern CEvTime time091396a0 __asm__("d_09d8040c");
void staticInit091396a0(int initialize, int priority) __asm__("FUN_0913969c");

void staticInit091396a0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091396a0, 1, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091396a0);
}

extern CEvTime time0913a03c __asm__("d_09d80412");
void staticInit0913a03c(int initialize, int priority) __asm__("FUN_0913a038");

void staticInit0913a03c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0913a03c, 1, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0913a03c);
}

extern CEvTime time0913bb8c __asm__("d_09d8045c");
void staticInit0913bb8c(int initialize, int priority) __asm__("FUN_0913bb88");

void staticInit0913bb8c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0913bb8c, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0913bb8c);
}

extern CEvTime time0913c1a0 __asm__("d_09d80462");
void staticInit0913c1a0(int initialize, int priority) __asm__("FUN_0913c19c");

void staticInit0913c1a0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0913c1a0, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0913c1a0);
}

extern CEvTime time091405cc __asm__("d_09d804fc");
void staticInit091405cc(int initialize, int priority) __asm__("FUN_091405c8");

void staticInit091405cc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091405cc, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091405cc);
}

extern CEvTime time09140c50 __asm__("d_09d80502");
void staticInit09140c50(int initialize, int priority) __asm__("FUN_09140c4c");

void staticInit09140c50(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09140c50, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09140c50);
}

extern CEvTime time09167440 __asm__("d_09d8081c");
void staticInit09167440(int initialize, int priority) __asm__("FUN_0916743c");

void staticInit09167440(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09167440, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09167440);
}

extern CEvTime time091678ec __asm__("d_09d80822");
void staticInit091678ec(int initialize, int priority) __asm__("FUN_091678e8");

void staticInit091678ec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091678ec, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091678ec);
}

extern CEvTime time09173cd4 __asm__("d_09d8095c");
void staticInit09173cd4(int initialize, int priority) __asm__("FUN_09173cd0");

void staticInit09173cd4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09173cd4, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09173cd4);
}

extern CEvTime time091740c0 __asm__("d_09d80962");
void staticInit091740c0(int initialize, int priority) __asm__("FUN_091740bc");

void staticInit091740c0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091740c0, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091740c0);
}

extern CEvTime time091795d0 __asm__("d_09d80a4c");
void staticInit091795d0(int initialize, int priority) __asm__("FUN_091795cc");

void staticInit091795d0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091795d0, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091795d0);
}

extern CEvTime time0917cfc8 __asm__("d_09d80ac4");
void staticInit0917cfc8(int initialize, int priority) __asm__("FUN_0917cfc4");

void staticInit0917cfc8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0917cfc8, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0917cfc8);
}

extern CEvTime time0917d330 __asm__("d_09d80aca");
void staticInit0917d330(int initialize, int priority) __asm__("FUN_0917d32c");

void staticInit0917d330(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0917d330, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0917d330);
}

extern CEvTime time0917fcfc __asm__("d_09d80b64");
void staticInit0917fcfc(int initialize, int priority) __asm__("FUN_0917fcf8");

void staticInit0917fcfc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0917fcfc, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0917fcfc);
}

extern CEvTime time09180094 __asm__("d_09d80b6a");
void staticInit09180094(int initialize, int priority) __asm__("FUN_09180090");

void staticInit09180094(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09180094, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09180094);
}

extern CEvTime time091812e8 __asm__("d_09d80bb4");
void staticInit091812e8(int initialize, int priority) __asm__("FUN_091812e4");

void staticInit091812e8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091812e8, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091812e8);
}

extern CEvTime time091818e4 __asm__("d_09d80bba");
void staticInit091818e4(int initialize, int priority) __asm__("FUN_091818e0");

void staticInit091818e4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091818e4, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091818e4);
}

extern CEvTime time09188bb8 __asm__("d_09d80c54");
void staticInit09188bb8(int initialize, int priority) __asm__("FUN_09188bb4");

void staticInit09188bb8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09188bb8, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09188bb8);
}

extern CEvTime time09189150 __asm__("d_09d80c5a");
void staticInit09189150(int initialize, int priority) __asm__("FUN_0918914c");

void staticInit09189150(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09189150, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09189150);
}

extern CEvTime time09190ef0 __asm__("d_09d80d94");
void staticInit09190ef0(int initialize, int priority) __asm__("FUN_09190eec");

void staticInit09190ef0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09190ef0, 1, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09190ef0);
}

extern CEvTime time09191c8c __asm__("d_09d80d9a");
void staticInit09191c8c(int initialize, int priority) __asm__("FUN_09191c88");

void staticInit09191c8c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09191c8c, 1, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09191c8c);
}

extern CEvTime time091966d8 __asm__("d_09d80e84");
void staticInit091966d8(int initialize, int priority) __asm__("FUN_091966d4");

void staticInit091966d8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091966d8, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091966d8);
}

extern CEvTime time091970e0 __asm__("d_09d80eac");
void staticInit091970e0(int initialize, int priority) __asm__("FUN_091970dc");

void staticInit091970e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091970e0, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091970e0);
}

extern CEvTime time0919762c __asm__("d_09d80eb2");
void staticInit0919762c(int initialize, int priority) __asm__("FUN_09197628");

void staticInit0919762c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0919762c, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0919762c);
}

extern CEvTime time09198620 __asm__("d_09d80efc");
void staticInit09198620(int initialize, int priority) __asm__("FUN_0919861c");

void staticInit09198620(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09198620, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09198620);
}

extern CEvTime time09198b6c __asm__("d_09d80f02");
void staticInit09198b6c(int initialize, int priority) __asm__("FUN_09198b68");

void staticInit09198b6c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09198b6c, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09198b6c);
}

extern CEvTime time091a34b4 __asm__("d_09d8104a");
void staticInit091a34b4(int initialize, int priority) __asm__("FUN_091a34b0");

void staticInit091a34b4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091a34b4, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091a34b4);
}

extern CEvTime time091a3a74 __asm__("d_09d81050");
void staticInit091a3a74(int initialize, int priority) __asm__("FUN_091a3a70");

void staticInit091a3a74(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091a3a74, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091a3a74);
}

extern CEvTime time091b206c __asm__("d_09d811dc");
void staticInit091b206c(int initialize, int priority) __asm__("FUN_091b2068");

void staticInit091b206c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091b206c, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091b206c);
}

extern CEvTime time091b7178 __asm__("d_09d81238");
void staticInit091b7178(int initialize, int priority) __asm__("FUN_091b7174");

void staticInit091b7178(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091b7178, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091b7178);
}

extern CEvTime time091b7660 __asm__("d_09d8123e");
void staticInit091b7660(int initialize, int priority) __asm__("FUN_091b765c");

void staticInit091b7660(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091b7660, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091b7660);
}

extern CEvTime time091baaf0 __asm__("d_09d812d8");
void staticInit091baaf0(int initialize, int priority) __asm__("FUN_091baaec");

void staticInit091baaf0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091baaf0, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091baaf0);
}

extern CEvTime time091bb094 __asm__("d_09d812de");
void staticInit091bb094(int initialize, int priority) __asm__("FUN_091bb090");

void staticInit091bb094(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091bb094, 1, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091bb094);
}

extern CEvTime time091bda2c __asm__("d_09d8132e");
void staticInit091bda2c(int initialize, int priority) __asm__("FUN_091bda28");

void staticInit091bda2c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091bda2c, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091bda2c);
}

extern CEvTime time091be034 __asm__("d_09d81334");
void staticInit091be034(int initialize, int priority) __asm__("FUN_091be030");

void staticInit091be034(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091be034, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091be034);
}

extern CEvTime time091c81d8 __asm__("d_09d81470");
void staticInit091c81d8(int initialize, int priority) __asm__("FUN_091c81d4");

void staticInit091c81d8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091c81d8, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091c81d8);
}

extern CEvTime time091c8718 __asm__("d_09d81476");
void staticInit091c8718(int initialize, int priority) __asm__("FUN_091c8714");

void staticInit091c8718(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091c8718, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091c8718);
}

extern CEvTime time091c97f0 __asm__("d_09d814c0");
void staticInit091c97f0(int initialize, int priority) __asm__("FUN_091c97ec");

void staticInit091c97f0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091c97f0, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091c97f0);
}

extern CEvTime time091c9c60 __asm__("d_09d814c6");
void staticInit091c9c60(int initialize, int priority) __asm__("FUN_091c9c5c");

void staticInit091c9c60(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091c9c60, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091c9c60);
}

extern CEvTime time091cfbb0 __asm__("d_09d815b0");
void staticInit091cfbb0(int initialize, int priority) __asm__("FUN_091cfbac");

void staticInit091cfbb0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091cfbb0, 1, 7);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091cfbb0);
}

extern CEvTime time091d0230 __asm__("d_09d815b6");
void staticInit091d0230(int initialize, int priority) __asm__("FUN_091d022c");

void staticInit091d0230(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091d0230, 1, 7);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091d0230);
}

extern CEvTime time091d16ac __asm__("d_09d81600");
void staticInit091d16ac(int initialize, int priority) __asm__("FUN_091d16a8");

void staticInit091d16ac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091d16ac, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091d16ac);
}

extern CEvTime time091d1bb0 __asm__("d_09d81606");
void staticInit091d1bb0(int initialize, int priority) __asm__("FUN_091d1bac");

void staticInit091d1bb0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091d1bb0, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091d1bb0);
}

extern CEvTime time091d2b7c __asm__("d_09d81650");
void staticInit091d2b7c(int initialize, int priority) __asm__("FUN_091d2b78");

void staticInit091d2b7c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091d2b7c, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091d2b7c);
}

extern CEvTime time091d305c __asm__("d_09d81656");
void staticInit091d305c(int initialize, int priority) __asm__("FUN_091d3058");

void staticInit091d305c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091d305c, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091d305c);
}

extern CEvTime time091d3ddc __asm__("d_09d816a0");
void staticInit091d3ddc(int initialize, int priority) __asm__("FUN_091d3dd8");

void staticInit091d3ddc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091d3ddc, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091d3ddc);
}

extern CEvTime time0922dcc0 __asm__("d_09d83540");
void staticInit0922dcc0(int initialize, int priority) __asm__("FUN_0922dcbc");

void staticInit0922dcc0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0922dcc0, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0922dcc0);
}

extern CEvTime time09374190 __asm__("d_09d8ea40");
void staticInit09374190(int initialize, int priority) __asm__("FUN_0937418c");

void staticInit09374190(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09374190, 1, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09374190);
}

extern CEvTime time093bccb0 __asm__("d_09da9c26");
void staticInit093bccb0(int initialize, int priority) __asm__("FUN_093bccac");

void staticInit093bccb0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time093bccb0, 1, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time093bccb0);
}

