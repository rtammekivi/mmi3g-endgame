/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: _ZnwjRKSt9nothrow_t=0x08045d08 _ZdlPvRKSt9nothrow_t=0x08045c9c _ZSt7nothrow=0x083806d0 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new(unsigned int n, const std::nothrow_t &) throw();
void operator delete(void *p, const std::nothrow_t &) throw();

struct INvTransportParserOwner;

struct CNvTransportParserBase {
    int vt;
};

struct INvTransportParser {
    int vt;
};

struct CNvTransportParser : CNvTransportParserBase, INvTransportParser {
    CNvTransportParser(INvTransportParserOwner *o);
    char d[0xf0 - 8];
};

__asm__(".set _ZN18CNvTransportParserC1EP23INvTransportParserOwner, FUN_081a7220");

INvTransportParser *nv_ts_parser_new(INvTransportParserOwner *o) __asm__("FUN_081137a0");

INvTransportParser *nv_ts_parser_new(INvTransportParserOwner *o)
{
    return new (std::nothrow) CNvTransportParser(o);
}
