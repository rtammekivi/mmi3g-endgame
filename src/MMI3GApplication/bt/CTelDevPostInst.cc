/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _Znwj=0x0807e738 _ZN8CTelPostC1Ei=0x0848f314 */
void *operator new(unsigned size) throw();

struct CTelPost {
    CTelPost(int h);
    char m_d[8];
};

int telHandle(char *p) __asm__("FUN_0806fb00");

int telTarget0849b978(char *self, CTelPost *post) __asm__("FUN_0849b978");
int telPost0848f510(char *self) __asm__("FUN_0848f510");

int telPost0848f510(char *self)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849b978(self + 136, post);
}

int telTarget0849b7dc(char *self, int a0, CTelPost *post) __asm__("FUN_0849b7dc");
int telPost0848f604(char *self, int a0) __asm__("FUN_0848f604");

int telPost0848f604(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849b7dc(self + 136, a0, post);
}

int telTarget0849b720(char *self, int a0, CTelPost *post) __asm__("FUN_0849b720");
int telPost0848f700(char *self, int a0) __asm__("FUN_0848f700");

int telPost0848f700(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849b720(self + 136, a0, post);
}

int telTarget0849b4f4(char *self, int a0, int a1, CTelPost *post) __asm__("FUN_0849b4f4");
int telPost0848f7fc(char *self, int a0, int a1) __asm__("FUN_0848f7fc");

int telPost0848f7fc(char *self, int a0, int a1)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849b4f4(self + 136, a0, a1, post);
}

int telTarget0849b438(char *self, int a0, CTelPost *post) __asm__("FUN_0849b438");
int telPost0848f8f8(char *self, int a0) __asm__("FUN_0848f8f8");

int telPost0848f8f8(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849b438(self + 136, a0, post);
}

int telTarget0849b664(char *self, int a0, CTelPost *post) __asm__("FUN_0849b664");
int telPost0848f9f4(char *self, int a0) __asm__("FUN_0848f9f4");

int telPost0848f9f4(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849b664(self + 136, a0, post);
}

int telTarget0849b5d8(char *self, CTelPost *post) __asm__("FUN_0849b5d8");
int telPost0848fae8(char *self) __asm__("FUN_0848fae8");

int telPost0848fae8(char *self)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849b5d8(self + 136, post);
}

int telTarget0849b37c(char *self, int a0, CTelPost *post) __asm__("FUN_0849b37c");
int telPost0848fbd4(char *self, int a0) __asm__("FUN_0848fbd4");

int telPost0848fbd4(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849b37c(self + 136, a0, post);
}

int telTarget0849b1c8(char *self, int a0, CTelPost *post) __asm__("FUN_0849b1c8");
int telPost0848fcd0(char *self, int a0) __asm__("FUN_0848fcd0");

int telPost0848fcd0(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849b1c8(self + 136, a0, post);
}

int telTarget0849b0c8(char *self, int a0, int a1, int a2, CTelPost *post) __asm__("FUN_0849b0c8");
int telPost0848fddc(char *self, int a0, int a1, int a2) __asm__("FUN_0848fddc");

int telPost0848fddc(char *self, int a0, int a1, int a2)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849b0c8(self + 136, a0, a1, a2, post);
}

int telTarget0849afc8(char *self, int a0, int a1, int a2, CTelPost *post) __asm__("FUN_0849afc8");
int telPost0848fee4(char *self, int a0, int a1, int a2) __asm__("FUN_0848fee4");

int telPost0848fee4(char *self, int a0, int a1, int a2)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849afc8(self + 136, a0, a1, a2, post);
}

int telTarget0849af0c(char *self, int a0, CTelPost *post) __asm__("FUN_0849af0c");
int telPost0848fff4(char *self, int a0) __asm__("FUN_0848fff4");

int telPost0848fff4(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849af0c(self + 136, a0, post);
}

int telTarget0849ae50(char *self, int a0, CTelPost *post) __asm__("FUN_0849ae50");
int telPost084900e8(char *self, int a0) __asm__("FUN_084900e8");

int telPost084900e8(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849ae50(self + 136, a0, post);
}

int telTarget0849ad94(char *self, int a0, CTelPost *post) __asm__("FUN_0849ad94");
int telPost084901dc(char *self, int a0) __asm__("FUN_084901dc");

int telPost084901dc(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849ad94(self + 136, a0, post);
}

int telTarget0849abe0(char *self, int a0, CTelPost *post) __asm__("FUN_0849abe0");
int telPost084902d8(char *self, int a0) __asm__("FUN_084902d8");

int telPost084902d8(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849abe0(self + 136, a0, post);
}

int telTarget0849aafc(char *self, int a0, int a1, CTelPost *post) __asm__("FUN_0849aafc");
int telPost084903d8(char *self, int a0, int a1) __asm__("FUN_084903d8");

int telPost084903d8(char *self, int a0, int a1)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849aafc(self + 136, a0, a1, post);
}

int telTarget0849aa18(char *self, int a0, int a1, CTelPost *post) __asm__("FUN_0849aa18");
int telPost084904dc(char *self, int a0, int a1) __asm__("FUN_084904dc");

int telPost084904dc(char *self, int a0, int a1)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849aa18(self + 136, a0, a1, post);
}

int telTarget0849a918(char *self, int a0, int a1, int a2, CTelPost *post) __asm__("FUN_0849a918");
int telPost084905d8(char *self, int a0, int a1, int a2) __asm__("FUN_084905d8");

int telPost084905d8(char *self, int a0, int a1, int a2)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849a918(self + 136, a0, a1, a2, post);
}

int telTarget0849a85c(char *self, int a0, CTelPost *post) __asm__("FUN_0849a85c");
int telPost084906e8(char *self, int a0) __asm__("FUN_084906e8");

int telPost084906e8(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849a85c(self + 136, a0, post);
}

int telTarget0849a7a0(char *self, int a0, CTelPost *post) __asm__("FUN_0849a7a0");
int telPost084907dc(char *self, int a0) __asm__("FUN_084907dc");

int telPost084907dc(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849a7a0(self + 136, a0, post);
}

int telTarget0849a714(char *self, CTelPost *post) __asm__("FUN_0849a714");
int telPost084908d0(char *self) __asm__("FUN_084908d0");

int telPost084908d0(char *self)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849a714(self + 136, post);
}

int telTarget0849a578(char *self, int a0, CTelPost *post) __asm__("FUN_0849a578");
int telPost084909c4(char *self, int a0) __asm__("FUN_084909c4");

int telPost084909c4(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849a578(self + 136, a0, post);
}

int telTarget0849a494(char *self, int a0, int a1, CTelPost *post) __asm__("FUN_0849a494");
int telPost08490ac0(char *self, int a0, int a1) __asm__("FUN_08490ac0");

int telPost08490ac0(char *self, int a0, int a1)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849a494(self + 136, a0, a1, post);
}

int telTarget0849a3d8(char *self, int a0, CTelPost *post) __asm__("FUN_0849a3d8");
int telPost08490bbc(char *self, int a0) __asm__("FUN_08490bbc");

int telPost08490bbc(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849a3d8(self + 136, a0, post);
}

int telTarget0849a31c(char *self, int a0, CTelPost *post) __asm__("FUN_0849a31c");
int telPost08490cb8(char *self, int a0) __asm__("FUN_08490cb8");

int telPost08490cb8(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849a31c(self + 136, a0, post);
}

int telTarget0849a290(char *self, CTelPost *post) __asm__("FUN_0849a290");
int telPost08490dac(char *self) __asm__("FUN_08490dac");

int telPost08490dac(char *self)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849a290(self + 136, post);
}

int telTarget0849a1b0(char *self, int a0, int a1, CTelPost *post) __asm__("FUN_0849a1b0");
int telPost08490e98(char *self, int a0, int a1) __asm__("FUN_08490e98");

int telPost08490e98(char *self, int a0, int a1)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849a1b0(self + 136, a0, a1, post);
}

int telTarget08499fe4(char *self, int a0, CTelPost *post) __asm__("FUN_08499fe4");
int telPost08490f9c(char *self, int a0) __asm__("FUN_08490f9c");

int telPost08490f9c(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget08499fe4(self + 136, a0, post);
}

int telTarget08499d18(char *self, int a0, CTelPost *post) __asm__("FUN_08499d18");
int telPost084912c8(char *self, int a0) __asm__("FUN_084912c8");

int telPost084912c8(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget08499d18(self + 136, a0, post);
}

int telTarget08499c38(char *self, int a0, int a1, CTelPost *post) __asm__("FUN_08499c38");
int telPost084913bc(char *self, int a0, int a1) __asm__("FUN_084913bc");

int telPost084913bc(char *self, int a0, int a1)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget08499c38(self + 136, a0, a1, post);
}

int telTarget08499b7c(char *self, int a0, CTelPost *post) __asm__("FUN_08499b7c");
int telPost084914b8(char *self, int a0) __asm__("FUN_084914b8");

int telPost084914b8(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget08499b7c(self + 136, a0, post);
}

int telTarget08499a80(char *self, int a0, int a1, int a2, CTelPost *post) __asm__("FUN_08499a80");
int telPost084915b4(char *self, int a0, int a1, int a2) __asm__("FUN_084915b4");

int telPost084915b4(char *self, int a0, int a1, int a2)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget08499a80(self + 136, a0, a1, a2, post);
}

int telTarget084999f4(char *self, CTelPost *post) __asm__("FUN_084999f4");
int telPost084916c4(char *self) __asm__("FUN_084916c4");

int telPost084916c4(char *self)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget084999f4(self + 136, post);
}

int telTarget08499968(char *self, CTelPost *post) __asm__("FUN_08499968");
int telPost084917b8(char *self) __asm__("FUN_084917b8");

int telPost084917b8(char *self)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget08499968(self + 136, post);
}

int telTarget084998ac(char *self, int a0, CTelPost *post) __asm__("FUN_084998ac");
int telPost084918b0(char *self, int a0) __asm__("FUN_084918b0");

int telPost084918b0(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget084998ac(self + 136, a0, post);
}

int telTarget084997cc(char *self, int a0, int a1, CTelPost *post) __asm__("FUN_084997cc");
int telPost084919ac(char *self, int a0, int a1) __asm__("FUN_084919ac");

int telPost084919ac(char *self, int a0, int a1)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget084997cc(self + 136, a0, a1, post);
}

int telTarget084996ec(char *self, int a0, int a1, CTelPost *post) __asm__("FUN_084996ec");
int telPost08491ab0(char *self, int a0, int a1) __asm__("FUN_08491ab0");

int telPost08491ab0(char *self, int a0, int a1)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget084996ec(self + 136, a0, a1, post);
}

int telTarget0849960c(char *self, int a0, int a1, CTelPost *post) __asm__("FUN_0849960c");
int telPost08491bb4(char *self, int a0, int a1) __asm__("FUN_08491bb4");

int telPost08491bb4(char *self, int a0, int a1)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849960c(self + 136, a0, a1, post);
}

int telTarget08499510(char *self, int a0, int a1, int a2, CTelPost *post) __asm__("FUN_08499510");
int telPost08491dc8(char *self, int a0, int a1, int a2) __asm__("FUN_08491dc8");

int telPost08491dc8(char *self, int a0, int a1, int a2)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget08499510(self + 136, a0, a1, a2, post);
}

int telTarget084992fc(char *self, int a0, int a1, int a2, CTelPost *post) __asm__("FUN_084992fc");
int telPost08491fdc(char *self, int a0, int a1, int a2) __asm__("FUN_08491fdc");

int telPost08491fdc(char *self, int a0, int a1, int a2)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget084992fc(self + 136, a0, a1, a2, post);
}

int telTarget0849921c(char *self, int a0, int a1, CTelPost *post) __asm__("FUN_0849921c");
int telPost084920ec(char *self, int a0, int a1) __asm__("FUN_084920ec");

int telPost084920ec(char *self, int a0, int a1)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849921c(self + 136, a0, a1, post);
}

int telTarget0849913c(char *self, int a0, int a1, CTelPost *post) __asm__("FUN_0849913c");
int telPost084921e8(char *self, int a0, int a1) __asm__("FUN_084921e8");

int telPost084921e8(char *self, int a0, int a1)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget0849913c(self + 136, a0, a1, post);
}

int telTarget08499080(char *self, int a0, CTelPost *post) __asm__("FUN_08499080");
int telPost084922e4(char *self, int a0) __asm__("FUN_084922e4");

int telPost084922e4(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget08499080(self + 136, a0, post);
}

int telTarget08498fc4(char *self, int a0, CTelPost *post) __asm__("FUN_08498fc4");
int telPost084923d8(char *self, int a0) __asm__("FUN_084923d8");

int telPost084923d8(char *self, int a0)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget08498fc4(self + 136, a0, post);
}

int telTarget08498ee4(char *self, int a0, int a1, CTelPost *post) __asm__("FUN_08498ee4");
int telPost084924d8(char *self, int a0, int a1) __asm__("FUN_084924d8");

int telPost084924d8(char *self, int a0, int a1)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget08498ee4(self + 136, a0, a1, post);
}

int telTarget08498de8(char *self, int a0, int a1, int a2, CTelPost *post) __asm__("FUN_08498de8");
int telPost084925dc(char *self, int a0, int a1, int a2) __asm__("FUN_084925dc");

int telPost084925dc(char *self, int a0, int a1, int a2)
{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget08498de8(self + 136, a0, a1, a2, post);
}
