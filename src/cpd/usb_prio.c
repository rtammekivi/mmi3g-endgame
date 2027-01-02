#include <sys/usbdi.h>

#include "audio.h"

int cpd_usbd_connect(usbd_connect_parm_t *parm, struct usbd_connection **connection)
{
	parm->evtprio = AUDIO_PRIO;
	return usbd_connect(parm, connection);
}
