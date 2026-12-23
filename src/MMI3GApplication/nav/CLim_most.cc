/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strcpy=0x08048cd0 strlen=0x0804cc08 */
#pragma interface
#include "CLim.h"

extern "C" char *strcpy(char *target, const char *source);
extern "C" unsigned strlen(const char *text);

extern const char s_viaLwt[] __asm__("s_0991bb90");
extern const char s_viaMost[] __asm__("s_0991bbb0");

struct SLimMostJob {
    int m_0[3];
    int m_type;
};

extern char limMode[] __asm__("d_09a5c12c");
extern int isMostRoutingEnabled __asm__("d_09a5c128");

const char *limCommand(const char *text) __asm__("FUN_08efb9ac");
int isMostRequest(int type) __asm__("FUN_08efba60");
void setMostResult(SLimMostJob *job) __asm__("FUN_08efbb20");

static inline int isLetter(char letter, char capital, char small)
{
    return letter == capital || letter == small;
}

const char *limCommand(const char *text)
{
    if (text && strlen(text) == 4 && isLetter(text[0], 'L', 'l') && isLetter(text[1], 'M', 'm') && isLetter(text[2], 'A', 'a')) {
        if (isLetter(text[3], 'A', 'a')) {
            strcpy(limMode, s_viaLwt);
            isMostRoutingEnabled = 1;
        } else if (isLetter(text[3], 'D', 'd')) {
            strcpy(limMode, s_viaMost);
            isMostRoutingEnabled = 0;
        }
    }
    return limMode;
}

int isMostRequest(int type)
{
    int result = 0;
    switch (type) {
    case 32:
    case 35:
    case 39:
    case 43:
    case 46:
    case 49:
    case 54:
    case 57:
    case 129:
    case 131:
    case 135:
    case 4901:
    case 4903:
    case 4906:
    case 4908:
    case 5550:
        result = 1;
        break;
    }
    return result;
}

void setMostResult(SLimMostJob *job)
{
    switch (job->m_type) {
    case 31:
        job->m_type = 33;
        break;
    case 38:
        job->m_type = 41;
        break;
    case 45:
        job->m_type = 47;
        break;
    case 48:
        job->m_type = 50;
        break;
    case 34:
        job->m_type = 36;
        break;
    case 56:
        job->m_type = 58;
        break;
    case 42:
        job->m_type = 44;
        break;
    case 128:
        job->m_type = 130;
        break;
    case 131:
        job->m_type = 132;
        break;
    case 53:
        job->m_type = 55;
        break;
    case 4901:
        job->m_type = 4902;
        break;
    case 4906:
        job->m_type = 4907;
        break;
    case 4908:
        job->m_type = 4909;
        break;
    case 4903:
        job->m_type = 4904;
        break;
    }
}
