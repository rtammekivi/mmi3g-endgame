#include "mediabt.h"

int send_Msg(char *msg)
{
	return sss_write(fildes, msg, StarRec_PAL_strlen(msg));
}
