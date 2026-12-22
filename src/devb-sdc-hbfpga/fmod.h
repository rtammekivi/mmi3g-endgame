#ifndef FMOD_H
#define FMOD_H

#include <stdint.h>

typedef struct {
    uint8_t b[8];
    int status;
    const char *note;
    uint32_t id;
} fmod_version_t;

extern const fmod_version_t fmod_KNOWN_VERSIONS[];

int _fmod_read_version(volatile uint32_t *reg, fmod_version_t *v);
const fmod_version_t *_fmod_find_version(const fmod_version_t *v, const fmod_version_t *known);
const fmod_version_t *fmod_check(volatile uint32_t *reg, const fmod_version_t *known, const char *env, char *buf,
                                 int size);

#endif
