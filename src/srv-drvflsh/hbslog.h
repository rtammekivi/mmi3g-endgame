#ifndef HBSLOG_H
#define HBSLOG_H

#define HB_SLOG_MAJOR 20001
#define HB_SLOG_CODE(minor) ((minor) << 20 | HB_SLOG_MAJOR)

extern unsigned char slogSeverity;

void hb_slogi(int code, int severity, int nargs, ...);
void hb_slogb(int code, int severity, void *data, int size);
void hb_slogf(int code, int severity, const char *fmt, ...);
void hb_slogf_error(const char *fmt, ...);
void hb_slogf_warning(const char *fmt, ...);
void hb_slogf_info(const char *fmt, ...);
void hbSlogProcessStart(void);
void hbSlogProcessTerminate(void);
char *get_QNX_info(char *key);

#endif
