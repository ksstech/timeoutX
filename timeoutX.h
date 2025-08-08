// timeoutX.h

#pragma		once

#include "definitions.h"

#ifdef __cplusplus
extern "C" {
#endif

// ########################################### Macros ##############################################

// ######################################## Enumerations ###########################################

// ######################################### Structures ############################################

typedef struct __attribute__((packed)) timeout_t {
	void (*hdlr)(TimerHandle_t);	// timeout handler
	const char * const name;		// timer name, debugging & reporting
	const TickType_t period;		// TICKS, used for initialization only!!
	bool reload;					// pdTRUE or pdFALSE
	bool log_create;				// log timer creation
	bool log_start;					// log timer start
	bool log_stop;					// log timer stop
	StaticTimer_t buffer;			// static buffer, avoid malloc fragmentation
	TimerHandle_t hndl;				// task handle, avfter timer initialisation
} timeout_t;

// ####################################### Global variables ########################################

// ####################################### Global functions ########################################

/**
 * @brief		Create, start or stop a timer 
 * @param[in]	pointer to the timer configuration structure
 * @param[in]	mSec period for the timer to run in milliseconds
 * @note		Timer will automatically be created
 * 				A period of 0 will cause the timer to be stopped
 * 				A non-zero period will cause the timer period to be changed and started 
 */
void vLazyTimerConfig(timeout_t * psTO, u32_t mSec);

#ifdef __cplusplus
}
#endif
