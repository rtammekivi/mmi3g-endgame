/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

struct SmsEvent {
    char m_0[20];
    int m_type;
};

extern const char fileA[] __asm__("s_096f1944");
extern const char msgA[] __asm__("s_096f1ad4");
extern const char fileB[] __asm__("s_096f1ecc");
extern const char msgB[] __asm__("s_096f2184");

class SmsFSMA {
public:
    void dispatch(const SmsEvent &ev) __asm__("FUN_089734e0");
    void t0(const SmsEvent &ev) __asm__("FUN_08973334");
    void t1(const SmsEvent &ev) __asm__("FUN_08973214");
};

class SmsFSMB {
public:
    void dispatch(const SmsEvent &ev) __asm__("FUN_0897553c");
    void t0(const SmsEvent &ev) __asm__("FUN_08975354");
    void t1(const SmsEvent &ev) __asm__("FUN_089751ec");
    void t2(const SmsEvent &ev) __asm__("FUN_089746a8");
    void t3(const SmsEvent &ev) __asm__("FUN_0897457c");
    void t4(const SmsEvent &ev) __asm__("FUN_08974450");
    void t5(const SmsEvent &ev) __asm__("FUN_08974324");
    void t6(const SmsEvent &ev) __asm__("FUN_08975084");
};

void SmsFSMA::dispatch(const SmsEvent &ev)
{
    switch (ev.m_type) {
    case 0:
        t0(ev);
        break;
    case 1:
        t1(ev);
        break;
    default:
        hbErrorMsg(637, fileA, msgA);
        break;
    }
}

void SmsFSMB::dispatch(const SmsEvent &ev)
{
    switch (ev.m_type) {
    case 0:
        t0(ev);
        break;
    case 1:
        t1(ev);
        break;
    case 2:
        t2(ev);
        break;
    case 3:
        t3(ev);
        break;
    case 4:
        t4(ev);
        break;
    case 5:
        t5(ev);
        break;
    case 6:
        t6(ev);
        break;
    default:
        hbErrorMsg(1625, fileB, msgB);
        break;
    }
}

extern const char fileC[] __asm__("s_096f2930");
extern const char msgC[] __asm__("s_096f2efc");
class SmsFSMC {
public:
    void dispatch(const SmsEvent &ev) __asm__("FUN_08979e18");
    void t0(const SmsEvent &ev) __asm__("FUN_08978670");
    void t1(const SmsEvent &ev) __asm__("FUN_08976924");
    void t2(const SmsEvent &ev) __asm__("FUN_08978544");
    void t3(const SmsEvent &ev) __asm__("FUN_08978418");
    void t4(const SmsEvent &ev) __asm__("FUN_089782d0");
    void t5(const SmsEvent &ev) __asm__("FUN_08979c9c");
    void t6(const SmsEvent &ev) __asm__("FUN_089781a4");
    void t7(const SmsEvent &ev) __asm__("FUN_08977fe4");
    void t8(const SmsEvent &ev) __asm__("FUN_08977eb8");
    void t9(const SmsEvent &ev) __asm__("FUN_08979550");
    void t10(const SmsEvent &ev) __asm__("FUN_08977d8c");
    void t11(const SmsEvent &ev) __asm__("FUN_08977c60");
    void t12(const SmsEvent &ev) __asm__("FUN_08977b34");
    void t13(const SmsEvent &ev) __asm__("FUN_08977a08");
    void t14(const SmsEvent &ev) __asm__("FUN_089778dc");
    void t15(const SmsEvent &ev) __asm__("FUN_089777b0");
    void t16(const SmsEvent &ev) __asm__("FUN_08977684");
    void t17(const SmsEvent &ev) __asm__("FUN_08977558");
    void t18(const SmsEvent &ev) __asm__("FUN_0897742c");
    void t19(const SmsEvent &ev) __asm__("FUN_08977300");
    void t20(const SmsEvent &ev) __asm__("FUN_089771d4");
    void t21(const SmsEvent &ev) __asm__("FUN_089770a8");
};

void SmsFSMC::dispatch(const SmsEvent &ev)
{
    switch (ev.m_type) {
    case 0:
        t0(ev);
        break;
    case 1:
        t1(ev);
        break;
    case 2:
        t2(ev);
        break;
    case 3:
        t3(ev);
        break;
    case 4:
        t4(ev);
        break;
    case 5:
        t5(ev);
        break;
    case 6:
        t6(ev);
        break;
    case 7:
        t7(ev);
        break;
    case 8:
        t8(ev);
        break;
    case 9:
        t9(ev);
        break;
    case 10:
        t10(ev);
        break;
    case 11:
        t11(ev);
        break;
    case 12:
        t12(ev);
        break;
    case 13:
        t13(ev);
        break;
    case 14:
        t14(ev);
        break;
    case 15:
        t15(ev);
        break;
    case 16:
        t16(ev);
        break;
    case 17:
        t17(ev);
        break;
    case 18:
        t18(ev);
        break;
    case 19:
        t19(ev);
        break;
    case 20:
        t20(ev);
        break;
    case 21:
        t21(ev);
        break;
    default:
        hbErrorMsg(2677, fileC, msgC);
        break;
    }
}
