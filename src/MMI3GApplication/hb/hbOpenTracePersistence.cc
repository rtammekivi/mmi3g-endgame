/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 _ZN17CInterfaceVersionC1Ettt=0x08084d2c _ZN17CInterfaceVersionD1Ev=0x08084da2 stat=0x0804c55c fopen=0x0804b778 fclose=0x0804b98c fscanf=0x0804976c __get_errno_ptr=0x0804acc0 */
#include "CHBString.h"
#include "CHBTrace.h"

struct FILE;

class CInterfaceVersion {
public:
    CInterfaceVersion(unsigned short major, unsigned short minor, unsigned short patch);
    ~CInterfaceVersion();
    int isCompatible(const CInterfaceVersion &required) const __asm__("FUN_0807a182");

    unsigned short major() const { return m_major; }

    unsigned short minor() const { return m_minor; }

    unsigned short patch() const { return m_patch; }

private:
    unsigned short m_major;
    unsigned short m_minor;
    unsigned short m_patch;
};

struct stat {
    int m_data[18];
};

extern "C" int stat(const char *path, struct stat *info);
extern "C" FILE *fopen(const char *path, const char *mode);
extern "C" int fclose(FILE *file);
extern "C" int fscanf(FILE *file, const char *format, ...);
extern "C" int *__get_errno_ptr();

enum { EINTR = 4 };

void hbAssertFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const CHBTraceInfo s_tracePersistence __asm__("d_09a6b8e0");
extern const CInterfaceVersion s_persistenceVersion __asm__("d_09a6b8cc");
extern const char managerFile[] __asm__("s_093d7c00");
extern const char textRead[] __asm__("s_093d7c1c");
extern const char textNotOpened[] __asm__("s_093d7c20");
extern const char textVersionFormat[] __asm__("s_093d7c60");
extern const char textWrongVersion[] __asm__("s_093d7c80");
extern const char textNoVersion[] __asm__("s_093d7ce8");
extern const char textMissing[] __asm__("s_093d7d34");

FILE *hbOpenTracePersistence(const char *path) __asm__("FUN_08094fc4");

FILE *hbOpenTracePersistence(const char *path)
{
    CHBTrace trace(&s_tracePersistence);
    FILE *file = 0;
    struct stat info;
    if (stat(path, &info) == 0) {
        int error;
        do {
            file = fopen(path, textRead);
            error = file ? 0 : *__get_errno_ptr();
        } while (error == EINTR);
        if (file || (hbAssertFailed(422, managerFile, CHBFormatString(textNotOpened, path).c_str()), false)) {
            int isValid = 1;
            int major = 0;
            int minor = 0;
            int patch = 0;
            if (fscanf(file, textVersionFormat, &major, &minor, &patch) == 3) {
                CInterfaceVersion version(major, minor, patch);
                if (!s_persistenceVersion.isCompatible(version)) {
                    isValid = 0;
                    trace.error(textWrongVersion, path, major, minor, patch, s_persistenceVersion.major(),
                                s_persistenceVersion.minor(), s_persistenceVersion.patch());
                }
            } else {
                trace.error(textNoVersion, path);
                isValid = 0;
            }
            if (!isValid) {
                fclose(file);
                file = 0;
            }
        }
    } else {
        trace.warning(textMissing, path);
    }
    return file;
}
