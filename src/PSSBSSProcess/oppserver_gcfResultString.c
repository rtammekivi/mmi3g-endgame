/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const char s_ok[] __asm__("s_0837a790");
extern const char s_default[] __asm__("s_0837a7a4");
extern const char s_inv_param[] __asm__("s_0837a7c0");
extern const char s_forbidden[] __asm__("s_0837a7e0");
extern const char s_service_not_found[] __asm__("s_0837a800");
extern const char s_bad_request[] __asm__("s_0837a828");
extern const char s_service_unavailable[] __asm__("s_0837a848");
extern const char s_database_locked[] __asm__("s_0837a870");
extern const char s_unauthorized[] __asm__("s_0837a894");
extern const char s_not_found[] __asm__("s_0837a8b8");
extern const char s_not_acceptable[] __asm__("s_0837a8d8");
extern const char s_precondition_failed[] __asm__("s_0837a8fc");
extern const char s_not_implemented[] __asm__("s_0837a924");
extern const char s_link_disconnected[] __asm__("s_0837a948");

const char *oppserver_gcfResultString(unsigned result) __asm__("FUN_081c76cc");

const char *oppserver_gcfResultString(unsigned result)
{
    switch (result) {
    case 0: return s_ok;
    case 1: return s_default;
    case 2: return s_inv_param;
    case 3: return s_forbidden;
    case 4: return s_service_not_found;
    case 5: return s_bad_request;
    case 6: return s_service_unavailable;
    case 7: return s_database_locked;
    case 8: return s_unauthorized;
    case 9: return s_not_found;
    case 10: return s_not_acceptable;
    case 11: return s_precondition_failed;
    case 12: return s_not_implemented;
    case 13: return s_link_disconnected;
    }
    return 0;
}
