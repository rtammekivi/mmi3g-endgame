#ifndef AAD_USB_H
#define AAD_USB_H

#include <stddef.h>
#include <stdint.h>

void logmsg(const char *fmt, ...);

int usb_start(void);
void usb_wait(int timeout_ms);
int usb_present(void);
int usb_open(void);
int usb_send(const uint8_t *data, size_t len);
int usb_recv(uint8_t *buf, size_t len);
void usb_close(void);
void usb_kept(void);
void usb_stop(void);

#endif
