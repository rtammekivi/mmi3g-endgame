#ifndef DCMD_SYSREGS_H
#define DCMD_SYSREGS_H

#include <stdint.h>
#include <devctl.h>

#define DCMD_SYSREGS_READ       __DIOF(_DCMD_MISC, 1, uint32_t)
#define DCMD_SYSREGS_WRITE      __DIOT(_DCMD_MISC, 2, uint32_t)
#define DCMD_SYSREGS_WRITE_READ __DIOTF(_DCMD_MISC, 3, uint32_t)

#endif
