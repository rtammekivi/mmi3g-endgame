/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileTelCallHandler[] __asm__("s_095090ac");
extern const char sourceFileTelGeneralHandler[] __asm__("s_0950b00c");
extern const char sourceFileTelephonyClientBaseImpl[] __asm__("s_096ff720");
extern const char sourceFileTelDevSMSApi[] __asm__("s_0952d388");
extern const char sourceFileTelDevDeviceDataApi[] __asm__("s_09538ea4");

void copyCall1(int *dst, const int *src, int n) __asm__("FUN_08412260");
void copyCall2(int *dst, const int *src, int n) __asm__("FUN_0841238c");
void copyCall3(int *dst, const int *src, int n) __asm__("FUN_08412b98");
void copyGeneral(int *dst, const int *src, int n) __asm__("FUN_08415308");
void copyClientBase(int *dst, const int *src, int n) __asm__("FUN_0899067c");
void copySMS1(int *dst, const int *src, int n) __asm__("FUN_084a37c8");
void copySMS2(int *dst, const int *src, int n) __asm__("FUN_084a3d14");
void copySMS3(int *dst, const int *src, int n) __asm__("FUN_084a4150");
void copyData1(int *dst, const int *src, int n) __asm__("FUN_084bf740");
void copyData2(int *dst, const int *src, int n) __asm__("FUN_084bfc8c");
void copyData3(int *dst, const int *src, int n) __asm__("FUN_084bff50");

void copySMS1(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelDevSMSApi);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copySMS2(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelDevSMSApi);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copySMS3(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelDevSMSApi);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copyData1(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelDevDeviceDataApi);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copyData2(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelDevDeviceDataApi);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copyData3(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelDevDeviceDataApi);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copyCall1(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelCallHandler);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copyCall2(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelCallHandler);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copyCall3(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelCallHandler);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copyGeneral(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelGeneralHandler);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copyClientBase(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelephonyClientBaseImpl);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
