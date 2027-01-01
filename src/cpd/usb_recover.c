#include <string.h>

#include "usb_recover_qnx.h"

void cp_ehci_log(const char *when)
{
	(void)when;
}

void cp_ehci_log_queues(void)
{
}

int cp_ehci_out_state(unsigned dev, unsigned ep, struct cp_ehci_out_state *s)
{
	(void)dev;
	(void)ep;
	memset(s, 0, sizeof(*s));
	return -1;
}

void cp_ehci_log_async(const char *when)
{
	(void)when;
}

int cp_ehci_connected(void)
{
	return -1;
}

int cp_ehci_port_owned(void)
{
	return -1;
}

int cp_ehci_port_live(void)
{
	return -1;
}

int cp_ehci_stuck(void)
{
	return -1;
}

int cp_ehci_port_cycle(int full)
{
	(void)full;
	return -1;
}

int cp_ehci_overcurrent_off(void)
{
	return -1;
}

int cp_ehci_overcurrent_repower(void)
{
	return -1;
}

int cp_iousb_stop(void)
{
	return -1;
}

int cp_iousb_startable(void)
{
	return -1;
}

int cp_iousb_start(void)
{
	return -1;
}
