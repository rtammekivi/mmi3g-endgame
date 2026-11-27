
















#ifndef _ADO_CORE_H_INCLUDED_
#define _ADO_CORE_H_INCLUDED_



#define ADO_MAJOR_VERSION 			3




#ifndef	HW_CONTEXT_T
typedef	struct hw_context HW_CONTEXT_T;
#endif

#ifndef	PCM_SUBCHN_CONTEXT_T
typedef	struct pcm_subchn_context PCM_SUBCHN_CONTEXT_T;
#endif

#ifndef	MIXER_CONTEXT_T
typedef	struct mixer_context MIXER_CONTEXT_T;
#endif

#ifndef	POWER_CONTEXT_T
typedef	HW_CONTEXT_T POWER_CONTEXT_T;
#endif

typedef struct ado_card				ado_card_t;
typedef struct ado_dswitch			ado_dswitch_t;

typedef void (ado_dll_version_t) (int *major, int *minor, char *date);
typedef int32_t (ado_ctrl_dll_init_t) (HW_CONTEXT_T **hw_context, ado_card_t * card, char *args);
typedef int32_t (ado_ctrl_dll_destroy_t) (HW_CONTEXT_T *hw_context);





struct	global_options
{
int32_t		db_lvl;
int32_t		config_write_delay;
uint32_t	max_dma_buf_size;
uint16_t	status_accuracy;
uint16_t	disable_sw_mixer;
uint32_t	intr_thread_prio;
};




extern	struct	global_options global_options;






int32_t ado_attach_interrupt ( ado_card_t *card , int32_t irq , void (*handler )(HW_CONTEXT_T *hw_context ,int32_t ), HW_CONTEXT_T *hw_context );
void ado_detach_interrupts ( ado_card_t *card );


paddr_t mphys(void *addr);

#endif
