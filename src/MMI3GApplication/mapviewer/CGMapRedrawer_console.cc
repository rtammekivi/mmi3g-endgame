/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
class CParameterInfo;
class CRequestInfo;

void getArgInt(const CRequestInfo *request, const CParameterInfo *parameter, int *value) __asm__("FUN_0807c07c");

extern const CRequestInfo redrawRequest __asm__("d_09d88eac");
extern const CParameterInfo redrawEnabled __asm__("d_09d88e9c");
extern int isRedrawEnabled __asm__("d_09a5f2e4");

int setRedrawEnabled() __asm__("FUN_092a03a4");

int setRedrawEnabled()
{
    int value = 0;
    getArgInt(&redrawRequest, &redrawEnabled, &value);
    isRedrawEnabled = value != 0;
    return 0;
}
