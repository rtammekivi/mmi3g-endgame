/*
 * Copyright 2003, QNX Software Systems Ltd. All Rights Reserved.
 *
 * This source code may contain confidential information of QNX Software
 * Systems Ltd.  (QSSL) and its licensors. Any use, reproduction,
 * modification, disclosure, distribution or transfer of this software,
 * or any software which includes or is based upon any of this code, is
 * prohibited unless expressly authorized by QSSL by written agreement. For
 * more information (including whether this source code file has been
 * published) please email licensing@qnx.com.
 */

/*
 *      audio_driver.h
 *         The main header for the audio drivers.
 */

#ifndef __AUDIO_DRIVER_H_INCLUDED_
#define __AUDIO_DRIVER_H_INCLUDED_


#include <atomic.h>
#include <ctype.h>
#include <dlfcn.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <hw/inout.h>
#include <hw/pci.h>
#include <libgen.h>
#include <malloc.h>
#include <ps/ps.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ioctl.h>
#include <devctl.h>
#include <sys/mman.h>
#include <sys/procmgr.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>
#include <sys/syspage.h>
#include <sys/rsrcdbmgr.h>
#include <sys/types.h>
#include <unistd.h>

#include <sys/iofunc.h>

#include <sys/asound.h>
#include "ado_core.h"
#include "ado_thread.h"
#include "ado_memory.h"
#include "ado_debug.h"
#include "ado_pci.h"
#include "ado_power.h"


typedef struct ado_ocb				ado_ocb_t;


/*** depandant header files ****/
#include "ado_pcm.h"
#include "ado_mixer.h"

#include "ado_isa.h"


/*** function prototypes ****/

/* resmgr.c */
void ado_driver_terminate ( ado_card_t *card );

/* card_helper.c */
void ado_card_set_shortname ( ado_card_t *card , char *name );
void ado_card_set_longname ( ado_card_t *card , char *name , uint32_t addr );

/* resource.c */
int ado_reserve_resource ( uint32_t flags , char *name , uint64_t start , uint64_t len );
int ado_release_resource ( uint32_t flags , char *name , uint64_t start , uint64_t len );

#endif	/* __AUDIO_DRIVER_H_INCLUDED_ */
