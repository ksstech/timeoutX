// timeoutX.c - Copyright (c) 2024-25 Andre M. Maree / KSS Technologies (Pty) Ltd.

#include "hal_platform.h"
#include "timeoutX.h"
#include "hal_memory.h"
#include "syslog.h"

// ########################################### Macros ##############################################

#define	debugFLAG					0xF000
#define	debugTIMING					(debugFLAG_GLOBAL & debugFLAG & 0x1000)
#define	debugTRACK					(debugFLAG_GLOBAL & debugFLAG & 0x2000)
#define	debugPARAM					(debugFLAG_GLOBAL & debugFLAG & 0x4000)
#define	debugRESULT					(debugFLAG_GLOBAL & debugFLAG & 0x8000)

// ###################################### Private constants ########################################
// ######################################### Structures ############################################
// ###################################### Private variables ########################################
// ####################################### Public variables ########################################
// ################################# Generic Timeout Timer #########################################

void vLazyTimerConfig(timeout_t * psTO, u32_t mSec) {
	if (psTO->hndl == 0) {
		IF_myASSERT(debugPARAM, halMemoryEXE(psTO->hdlr));
		psTO->hndl = xTimerCreateStatic(psTO->name, psTO->period, psTO->reload, psTO, psTO->hdlr, &psTO->buffer);
		IF_myASSERT(debugRESULT, psTO->hndl);
		IF_SL_NOT(psTO->log_create, "Timer '%s' created", psTO->name);
	}
	BaseType_t btRV;
	if (mSec) {
		btRV = xTimerChangePeriod(psTO->hndl, pdMS_TO_TICKS(mSec), portMAX_DELAY);
		IF_SL_NOT(psTO->log_start, "Timer '%s' started %lu mSec", psTO->name, mSec);
	} else {
		btRV = xTimerStop(psTO->hndl, portMAX_DELAY);
		IF_SL_NOT(psTO->log_stop, "Timer '%s' stopped", psTO->name);
	}
	IF_myASSERT(debugRESULT, btRV == pdPASS);
}
