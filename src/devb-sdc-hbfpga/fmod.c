#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "pcidma_priv.h"
#include "fmod.h"

int _fmod_read_version(volatile uint32_t *reg, fmod_version_t *v)
{
    int i;

    for (i = 0; i < 8; i++) {
        *reg = i;
        v->b[i] = *reg;
    }
    v->id = (v->b[4] << 16) | (v->b[5] << 8) | v->b[6];
    return v->b[6] != 0 && v->b[6] != 0xff ? 0 : ESRCH;
}

const fmod_version_t *_fmod_find_version(const fmod_version_t *v, const fmod_version_t *known)
{
    const fmod_version_t *best = NULL;

    for (; known->b[6] != 0; known++) {
        if (known->b[0] != v->b[0])
            continue;
        if (known->b[2] == v->b[2] &&
            (*(const uint32_t *)&known->b[4] & 0xffffff) == (*(const uint32_t *)&v->b[4] & 0xffffff))
            return known;
        if (known->b[6] == 0xff && known->b[1] == v->b[1] && known->b[2] <= v->b[2])
            best = known;
    }
    return best;
}

const fmod_version_t *fmod_check(volatile uint32_t *reg, const fmod_version_t *known, const char *env, char *buf,
                                 int size)
{
    fmod_version_t v;
    char text[80];
    char rev[20];
    const fmod_version_t *k;
    const char *kind;
    const char *s;

    if (buf == NULL) {
        buf = text;
        size = sizeof(text);
    }
    if (_fmod_read_version(reg, &v) != 0) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] could not determine FPGA module version");
        return NULL;
    }
    if (v.b[1] != 0)
        snprintf(rev, sizeof(rev), "V%d.%d(%d)", v.b[1], v.b[2], v.b[3]);
    else
        snprintf(rev, sizeof(rev), "rev.%02x", v.b[2]);
    snprintf(buf, size, "%02X%02X%02X [mod.%02X %s]", v.b[4], v.b[5], v.b[6], v.b[0], rev);
    PCIDMA_LOG(_SLOG_INFO, "[pcidma] FPGA module version %s", buf);
    k = _fmod_find_version(&v, known);
    if (k == NULL || k->status != 0) {
        if (k != NULL) {
            if (k->status < 0)
                kind = "Unsupported";
            else if (k->b[6] == 0xff)
                kind = "Unknown";
            else
                kind = "Deprecated";
        } else
            kind = "Unknown or incompatible";
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] *** %s FPGA module version %s", kind, buf);
        if (k != NULL && k->note != NULL)
            PCIDMA_LOG(_SLOG_INFO, "[pcidma] %s", k->note);
        if (k != NULL && k->status > 0 && k->b[6] == 0xff)
            PCIDMA_LOG(_SLOG_ERROR, "[pcidma] *** continuing: V%d.%d (or later) accepted", k->b[1], k->b[2]);
        if (k != NULL && k->status >= 0)
            return k;
        if (env != NULL && (s = getenv(env)) != NULL && strtoul(s, NULL, 16) == v.id) {
            PCIDMA_LOG(_SLOG_ERROR, "[pcidma] *** continuing anyway (developer/test option)");
            if (k == NULL) {
                for (k = known; k->b[6] != 0; k++)
                    ;
            }
        } else
            k = NULL;
    }
    return k;
}

const fmod_version_t fmod_KNOWN_VERSIONS[] = {
    { { 0x00, 0x00, 0x01, 0x00, 0x06, 0x09, 0x3a }, 6 },
    { { 0x00, 0x00, 0x01, 0x00, 0x06, 0x19, 0x3a }, 7 },
    { { 0x00, 0x00, 0x01, 0x00, 0x06, 0x22, 0x2a }, 8 },
    { { 0x40, 0x01, 0x00, 0x00, 0x06, 0x35, 0x2a }, 9 },
    { { 0x40, 0x01, 0x00, 0x07, 0x07, 0x28, 0x5a }, 10 },
    { { 0x40, 0x01, 0x00, 0x00, 0x08, 0x14, 0x1a }, 0 },
    { { 0x40, 0x01, 0x01, 0x00, 0x08, 0x36, 0x5a }, 0 },
    { { 0x40, 0x01, 0x01, 0xff, 0xff, 0xff, 0xff, 0xff }, 1 },
    { { 0 } },
};
