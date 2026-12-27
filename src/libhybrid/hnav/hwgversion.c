#include <stdio.h>
#include <string.h>
#include "hwgplatform.h"

extern void hgLogInfo(int level, const char *msg);

void HWGPlatform_checkLibraryVersion(void *ctx, HGJString *s)
{
    const char *v = "20080626";
    char *j;

    printf("Audi-2D library version: %s\n", v);
    if (strcmp(v, "IGNORE") == 0) {
        hgLogInfo(0, "Ignoring version information");
        return;
    }
    if ((s == 0) | (v == 0)) {
        hgLogInfo(0, "No version info, assuming development build");
        return;
    }
    j = hgjStringUTFDefault(s);
    if (j == 0) {
        hgOutOfMemory(ctx);
        return;
    }
    if (strcmp(v, j) != 0)
        hgError(ctx, 6, "Java and native library version mismatch");
    hgjStringRelease(s);
}
