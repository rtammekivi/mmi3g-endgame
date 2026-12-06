/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

typedef void *(*ProxyCreate)(const char *, const char *);

void *hbGetProxy(const char *interface, const char *name, ProxyCreate create, int major, int minor)
    __asm__("FUN_0809323c");

extern const char s08105b7c[] __asm__("s_093e886c");
void *create08105b7c(const char *, const char *) __asm__("FUN_08107a04");
void *getProxy08105b7c(const char *name) __asm__("FUN_08105b7c");

void *getProxy08105b7c(const char *name)
{
    return hbGetProxy(s08105b7c, name, create08105b7c, 0, 1);
}

extern const char s0817550c[] __asm__("s_094014ec");
void *create0817550c(const char *, const char *) __asm__("FUN_08177c94");
void *getProxy0817550c(const char *name) __asm__("FUN_0817550c");

void *getProxy0817550c(const char *name)
{
    return hbGetProxy(s0817550c, name, create0817550c, 1, 1);
}

extern const char s081cc1e0[] __asm__("s_0940e714");
void *create081cc1e0(const char *, const char *) __asm__("FUN_081cc760");
void *getProxy081cc1e0(const char *name) __asm__("FUN_081cc1e0");

void *getProxy081cc1e0(const char *name)
{
    return hbGetProxy(s081cc1e0, name, create081cc1e0, 1, 1);
}

extern const char s081ce4f4[] __asm__("s_0940e950");
void *create081ce4f4(const char *, const char *) __asm__("FUN_081ce8ac");
void *getProxy081ce4f4(const char *name) __asm__("FUN_081ce4f4");

void *getProxy081ce4f4(const char *name)
{
    return hbGetProxy(s081ce4f4, name, create081ce4f4, 1, 1);
}

extern const char s081d0834[] __asm__("s_0940eb7c");
void *create081d0834(const char *, const char *) __asm__("FUN_081d0c38");
void *getProxy081d0834(const char *name) __asm__("FUN_081d0834");

void *getProxy081d0834(const char *name)
{
    return hbGetProxy(s081d0834, name, create081d0834, 1, 1);
}

extern const char s081d2ec0[] __asm__("s_0940edb0");
void *create081d2ec0(const char *, const char *) __asm__("FUN_081d35bc");
void *getProxy081d2ec0(const char *name) __asm__("FUN_081d2ec0");

void *getProxy081d2ec0(const char *name)
{
    return hbGetProxy(s081d2ec0, name, create081d2ec0, 1, 1);
}

extern const char s081d62bc[] __asm__("s_0940f0b4");
void *create081d62bc(const char *, const char *) __asm__("FUN_081d6634");
void *getProxy081d62bc(const char *name) __asm__("FUN_081d62bc");

void *getProxy081d62bc(const char *name)
{
    return hbGetProxy(s081d62bc, name, create081d62bc, 1, 1);
}

extern const char s081d7e08[] __asm__("s_0940f28c");
void *create081d7e08(const char *, const char *) __asm__("FUN_081d87f4");
void *getProxy081d7e08(const char *name) __asm__("FUN_081d7e08");

void *getProxy081d7e08(const char *name)
{
    return hbGetProxy(s081d7e08, name, create081d7e08, 1, 1);
}

extern const char s081da668[] __asm__("s_0940f590");
void *create081da668(const char *, const char *) __asm__("FUN_081da83c");
void *getProxy081da668(const char *name) __asm__("FUN_081da668");

void *getProxy081da668(const char *name)
{
    return hbGetProxy(s081da668, name, create081da668, 1, 1);
}

extern const char s081dbbbc[] __asm__("s_0940f744");
void *create081dbbbc(const char *, const char *) __asm__("FUN_081dbee4");
void *getProxy081dbbbc(const char *name) __asm__("FUN_081dbbbc");

void *getProxy081dbbbc(const char *name)
{
    return hbGetProxy(s081dbbbc, name, create081dbbbc, 1, 1);
}

extern const char s081dd038[] __asm__("s_0940f8d0");
void *create081dd038(const char *, const char *) __asm__("FUN_081dd414");
void *getProxy081dd038(const char *name) __asm__("FUN_081dd038");

void *getProxy081dd038(const char *name)
{
    return hbGetProxy(s081dd038, name, create081dd038, 1, 1);
}

extern const char s081dec88[] __asm__("s_0940faac");
void *create081dec88(const char *, const char *) __asm__("FUN_081df3b8");
void *getProxy081dec88(const char *name) __asm__("FUN_081dec88");

void *getProxy081dec88(const char *name)
{
    return hbGetProxy(s081dec88, name, create081dec88, 1, 1);
}

extern const char s0844a09c[] __asm__("s_0951b6b4");
void *create0844a09c(const char *, const char *) __asm__("FUN_0844a510");
void *getProxy0844a09c(const char *name) __asm__("FUN_0844a09c");

void *getProxy0844a09c(const char *name)
{
    return hbGetProxy(s0844a09c, name, create0844a09c, 1, 1);
}

extern const char s0844e978[] __asm__("s_0951bb24");
void *create0844e978(const char *, const char *) __asm__("FUN_0844ecf4");
void *getProxy0844e978(const char *name) __asm__("FUN_0844e978");

void *getProxy0844e978(const char *name)
{
    return hbGetProxy(s0844e978, name, create0844e978, 1, 1);
}

extern const char s0845116c[] __asm__("s_0951bd70");
void *create0845116c(const char *, const char *) __asm__("FUN_08451438");
void *getProxy0845116c(const char *name) __asm__("FUN_0845116c");

void *getProxy0845116c(const char *name)
{
    return hbGetProxy(s0845116c, name, create0845116c, 1, 1);
}

extern const char s08472838[] __asm__("s_0951daf4");
void *create08472838(const char *, const char *) __asm__("FUN_08472a40");
void *getProxy08472838(const char *name) __asm__("FUN_08472838");

void *getProxy08472838(const char *name)
{
    return hbGetProxy(s08472838, name, create08472838, 1, 1);
}

extern const char s08477f60[] __asm__("s_0951de10");
void *create08477f60(const char *, const char *) __asm__("FUN_084787a4");
void *getProxy08477f60(const char *name) __asm__("FUN_08477f60");

void *getProxy08477f60(const char *name)
{
    return hbGetProxy(s08477f60, name, create08477f60, 1, 1);
}

extern const char s084c8784[] __asm__("s_0953c030");
void *create084c8784(const char *, const char *) __asm__("FUN_084c9020");
void *getProxy084c8784(const char *name) __asm__("FUN_084c8784");

void *getProxy084c8784(const char *name)
{
    return hbGetProxy(s084c8784, name, create084c8784, 1, 1);
}

extern const char s084ceadc[] __asm__("s_0953c870");
void *create084ceadc(const char *, const char *) __asm__("FUN_084cf158");
void *getProxy084ceadc(const char *name) __asm__("FUN_084ceadc");

void *getProxy084ceadc(const char *name)
{
    return hbGetProxy(s084ceadc, name, create084ceadc, 1, 1);
}

extern const char s08524880[] __asm__("s_0954eff4");
void *create08524880(const char *, const char *) __asm__("FUN_08524a78");
void *getProxy08524880(const char *name) __asm__("FUN_08524880");

void *getProxy08524880(const char *name)
{
    return hbGetProxy(s08524880, name, create08524880, 1, 1);
}

extern const char s085277f4[] __asm__("s_0954f320");
void *create085277f4(const char *, const char *) __asm__("FUN_08527acc");
void *getProxy085277f4(const char *name) __asm__("FUN_085277f4");

void *getProxy085277f4(const char *name)
{
    return hbGetProxy(s085277f4, name, create085277f4, 1, 1);
}

extern const char s0852954c[] __asm__("s_0954f59c");
void *create0852954c(const char *, const char *) __asm__("FUN_08529908");
void *getProxy0852954c(const char *name) __asm__("FUN_0852954c");

void *getProxy0852954c(const char *name)
{
    return hbGetProxy(s0852954c, name, create0852954c, 1, 1);
}

extern const char s085f3588[] __asm__("s_0959a314");
void *create085f3588(const char *, const char *) __asm__("FUN_085f3830");
void *getProxy085f3588(const char *name) __asm__("FUN_085f3588");

void *getProxy085f3588(const char *name)
{
    return hbGetProxy(s085f3588, name, create085f3588, 1, 1);
}

extern const char s085f53ec[] __asm__("s_0959a56c");
void *create085f53ec(const char *, const char *) __asm__("FUN_085f5c08");
void *getProxy085f53ec(const char *name) __asm__("FUN_085f53ec");

void *getProxy085f53ec(const char *name)
{
    return hbGetProxy(s085f53ec, name, create085f53ec, 1, 1);
}

extern const char s086c2c58[] __asm__("s_095c6d20");
void *create086c2c58(const char *, const char *) __asm__("FUN_086c36d4");
void *getProxy086c2c58(const char *name) __asm__("FUN_086c2c58");

void *getProxy086c2c58(const char *name)
{
    return hbGetProxy(s086c2c58, name, create086c2c58, 1, 1);
}

extern const char s08705960[] __asm__("s_095d7418");
void *create08705960(const char *, const char *) __asm__("FUN_08705b90");
void *getProxy08705960(const char *name) __asm__("FUN_08705960");

void *getProxy08705960(const char *name)
{
    return hbGetProxy(s08705960, name, create08705960, 1, 1);
}

extern const char s087068d0[] __asm__("s_095d7570");
void *create087068d0(const char *, const char *) __asm__("FUN_08706ac0");
void *getProxy087068d0(const char *name) __asm__("FUN_087068d0");

void *getProxy087068d0(const char *name)
{
    return hbGetProxy(s087068d0, name, create087068d0, 1, 1);
}

extern const char s0870814c[] __asm__("s_095d7770");
void *create0870814c(const char *, const char *) __asm__("FUN_0870836c");
void *getProxy0870814c(const char *name) __asm__("FUN_0870814c");

void *getProxy0870814c(const char *name)
{
    return hbGetProxy(s0870814c, name, create0870814c, 1, 1);
}

extern const char s08711068[] __asm__("s_095d7c20");
void *create08711068(const char *, const char *) __asm__("FUN_087130f4");
void *getProxy08711068(const char *name) __asm__("FUN_08711068");

void *getProxy08711068(const char *name)
{
    return hbGetProxy(s08711068, name, create08711068, 1, 1);
}

extern const char s0871b768[] __asm__("s_095d859c");
void *create0871b768(const char *, const char *) __asm__("FUN_0871bdc0");
void *getProxy0871b768(const char *name) __asm__("FUN_0871b768");

void *getProxy0871b768(const char *name)
{
    return hbGetProxy(s0871b768, name, create0871b768, 1, 1);
}

extern const char s0871b794[] __asm__("s_095d859c");
void *create0871b794(const char *, const char *) __asm__("FUN_0871bdc0");
void *getProxy0871b794(const char *name) __asm__("FUN_0871b794");

void *getProxy0871b794(const char *name)
{
    return hbGetProxy(s0871b794, name, create0871b794, 0, 1);
}

extern const char s0871ddbc[] __asm__("s_095d87a8");
void *create0871ddbc(const char *, const char *) __asm__("FUN_0871dff4");
void *getProxy0871ddbc(const char *name) __asm__("FUN_0871ddbc");

void *getProxy0871ddbc(const char *name)
{
    return hbGetProxy(s0871ddbc, name, create0871ddbc, 1, 1);
}

extern const char s08720c00[] __asm__("s_095d8ab4");
void *create08720c00(const char *, const char *) __asm__("FUN_08721534");
void *getProxy08720c00(const char *name) __asm__("FUN_08720c00");

void *getProxy08720c00(const char *name)
{
    return hbGetProxy(s08720c00, name, create08720c00, 1, 1);
}

extern const char s08723b48[] __asm__("s_095d8e10");
void *create08723b48(const char *, const char *) __asm__("FUN_08724168");
void *getProxy08723b48(const char *name) __asm__("FUN_08723b48");

void *getProxy08723b48(const char *name)
{
    return hbGetProxy(s08723b48, name, create08723b48, 1, 1);
}

extern const char s0872696c[] __asm__("s_095d9100");
void *create0872696c(const char *, const char *) __asm__("FUN_08726de4");
void *getProxy0872696c(const char *name) __asm__("FUN_0872696c");

void *getProxy0872696c(const char *name)
{
    return hbGetProxy(s0872696c, name, create0872696c, 1, 1);
}

extern const char s0872ba88[] __asm__("s_095d95ac");
void *create0872ba88(const char *, const char *) __asm__("FUN_0872c718");
void *getProxy0872ba88(const char *name) __asm__("FUN_0872ba88");

void *getProxy0872ba88(const char *name)
{
    return hbGetProxy(s0872ba88, name, create0872ba88, 1, 1);
}

extern const char s08737b20[] __asm__("s_095d9eb0");
void *create08737b20(const char *, const char *) __asm__("FUN_08738154");
void *getProxy08737b20(const char *name) __asm__("FUN_08737b20");

void *getProxy08737b20(const char *name)
{
    return hbGetProxy(s08737b20, name, create08737b20, 1, 1);
}

extern const char s087687ec[] __asm__("s_095e53ec");
void *create087687ec(const char *, const char *) __asm__("FUN_08768c20");
void *getProxy087687ec(const char *name) __asm__("FUN_087687ec");

void *getProxy087687ec(const char *name)
{
    return hbGetProxy(s087687ec, name, create087687ec, 1, 1);
}

extern const char s088d2b08[] __asm__("s_096a5524");
void *create088d2b08(const char *, const char *) __asm__("FUN_088d2cd8");
void *getProxy088d2b08(const char *name) __asm__("FUN_088d2b08");

void *getProxy088d2b08(const char *name)
{
    return hbGetProxy(s088d2b08, name, create088d2b08, 1, 1);
}

extern const char s088d3c88[] __asm__("s_096a571c");
void *create088d3c88(const char *, const char *) __asm__("FUN_088d3e40");
void *getProxy088d3c88(const char *name) __asm__("FUN_088d3c88");

void *getProxy088d3c88(const char *name)
{
    return hbGetProxy(s088d3c88, name, create088d3c88, 1, 1);
}

extern const char s089c82ac[] __asm__("s_0971d6c0");
void *create089c82ac(const char *, const char *) __asm__("FUN_089c83b4");
void *getProxy089c82ac(const char *name) __asm__("FUN_089c82ac");

void *getProxy089c82ac(const char *name)
{
    return hbGetProxy(s089c82ac, name, create089c82ac, 1, 1);
}

extern const char s089c9734[] __asm__("s_0971da40");
void *create089c9734(const char *, const char *) __asm__("FUN_089c9918");
void *getProxy089c9734(const char *name) __asm__("FUN_089c9734");

void *getProxy089c9734(const char *name)
{
    return hbGetProxy(s089c9734, name, create089c9734, 1, 1);
}

extern const char s089ee450[] __asm__("s_09727e50");
void *create089ee450(const char *, const char *) __asm__("FUN_089ee720");
void *getProxy089ee450(const char *name) __asm__("FUN_089ee450");

void *getProxy089ee450(const char *name)
{
    return hbGetProxy(s089ee450, name, create089ee450, 1, 1);
}

extern const char s08d22d64[] __asm__("s_09832ac0");
void *create08d22d64(const char *, const char *) __asm__("FUN_08d22fa4");
void *getProxy08d22d64(const char *name) __asm__("FUN_08d22d64");

void *getProxy08d22d64(const char *name)
{
    return hbGetProxy(s08d22d64, name, create08d22d64, 1, 1);
}

extern const char s08d245d8[] __asm__("s_09832cc4");
void *create08d245d8(const char *, const char *) __asm__("FUN_08d24b30");
void *getProxy08d245d8(const char *name) __asm__("FUN_08d245d8");

void *getProxy08d245d8(const char *name)
{
    return hbGetProxy(s08d245d8, name, create08d245d8, 1, 1);
}

extern const char s08d25bec[] __asm__("s_09832e38");
void *create08d25bec(const char *, const char *) __asm__("FUN_08d25f1c");
void *getProxy08d25bec(const char *name) __asm__("FUN_08d25bec");

void *getProxy08d25bec(const char *name)
{
    return hbGetProxy(s08d25bec, name, create08d25bec, 1, 1);
}

extern const char s08d26de8[] __asm__("s_09832fb4");
void *create08d26de8(const char *, const char *) __asm__("FUN_08d27230");
void *getProxy08d26de8(const char *name) __asm__("FUN_08d26de8");

void *getProxy08d26de8(const char *name)
{
    return hbGetProxy(s08d26de8, name, create08d26de8, 1, 1);
}

extern const char s08d2ad7c[] __asm__("s_09833314");
void *create08d2ad7c(const char *, const char *) __asm__("FUN_08d2c498");
void *getProxy08d2ad7c(const char *name) __asm__("FUN_08d2ad7c");

void *getProxy08d2ad7c(const char *name)
{
    return hbGetProxy(s08d2ad7c, name, create08d2ad7c, 1, 1);
}

extern const char s08d2ada8[] __asm__("s_09833314");
void *create08d2ada8(const char *, const char *) __asm__("FUN_08d2c498");
void *getProxy08d2ada8(const char *name) __asm__("FUN_08d2ada8");

void *getProxy08d2ada8(const char *name)
{
    return hbGetProxy(s08d2ada8, name, create08d2ada8, 0, 1);
}

extern const char s08dca7b4[] __asm__("s_09851968");
void *create08dca7b4(const char *, const char *) __asm__("FUN_08dcb714");
void *getProxy08dca7b4(const char *name) __asm__("FUN_08dca7b4");

void *getProxy08dca7b4(const char *name)
{
    return hbGetProxy(s08dca7b4, name, create08dca7b4, 1, 1);
}

extern const char s08dcc588[] __asm__("s_09851b58");
void *create08dcc588(const char *, const char *) __asm__("FUN_08dccc78");
void *getProxy08dcc588(const char *name) __asm__("FUN_08dcc588");

void *getProxy08dcc588(const char *name)
{
    return hbGetProxy(s08dcc588, name, create08dcc588, 1, 1);
}

extern const char s08dcfb20[] __asm__("s_09851ee8");
void *create08dcfb20(const char *, const char *) __asm__("FUN_08dd02d4");
void *getProxy08dcfb20(const char *name) __asm__("FUN_08dcfb20");

void *getProxy08dcfb20(const char *name)
{
    return hbGetProxy(s08dcfb20, name, create08dcfb20, 1, 1);
}

extern const char s08de7b48[] __asm__("s_09858e48");
void *create08de7b48(const char *, const char *) __asm__("FUN_08de7edc");
void *getProxy08de7b48(const char *name) __asm__("FUN_08de7b48");

void *getProxy08de7b48(const char *name)
{
    return hbGetProxy(s08de7b48, name, create08de7b48, 1, 1);
}

extern const char s08dea178[] __asm__("s_098590f0");
void *create08dea178(const char *, const char *) __asm__("FUN_08dea418");
void *getProxy08dea178(const char *name) __asm__("FUN_08dea178");

void *getProxy08dea178(const char *name)
{
    return hbGetProxy(s08dea178, name, create08dea178, 1, 1);
}

extern const char s08dec8a4[] __asm__("s_09859348");
void *create08dec8a4(const char *, const char *) __asm__("FUN_08deca24");
void *getProxy08dec8a4(const char *name) __asm__("FUN_08dec8a4");

void *getProxy08dec8a4(const char *name)
{
    return hbGetProxy(s08dec8a4, name, create08dec8a4, 1, 1);
}

extern const char s08deec28[] __asm__("s_09859604");
void *create08deec28(const char *, const char *) __asm__("FUN_08deee0c");
void *getProxy08deec28(const char *name) __asm__("FUN_08deec28");

void *getProxy08deec28(const char *name)
{
    return hbGetProxy(s08deec28, name, create08deec28, 0, 1);
}

extern const char s08e45124[] __asm__("s_0986bc90");
void *create08e45124(const char *, const char *) __asm__("FUN_08e45328");
void *getProxy08e45124(const char *name) __asm__("FUN_08e45124");

void *getProxy08e45124(const char *name)
{
    return hbGetProxy(s08e45124, name, create08e45124, 1, 1);
}

extern const char s08e4a524[] __asm__("s_0986c770");
void *create08e4a524(const char *, const char *) __asm__("FUN_08e4a960");
void *getProxy08e4a524(const char *name) __asm__("FUN_08e4a524");

void *getProxy08e4a524(const char *name)
{
    return hbGetProxy(s08e4a524, name, create08e4a524, 1, 1);
}

extern const char s08e4a550[] __asm__("s_0986c770");
void *create08e4a550(const char *, const char *) __asm__("FUN_08e4a960");
void *getProxy08e4a550(const char *name) __asm__("FUN_08e4a550");

void *getProxy08e4a550(const char *name)
{
    return hbGetProxy(s08e4a550, name, create08e4a550, 0, 1);
}

extern const char s08e4bb4c[] __asm__("s_0986c8c0");
void *create08e4bb4c(const char *, const char *) __asm__("FUN_08e4bef0");
void *getProxy08e4bb4c(const char *name) __asm__("FUN_08e4bb4c");

void *getProxy08e4bb4c(const char *name)
{
    return hbGetProxy(s08e4bb4c, name, create08e4bb4c, 1, 1);
}

extern const char s08e4d5a4[] __asm__("s_0986caa8");
void *create08e4d5a4(const char *, const char *) __asm__("FUN_08e4d7b0");
void *getProxy08e4d5a4(const char *name) __asm__("FUN_08e4d5a4");

void *getProxy08e4d5a4(const char *name)
{
    return hbGetProxy(s08e4d5a4, name, create08e4d5a4, 1, 1);
}

extern const char s08f5a2d8[] __asm__("s_0992ff84");
void *create08f5a2d8(const char *, const char *) __asm__("FUN_08f5a734");
void *getProxy08f5a2d8(const char *name) __asm__("FUN_08f5a2d8");

void *getProxy08f5a2d8(const char *name)
{
    return hbGetProxy(s08f5a2d8, name, create08f5a2d8, 1, 1);
}

extern const char s08f63f90[] __asm__("s_09930aa4");
void *create08f63f90(const char *, const char *) __asm__("FUN_08f64a6c");
void *getProxy08f63f90(const char *name) __asm__("FUN_08f63f90");

void *getProxy08f63f90(const char *name)
{
    return hbGetProxy(s08f63f90, name, create08f63f90, 0, 1);
}

extern const char s08fad0fc[] __asm__("s_099518bc");
void *create08fad0fc(const char *, const char *) __asm__("FUN_08fad2c0");
void *getProxy08fad0fc(const char *name) __asm__("FUN_08fad0fc");

void *getProxy08fad0fc(const char *name)
{
    return hbGetProxy(s08fad0fc, name, create08fad0fc, 1, 1);
}

extern const char s08fad984[] __asm__("s_099519ac");
void *create08fad984(const char *, const char *) __asm__("FUN_08fadb84");
void *getProxy08fad984(const char *name) __asm__("FUN_08fad984");

void *getProxy08fad984(const char *name)
{
    return hbGetProxy(s08fad984, name, create08fad984, 1, 1);
}

extern const char s08fae230[] __asm__("s_09951a88");
void *create08fae230(const char *, const char *) __asm__("FUN_08fae7c4");
void *getProxy08fae230(const char *name) __asm__("FUN_08fae230");

void *getProxy08fae230(const char *name)
{
    return hbGetProxy(s08fae230, name, create08fae230, 1, 1);
}

extern const char s08faef04[] __asm__("s_09951c08");
void *create08faef04(const char *, const char *) __asm__("FUN_08faf5b8");
void *getProxy08faef04(const char *name) __asm__("FUN_08faef04");

void *getProxy08faef04(const char *name)
{
    return hbGetProxy(s08faef04, name, create08faef04, 1, 1);
}

extern const char s08fb9e30[] __asm__("s_09952658");
void *create08fb9e30(const char *, const char *) __asm__("FUN_08fba168");
void *getProxy08fb9e30(const char *name) __asm__("FUN_08fb9e30");

void *getProxy08fb9e30(const char *name)
{
    return hbGetProxy(s08fb9e30, name, create08fb9e30, 1, 1);
}

extern const char s08fd26c8[] __asm__("s_0996ef90");
void *create08fd26c8(const char *, const char *) __asm__("FUN_08fd2b3c");
void *getProxy08fd26c8(const char *name) __asm__("FUN_08fd26c8");

void *getProxy08fd26c8(const char *name)
{
    return hbGetProxy(s08fd26c8, name, create08fd26c8, 1, 1);
}

extern const char s09030404[] __asm__("d_0997d034");
void *create09030404(const char *, const char *) __asm__("FUN_090307d8");
void *getProxy09030404(const char *name) __asm__("FUN_09030404");

void *getProxy09030404(const char *name)
{
    return hbGetProxy(s09030404, name, create09030404, 1, 1);
}

extern const char s090503d0[] __asm__("d_09985c74");
void *create090503d0(const char *, const char *) __asm__("FUN_0905059c");
void *getProxy090503d0(const char *name) __asm__("FUN_090503d0");

void *getProxy090503d0(const char *name)
{
    return hbGetProxy(s090503d0, name, create090503d0, 1, 1);
}

extern const char s0905ecfc[] __asm__("d_0998b204");
void *create0905ecfc(const char *, const char *) __asm__("FUN_0905f018");
void *getProxy0905ecfc(const char *name) __asm__("FUN_0905ecfc");

void *getProxy0905ecfc(const char *name)
{
    return hbGetProxy(s0905ecfc, name, create0905ecfc, 1, 1);
}

extern const char s090606f4[] __asm__("d_0998b40c");
void *create090606f4(const char *, const char *) __asm__("FUN_090609d4");
void *getProxy090606f4(const char *name) __asm__("FUN_090606f4");

void *getProxy090606f4(const char *name)
{
    return hbGetProxy(s090606f4, name, create090606f4, 1, 1);
}

extern const char s09064fd8[] __asm__("s_0998b754");
void *create09064fd8(const char *, const char *) __asm__("FUN_09066030");
void *getProxy09064fd8(const char *name) __asm__("FUN_09064fd8");

void *getProxy09064fd8(const char *name)
{
    return hbGetProxy(s09064fd8, name, create09064fd8, 1, 1);
}

extern const char s090692e0[] __asm__("s_0998ba2c");
void *create090692e0(const char *, const char *) __asm__("FUN_090695bc");
void *getProxy090692e0(const char *name) __asm__("FUN_090692e0");

void *getProxy090692e0(const char *name)
{
    return hbGetProxy(s090692e0, name, create090692e0, 1, 1);
}

extern const char s0906b4c4[] __asm__("s_0998bc38");
void *create0906b4c4(const char *, const char *) __asm__("FUN_0906b880");
void *getProxy0906b4c4(const char *name) __asm__("FUN_0906b4c4");

void *getProxy0906b4c4(const char *name)
{
    return hbGetProxy(s0906b4c4, name, create0906b4c4, 1, 1);
}

extern const char s0906d624[] __asm__("d_0998bebc");
void *create0906d624(const char *, const char *) __asm__("FUN_0906d8a0");
void *getProxy0906d624(const char *name) __asm__("FUN_0906d624");

void *getProxy0906d624(const char *name)
{
    return hbGetProxy(s0906d624, name, create0906d624, 1, 1);
}

extern const char s0906ee14[] __asm__("s_0998c0ac");
void *create0906ee14(const char *, const char *) __asm__("FUN_0906f140");
void *getProxy0906ee14(const char *name) __asm__("FUN_0906ee14");

void *getProxy0906ee14(const char *name)
{
    return hbGetProxy(s0906ee14, name, create0906ee14, 1, 1);
}

extern const char s09070588[] __asm__("s_0998c288");
void *create09070588(const char *, const char *) __asm__("FUN_09070890");
void *getProxy09070588(const char *name) __asm__("FUN_09070588");

void *getProxy09070588(const char *name)
{
    return hbGetProxy(s09070588, name, create09070588, 1, 1);
}

extern const char s09071f0c[] __asm__("s_0998c4b8");
void *create09071f0c(const char *, const char *) __asm__("FUN_09072174");
void *getProxy09071f0c(const char *name) __asm__("FUN_09071f0c");

void *getProxy09071f0c(const char *name)
{
    return hbGetProxy(s09071f0c, name, create09071f0c, 1, 1);
}

extern const char s0908025c[] __asm__("d_0998e6b8");
void *create0908025c(const char *, const char *) __asm__("FUN_0908049c");
void *getProxy0908025c(const char *name) __asm__("FUN_0908025c");

void *getProxy0908025c(const char *name)
{
    return hbGetProxy(s0908025c, name, create0908025c, 1, 1);
}

extern const char s09080c34[] __asm__("d_0998e788");
void *create09080c34(const char *, const char *) __asm__("FUN_09080d54");
void *getProxy09080c34(const char *name) __asm__("FUN_09080c34");

void *getProxy09080c34(const char *name)
{
    return hbGetProxy(s09080c34, name, create09080c34, 1, 1);
}

extern const char s09081c18[] __asm__("d_0998e910");
void *create09081c18(const char *, const char *) __asm__("FUN_09082000");
void *getProxy09081c18(const char *name) __asm__("FUN_09081c18");

void *getProxy09081c18(const char *name)
{
    return hbGetProxy(s09081c18, name, create09081c18, 1, 1);
}

extern const char s090826d4[] __asm__("d_0998e9f8");
void *create090826d4(const char *, const char *) __asm__("FUN_090829f4");
void *getProxy090826d4(const char *name) __asm__("FUN_090826d4");

void *getProxy090826d4(const char *name)
{
    return hbGetProxy(s090826d4, name, create090826d4, 1, 1);
}

extern const char s09084f4c[] __asm__("s_0998ec8c");
void *create09084f4c(const char *, const char *) __asm__("FUN_09085384");
void *getProxy09084f4c(const char *name) __asm__("FUN_09084f4c");

void *getProxy09084f4c(const char *name)
{
    return hbGetProxy(s09084f4c, name, create09084f4c, 1, 1);
}

extern const char s09088c0c[] __asm__("d_0998f1e4");
void *create09088c0c(const char *, const char *) __asm__("FUN_09088ddc");
void *getProxy09088c0c(const char *name) __asm__("FUN_09088c0c");

void *getProxy09088c0c(const char *name)
{
    return hbGetProxy(s09088c0c, name, create09088c0c, 0, 1);
}

extern const char s09089ac8[] __asm__("d_0998f334");
void *create09089ac8(const char *, const char *) __asm__("FUN_09089c5c");
void *getProxy09089ac8(const char *name) __asm__("FUN_09089ac8");

void *getProxy09089ac8(const char *name)
{
    return hbGetProxy(s09089ac8, name, create09089ac8, 1, 1);
}

extern const char s0912935c[] __asm__("d_099d1f60");
void *create0912935c(const char *, const char *) __asm__("FUN_09129650");
void *getProxy0912935c(const char *name) __asm__("FUN_0912935c");

void *getProxy0912935c(const char *name)
{
    return hbGetProxy(s0912935c, name, create0912935c, 1, 1);
}

extern const char s0912bc10[] __asm__("s_099d21b4");
void *create0912bc10(const char *, const char *) __asm__("FUN_0912c2b4");
void *getProxy0912bc10(const char *name) __asm__("FUN_0912bc10");

void *getProxy0912bc10(const char *name)
{
    return hbGetProxy(s0912bc10, name, create0912bc10, 1, 1);
}

extern const char s0912bc3c[] __asm__("s_099d21b4");
void *create0912bc3c(const char *, const char *) __asm__("FUN_0912c2b4");
void *getProxy0912bc3c(const char *name) __asm__("FUN_0912bc3c");

void *getProxy0912bc3c(const char *name)
{
    return hbGetProxy(s0912bc3c, name, create0912bc3c, 0, 1);
}

extern const char s0912f398[] __asm__("d_099d2438");
void *create0912f398(const char *, const char *) __asm__("FUN_0912f8d4");
void *getProxy0912f398(const char *name) __asm__("FUN_0912f398");

void *getProxy0912f398(const char *name)
{
    return hbGetProxy(s0912f398, name, create0912f398, 1, 1);
}

extern const char s0912f3c4[] __asm__("d_099d2438");
void *create0912f3c4(const char *, const char *) __asm__("FUN_0912f8d4");
void *getProxy0912f3c4(const char *name) __asm__("FUN_0912f3c4");

void *getProxy0912f3c4(const char *name)
{
    return hbGetProxy(s0912f3c4, name, create0912f3c4, 0, 1);
}

extern const char s09139758[] __asm__("d_099d2de8");
void *create09139758(const char *, const char *) __asm__("FUN_09139c3c");
void *getProxy09139758(const char *name) __asm__("FUN_09139758");

void *getProxy09139758(const char *name)
{
    return hbGetProxy(s09139758, name, create09139758, 1, 1);
}

extern const char s09142b6c[] __asm__("d_099d37e0");
void *create09142b6c(const char *, const char *) __asm__("FUN_09142fb0");
void *getProxy09142b6c(const char *name) __asm__("FUN_09142b6c");

void *getProxy09142b6c(const char *name)
{
    return hbGetProxy(s09142b6c, name, create09142b6c, 1, 1);
}

extern const char s09148138[] __asm__("d_099d3b10");
void *create09148138(const char *, const char *) __asm__("FUN_09148d74");
void *getProxy09148138(const char *name) __asm__("FUN_09148138");

void *getProxy09148138(const char *name)
{
    return hbGetProxy(s09148138, name, create09148138, 1, 1);
}

extern const char s0914ea34[] __asm__("d_099d3e94");
void *create0914ea34(const char *, const char *) __asm__("FUN_0914f1e4");
void *getProxy0914ea34(const char *name) __asm__("FUN_0914ea34");

void *getProxy0914ea34(const char *name)
{
    return hbGetProxy(s0914ea34, name, create0914ea34, 1, 1);
}

extern const char s091525fc[] __asm__("d_099d4138");
void *create091525fc(const char *, const char *) __asm__("FUN_09152b1c");
void *getProxy091525fc(const char *name) __asm__("FUN_091525fc");

void *getProxy091525fc(const char *name)
{
    return hbGetProxy(s091525fc, name, create091525fc, 1, 1);
}

extern const char s09157918[] __asm__("d_099d43ec");
void *create09157918(const char *, const char *) __asm__("FUN_09157fec");
void *getProxy09157918(const char *name) __asm__("FUN_09157918");

void *getProxy09157918(const char *name)
{
    return hbGetProxy(s09157918, name, create09157918, 1, 1);
}

extern const char s0915b234[] __asm__("d_099d463c");
void *create0915b234(const char *, const char *) __asm__("FUN_0915b6dc");
void *getProxy0915b234(const char *name) __asm__("FUN_0915b234");

void *getProxy0915b234(const char *name)
{
    return hbGetProxy(s0915b234, name, create0915b234, 1, 1);
}

extern const char s0915e23c[] __asm__("d_099d489c");
void *create0915e23c(const char *, const char *) __asm__("FUN_0915e734");
void *getProxy0915e23c(const char *name) __asm__("FUN_0915e23c");

void *getProxy0915e23c(const char *name)
{
    return hbGetProxy(s0915e23c, name, create0915e23c, 1, 1);
}

extern const char s0916228c[] __asm__("s_099d4be8");
void *create0916228c(const char *, const char *) __asm__("FUN_09162670");
void *getProxy0916228c(const char *name) __asm__("FUN_0916228c");

void *getProxy0916228c(const char *name)
{
    return hbGetProxy(s0916228c, name, create0916228c, 1, 1);
}

extern const char s09164fe8[] __asm__("d_099d4e30");
void *create09164fe8(const char *, const char *) __asm__("FUN_091654ac");
void *getProxy09164fe8(const char *name) __asm__("FUN_09164fe8");

void *getProxy09164fe8(const char *name)
{
    return hbGetProxy(s09164fe8, name, create09164fe8, 1, 1);
}

extern const char s0916a42c[] __asm__("d_099d52c0");
void *create0916a42c(const char *, const char *) __asm__("FUN_0916abfc");
void *getProxy0916a42c(const char *name) __asm__("FUN_0916a42c");

void *getProxy0916a42c(const char *name)
{
    return hbGetProxy(s0916a42c, name, create0916a42c, 1, 1);
}

extern const char s0916a458[] __asm__("d_099d52c0");
void *create0916a458(const char *, const char *) __asm__("FUN_0916abfc");
void *getProxy0916a458(const char *name) __asm__("FUN_0916a458");

void *getProxy0916a458(const char *name)
{
    return hbGetProxy(s0916a458, name, create0916a458, 0, 1);
}

extern const char s0916eba0[] __asm__("s_099d557c");
void *create0916eba0(const char *, const char *) __asm__("FUN_0916f278");
void *getProxy0916eba0(const char *name) __asm__("FUN_0916eba0");

void *getProxy0916eba0(const char *name)
{
    return hbGetProxy(s0916eba0, name, create0916eba0, 1, 1);
}

extern const char s0916ebcc[] __asm__("s_099d557c");
void *create0916ebcc(const char *, const char *) __asm__("FUN_0916f278");
void *getProxy0916ebcc(const char *name) __asm__("FUN_0916ebcc");

void *getProxy0916ebcc(const char *name)
{
    return hbGetProxy(s0916ebcc, name, create0916ebcc, 0, 1);
}

extern const char s09172044[] __asm__("s_099d5800");
void *create09172044(const char *, const char *) __asm__("FUN_091725b4");
void *getProxy09172044(const char *name) __asm__("FUN_09172044");

void *getProxy09172044(const char *name)
{
    return hbGetProxy(s09172044, name, create09172044, 1, 1);
}

extern const char s09173d68[] __asm__("d_099d5a08");
void *create09173d68(const char *, const char *) __asm__("FUN_09173f34");
void *getProxy09173d68(const char *name) __asm__("FUN_09173d68");

void *getProxy09173d68(const char *name)
{
    return hbGetProxy(s09173d68, name, create09173d68, 1, 1);
}

extern const char s091755a4[] __asm__("d_099d5c20");
void *create091755a4(const char *, const char *) __asm__("FUN_0917571c");
void *getProxy091755a4(const char *name) __asm__("FUN_091755a4");

void *getProxy091755a4(const char *name)
{
    return hbGetProxy(s091755a4, name, create091755a4, 1, 1);
}

extern const char s0917792c[] __asm__("d_099d5e78");
void *create0917792c(const char *, const char *) __asm__("FUN_09177fb4");
void *getProxy0917792c(const char *name) __asm__("FUN_0917792c");

void *getProxy0917792c(const char *name)
{
    return hbGetProxy(s0917792c, name, create0917792c, 1, 1);
}

extern const char s0917b38c[] __asm__("s_099d6324");
void *create0917b38c(const char *, const char *) __asm__("FUN_0917bb08");
void *getProxy0917b38c(const char *name) __asm__("FUN_0917b38c");

void *getProxy0917b38c(const char *name)
{
    return hbGetProxy(s0917b38c, name, create0917b38c, 1, 1);
}

extern const char s0917d09c[] __asm__("d_099d65dc");
void *create0917d09c(const char *, const char *) __asm__("FUN_0917d1a4");
void *getProxy0917d09c(const char *name) __asm__("FUN_0917d09c");

void *getProxy0917d09c(const char *name)
{
    return hbGetProxy(s0917d09c, name, create0917d09c, 1, 1);
}

extern const char s0917e318[] __asm__("s_099d67f8");
void *create0917e318(const char *, const char *) __asm__("FUN_0917ea38");
void *getProxy0917e318(const char *name) __asm__("FUN_0917e318");

void *getProxy0917e318(const char *name)
{
    return hbGetProxy(s0917e318, name, create0917e318, 1, 1);
}

extern const char s0917fd90[] __asm__("d_099d6a44");
void *create0917fd90(const char *, const char *) __asm__("FUN_0917ff08");
void *getProxy0917fd90(const char *name) __asm__("FUN_0917fd90");

void *getProxy0917fd90(const char *name)
{
    return hbGetProxy(s0917fd90, name, create0917fd90, 1, 1);
}

extern const char s0918137c[] __asm__("s_099d6cd0");
void *create0918137c(const char *, const char *) __asm__("FUN_09181664");
void *getProxy0918137c(const char *name) __asm__("FUN_0918137c");

void *getProxy0918137c(const char *name)
{
    return hbGetProxy(s0918137c, name, create0918137c, 1, 1);
}

extern const char s09195020[] __asm__("s_099d7ecc");
void *create09195020(const char *, const char *) __asm__("FUN_091953bc");
void *getProxy09195020(const char *name) __asm__("FUN_09195020");

void *getProxy09195020(const char *name)
{
    return hbGetProxy(s09195020, name, create09195020, 1, 1);
}

extern const char s09197190[] __asm__("d_099d81f0");
void *create09197190(const char *, const char *) __asm__("FUN_09197398");
void *getProxy09197190(const char *name) __asm__("FUN_09197190");

void *getProxy09197190(const char *name)
{
    return hbGetProxy(s09197190, name, create09197190, 1, 1);
}

extern const char s091986d0[] __asm__("d_099d83e0");
void *create091986d0(const char *, const char *) __asm__("FUN_091988c4");
void *getProxy091986d0(const char *name) __asm__("FUN_091986d0");

void *getProxy091986d0(const char *name)
{
    return hbGetProxy(s091986d0, name, create091986d0, 1, 1);
}

extern const char s0919a5c8[] __asm__("d_099d863c");
void *create0919a5c8(const char *, const char *) __asm__("FUN_0919a87c");
void *getProxy0919a5c8(const char *name) __asm__("FUN_0919a5c8");

void *getProxy0919a5c8(const char *name)
{
    return hbGetProxy(s0919a5c8, name, create0919a5c8, 1, 1);
}

extern const char s091a017c[] __asm__("s_099d8cdc");
void *create091a017c(const char *, const char *) __asm__("FUN_091a07d8");
void *getProxy091a017c(const char *name) __asm__("FUN_091a017c");

void *getProxy091a017c(const char *name)
{
    return hbGetProxy(s091a017c, name, create091a017c, 1, 1);
}

extern const char s091a356c[] __asm__("d_099d9018");
void *create091a356c(const char *, const char *) __asm__("FUN_091a3874");
void *getProxy091a356c(const char *name) __asm__("FUN_091a356c");

void *getProxy091a356c(const char *name)
{
    return hbGetProxy(s091a356c, name, create091a356c, 1, 1);
}

extern const char s091a3598[] __asm__("d_099d9018");
void *create091a3598(const char *, const char *) __asm__("FUN_091a3874");
void *getProxy091a3598(const char *name) __asm__("FUN_091a3598");

void *getProxy091a3598(const char *name)
{
    return hbGetProxy(s091a3598, name, create091a3598, 0, 1);
}

extern const char s091a4e34[] __asm__("d_099d9254");
void *create091a4e34(const char *, const char *) __asm__("FUN_091a502c");
void *getProxy091a4e34(const char *name) __asm__("FUN_091a4e34");

void *getProxy091a4e34(const char *name)
{
    return hbGetProxy(s091a4e34, name, create091a4e34, 1, 1);
}

extern const char s091ace38[] __asm__("d_099d9870");
void *create091ace38(const char *, const char *) __asm__("FUN_091adb64");
void *getProxy091ace38(const char *name) __asm__("FUN_091ace38");

void *getProxy091ace38(const char *name)
{
    return hbGetProxy(s091ace38, name, create091ace38, 1, 1);
}

extern const char s091b0218[] __asm__("d_099d9b00");
void *create091b0218(const char *, const char *) __asm__("FUN_091b0568");
void *getProxy091b0218(const char *name) __asm__("FUN_091b0218");

void *getProxy091b0218(const char *name)
{
    return hbGetProxy(s091b0218, name, create091b0218, 1, 1);
}

extern const char s091b8d60[] __asm__("d_099da2e4");
void *create091b8d60(const char *, const char *) __asm__("FUN_091b9160");
void *getProxy091b8d60(const char *name) __asm__("FUN_091b8d60");

void *getProxy091b8d60(const char *name)
{
    return hbGetProxy(s091b8d60, name, create091b8d60, 1, 1);
}

extern const char s091b8d8c[] __asm__("d_099da2e4");
void *create091b8d8c(const char *, const char *) __asm__("FUN_091b9160");
void *getProxy091b8d8c(const char *name) __asm__("FUN_091b8d8c");

void *getProxy091b8d8c(const char *name)
{
    return hbGetProxy(s091b8d8c, name, create091b8d8c, 0, 1);
}

extern const char s091baba8[] __asm__("d_099da4c4");
void *create091baba8(const char *, const char *) __asm__("FUN_091baec8");
void *getProxy091baba8(const char *name) __asm__("FUN_091baba8");

void *getProxy091baba8(const char *name)
{
    return hbGetProxy(s091baba8, name, create091baba8, 1, 1);
}

extern const char s091babd4[] __asm__("d_099da4c4");
void *create091babd4(const char *, const char *) __asm__("FUN_091baec8");
void *getProxy091babd4(const char *name) __asm__("FUN_091babd4");

void *getProxy091babd4(const char *name)
{
    return hbGetProxy(s091babd4, name, create091babd4, 0, 1);
}

extern const char s091bdb00[] __asm__("d_099da798");
void *create091bdb00(const char *, const char *) __asm__("FUN_091bdd64");
void *getProxy091bdb00(const char *name) __asm__("FUN_091bdb00");

void *getProxy091bdb00(const char *name)
{
    return hbGetProxy(s091bdb00, name, create091bdb00, 1, 1);
}

extern const char s091bdb2c[] __asm__("d_099da798");
void *create091bdb2c(const char *, const char *) __asm__("FUN_091bdd64");
void *getProxy091bdb2c(const char *name) __asm__("FUN_091bdb2c");

void *getProxy091bdb2c(const char *name)
{
    return hbGetProxy(s091bdb2c, name, create091bdb2c, 0, 1);
}

extern const char s091c4770[] __asm__("d_099dacb4");
void *create091c4770(const char *, const char *) __asm__("FUN_091c4ccc");
void *getProxy091c4770(const char *name) __asm__("FUN_091c4770");

void *getProxy091c4770(const char *name)
{
    return hbGetProxy(s091c4770, name, create091c4770, 1, 1);
}

extern const char s091c9884[] __asm__("d_099db320");
void *create091c9884(const char *, const char *) __asm__("FUN_091c999c");
void *getProxy091c9884(const char *name) __asm__("FUN_091c9884");

void *getProxy091c9884(const char *name)
{
    return hbGetProxy(s091c9884, name, create091c9884, 1, 1);
}

extern const char s091d2c34[] __asm__("d_099dbf9c");
void *create091d2c34(const char *, const char *) __asm__("FUN_091d2df4");
void *getProxy091d2c34(const char *name) __asm__("FUN_091d2c34");

void *getProxy091d2c34(const char *name)
{
    return hbGetProxy(s091d2c34, name, create091d2c34, 1, 1);
}

extern const char s093bca1c[] __asm__("d_09a26a34");
void *create093bca1c(const char *, const char *) __asm__("FUN_093bcb24");
void *getProxy093bca1c(const char *name) __asm__("FUN_093bca1c");

void *getProxy093bca1c(const char *name)
{
    return hbGetProxy(s093bca1c, name, create093bca1c, 1, 1);
}

