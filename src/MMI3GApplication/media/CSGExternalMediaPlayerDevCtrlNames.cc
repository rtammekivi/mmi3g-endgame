/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern const char n9940040[] __asm__("s_09940040");
extern const char n9940058[] __asm__("s_09940058");
extern const char n9940070[] __asm__("s_09940070");
extern const char n9940088[] __asm__("s_09940088");
extern const char n99400a0[] __asm__("s_099400a0");
extern const char n99400bc[] __asm__("s_099400bc");
extern const char n99400d8[] __asm__("s_099400d8");
extern const char n99400f4[] __asm__("s_099400f4");
extern const char n9940110[] __asm__("s_09940110");
extern const char n9940134[] __asm__("s_09940134");
extern const char n9940158[] __asm__("s_09940158");
extern const char n9940178[] __asm__("s_09940178");
extern const char n994019c[] __asm__("s_0994019c");
extern const char n99401bc[] __asm__("s_099401bc");
extern const char n99401e0[] __asm__("s_099401e0");
extern const char n9940204[] __asm__("s_09940204");
extern const char n994022c[] __asm__("s_0994022c");
extern const char n9940250[] __asm__("s_09940250");
extern const char n9940270[] __asm__("s_09940270");
extern const char n9940294[] __asm__("s_09940294");
extern const char n99402b0[] __asm__("s_099402b0");
extern const char n99402cc[] __asm__("s_099402cc");
extern const char n99402e8[] __asm__("s_099402e8");
extern const char n9940304[] __asm__("s_09940304");
extern const char n9940320[] __asm__("s_09940320");
extern const char n994033c[] __asm__("s_0994033c");
extern const char n994035c[] __asm__("s_0994035c");
extern const char n9940380[] __asm__("s_09940380");
extern const char n99403a0[] __asm__("s_099403a0");
extern const char n99403c0[] __asm__("s_099403c0");
extern const char n99403e4[] __asm__("s_099403e4");
extern const char n9940408[] __asm__("s_09940408");
extern const char n9940428[] __asm__("s_09940428");
extern const char n994044c[] __asm__("s_0994044c");
extern const char n9940470[] __asm__("s_09940470");
extern const char n9940490[] __asm__("s_09940490");
extern const char n99404b4[] __asm__("s_099404b4");
extern const char n99404d8[] __asm__("s_099404d8");
extern const char n99404f0[] __asm__("s_099404f0");
extern const char n9940508[] __asm__("s_09940508");
extern const char n9940524[] __asm__("s_09940524");

class CSGExternalMediaPlayerDevCtrl {
public:
    const char *eventName(int id) __asm__("FUN_08f90010");
};

const char *CSGExternalMediaPlayerDevCtrl::eventName(int id)
{
    const char *name;
    if (id == 0x500)
        name = n9940040;
    else if (id == 0x501)
        name = n9940058;
    else if (id == 0x502)
        name = n9940070;
    else if (id == 0x503)
        name = n9940088;
    else if (id == 0x504)
        name = n99400a0;
    else if (id == 0x505)
        name = n99400bc;
    else if (id == 0x506)
        name = n99400d8;
    else if (id == 0x507)
        name = n99400f4;
    else if (id == 0x80080508)
        name = n9940110;
    else if (id == 0x80080509)
        name = n9940134;
    else if (id == 0x8004050a)
        name = n9940158;
    else if (id == 0x4084050d)
        name = n9940178;
    else if (id == 0x4004050e)
        name = n994019c;
    else if (id == 0x4008050f)
        name = n99401bc;
    else if (id == 0x40080510)
        name = n99401e0;
    else if (id == 0x40040511)
        name = n9940204;
    else if (id == 0x40040512)
        name = n994022c;
    else if (id == 0xc2640513)
        name = n9940250;
    else if (id == 0xc2680514)
        name = n9940270;
    else if (id == 0xc0080515)
        name = n9940294;
    else if (id == 0xc2680528)
        name = n99402b0;
    else if (id == 0xc2680516)
        name = n99402cc;
    else if (id == 0xc2680517)
        name = n99402e8;
    else if (id == 0xc2680518)
        name = n9940304;
    else if (id == 0xc2680519)
        name = n9940320;
    else if (id == 0xc268051a)
        name = n994033c;
    else if (id == 0xc038051b)
        name = n994035c;
    else if (id == 0xc268051c)
        name = n9940380;
    else if (id == 0xc268051d)
        name = n99403a0;
    else if (id == 0x4004051e)
        name = n99403c0;
    else if (id == 0x4004051f)
        name = n99403e4;
    else if (id == 0x40040520)
        name = n9940408;
    else if (id == 0x40040521)
        name = n9940428;
    else if (id == 0x80040522)
        name = n994044c;
    else if (id == 0x80040523)
        name = n9940470;
    else if (id == 0x80040524)
        name = n9940490;
    else if (id == 0x40040525)
        name = n99404b4;
    else if (id == 0x526)
        name = n99404d8;
    else if (id == 0x527)
        name = n99404f0;
    else if (id == 0x5ff)
        name = n9940508;
    else
        name = n9940524;
    return name;
}
