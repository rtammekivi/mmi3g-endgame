/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ModemEnum {
    int value;
    const char *name;
};

int ModemEnum_FromString(const char *s, int *value, const struct ModemEnum *t) __asm__("FUN_08166534");
int ModemEnum_ToString(int value, const char **s, const struct ModemEnum *t) __asm__("FUN_08166594");
int Modem_ResultToString(int result, const char **str) __asm__("FUN_081665d0");
int Modem_TypeFromString(const char *s, int *value) __asm__("FUN_081665ec");
int Modem_DataModeFromString(const char *s, int *value) __asm__("FUN_08166608");
int Modem_LineFromString(const char *s, int *value) __asm__("FUN_08166624");

extern const struct ModemEnum modemLineTab[] __asm__("d_08353fe1+3");
extern const struct ModemEnum modemDataModeTab[] __asm__("d_08353fe1+27");
extern const struct ModemEnum modemTypeTab[] __asm__("d_08353fe1+51");
extern const struct ModemEnum modemResultTab[] __asm__("d_08353fe1+75");

int Modem_ResultToString(int result, const char **str)
{
    return ModemEnum_ToString(result, str, modemResultTab);
}

int Modem_TypeFromString(const char *s, int *value)
{
    return ModemEnum_FromString(s, value, modemTypeTab);
}

int Modem_DataModeFromString(const char *s, int *value)
{
    return ModemEnum_FromString(s, value, modemDataModeTab);
}

int Modem_LineFromString(const char *s, int *value)
{
    return ModemEnum_FromString(s, value, modemLineTab);
}
