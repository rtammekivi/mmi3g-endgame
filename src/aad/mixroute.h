#ifndef AAD_MIXROUTE_H
#define AAD_MIXROUTE_H

#define MIX_OUT_DEFAULT "mixer:DSPOUT_TDM1_51_SAD"

typedef void (*mix_log_fn)(const char *fmt, ...);

int mix_route(const char *in, const char *out, int own, mix_log_fn log);
void mix_unroute(mix_log_fn log);

#endif
