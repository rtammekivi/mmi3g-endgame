#include "config.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#include "gsm.h"
#include "private.h"
#include "proto.h"

gsm gsm_create P0()
{
	int wav49 = 1;
	int frame_index = 0;
	gsm r;

	r = (gsm)malloc(sizeof(struct gsm_state));
	if (!r) return r;

	memset((char *)r, 0, sizeof(*r));
	r->nrp = 40;
	gsm_option(r, GSM_OPT_WAV49, &wav49);
	gsm_option(r, GSM_OPT_FRAME_INDEX, &frame_index);

	return r;
}
