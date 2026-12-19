/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN3StrC1EPKc=0x08078040 _ZN3StrD1Ev=0x08077774 */
struct Str {
    Str(const char *s);
    ~Str();
    int m;
};
extern const char sA086d4e2c[] __asm__("s_095cae68");
extern const char sB086d4e2c[] __asm__("s_095cae8c");
struct T086d4e2c {
    char pad[508];
    int m508;
    Str name() __asm__("FUN_086d4e2c");
};
Str T086d4e2c::name()
{
    return Str(m508 ? sA086d4e2c : sB086d4e2c);
}

extern const char sA086d5144[] __asm__("s_095caeb0");
extern const char sB086d5144[] __asm__("s_095caed4");
struct T086d5144 {
    char pad[508];
    int m508;
    Str name() __asm__("FUN_086d5144");
};
Str T086d5144::name()
{
    return Str(m508 ? sA086d5144 : sB086d5144);
}
