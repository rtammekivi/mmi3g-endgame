#ifndef AOI_PRIVATE_H
#define AOI_PRIVATE_H

#include <stdarg.h>
#include <aoi/aoi.h>

extern "C" {
typedef void AoLogger_t(int32_t level, const char *fmt, va_list ap);
void AoLog(int32_t level, const char *fmt, ...);
void AoLogv(int32_t level, const char *fmt, va_list ap);
AoLogger_t *AoSetLogger(AoLogger_t *logger);
void *AoFindMetadataParser(const char *name, int32_t *ctx);
int32_t AoHoldAll(void);
int32_t AoReleaseAll(void);
const AOResource_t *AoGetResources(const AOICtrl_t *ctrl, void *ctx);
int32_t AoSetResource(const AOICtrl_t *ctrl, void *ctx, const char *resource, const void *data);
}

typedef struct {
    int32_t (*Rate)(const char *name);
} AOMetadataParser;

#endif
