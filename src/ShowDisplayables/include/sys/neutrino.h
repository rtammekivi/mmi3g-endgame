#ifndef __NEUTRINO_H_INCLUDED
#define __NEUTRINO_H_INCLUDED

#include <sys/platform.h>
#include <sh/neutrino.h>

#define _NTO_TIMEOUT_REPLY 0x10
#define _NTO_TIMEOUT_SEND 0x40

struct sigevent;

int ClockTime(int id, const _Uint64t *new, _Uint64t *old);
int TimerTimeout(int id, int flags, const struct sigevent *notify, const _Uint64t *ntime, _Uint64t *otime);

#endif
