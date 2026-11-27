
















#ifndef _ADO_DEBUG_H_INCLUDED_
#define _ADO_DEBUG_H_INCLUDED_

#define DB_LVL_DRIVER		(1<<0)
#define DB_LVL_CONTROL		(1<<1)
#define DB_LVL_PCM			(1<<2)
#define DB_LVL_MIXER		(1<<3)
#define DB_LVL_IO_ADO		(1<<4)
#define DB_LVL_RESMGR		(1<<5)
#define DB_LVL_POWER		(1<<6)
#define DB_LVL_INTERRUPT	(1<<30)
#define DB_LVL_MEMORY		(1<<32)





void ado_debug ( uint32_t lvl , const char *format , ...);
void ado_error ( const char *format , ...);
void ado_breakpoint ( int where );

#endif
