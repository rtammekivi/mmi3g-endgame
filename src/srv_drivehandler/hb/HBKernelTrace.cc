/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fstrict-aliasing -fno-rerun-cse-after-loop */

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" unsigned strlen(const char *text);
extern "C" unsigned __stackavail();
#define alloca(size) ((((size) + 3) & ~3) < __stackavail() ? __builtin_alloca(size) : 0)
int TraceEvent(int code, ...) __asm__("FUN_080430dc");
int hbLastError() __asm__("FUN_08058394");
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_08055810");
unsigned hbAlignedSize(unsigned size) __asm__("FUN_08056114");

extern const char kernelTraceFile[] __asm__("s_0807747c");
extern const char notAligned[] __asm__("s_08077494");
extern const char traceFailed[] __asm__("s_080774b8");
extern const char dataFormat[] __asm__("s_080774d8");
extern int traceEnabled __asm__("d_0807fa98");

void hbTraceEvent(int id, const void *data, unsigned size) __asm__("FUN_080561bc");
void hbTraceEvent(int id, const void *data, unsigned size)
{
    if (traceEnabled) {
        if (((data != 0) & (size != 0)) != 0) {
            unsigned words = size / 4;
            if (size != words * 4)
                hbCheckFailed(91, kernelTraceFile, notAligned);
            else if (TraceEvent(0x4000001f, id, data, words) != -1 || hbLastError() == 48)
                return;
            hbCheckFailed(97, kernelTraceFile, traceFailed);
        }
    }
}

void hbTraceDataFormat(int a, int b, int c) __asm__("FUN_08056248");
void hbTraceDataFormat(int a, int b, int c)
{
    if (traceEnabled) {
        char label[20];
        memcpy(label, dataFormat, sizeof(label));
        unsigned length = strlen(label) + 1;
        if (length != sizeof(label))
            hbAssertFailed(112, kernelTraceFile);
        unsigned size = hbAlignedSize(44);
        char *next = size ? (char *)alloca(size) : 0;
        char *data = next;
        if (next) {
            memcpy(next, label, length);
            next += sizeof(label);
            *(int *)next = 2;
            next += 4;
            *(int *)next = 0;
            next += 4;
            *(int *)next = 0;
            next += 4;
            *(int *)next = a;
            next += 4;
            *(int *)next = b;
            next += 4;
            *(int *)next = c;
            hbTraceEvent(0, data, size);
        }
    }
}

void hbTraceMessage(int a, int b, int high, int low) __asm__("FUN_08056328");
void hbTraceMessage(int a, int b, int high, int low)
{
    if (traceEnabled) {
        unsigned size = hbAlignedSize(12);
        int *data = size ? (int *)alloca(size) : 0;
        if (data) {
            data[0] = a;
            data[1] = b;
            data[2] = (unsigned short)low | high << 16;
            hbTraceEvent(1, data, size);
        }
    }
}
