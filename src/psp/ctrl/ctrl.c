/*****************************************************
 * SPDX-License-Identifier: BSD-3-Clause             *
 *                                                   *
 * ctrl.c - Controls of the app                      *
 *                                                   *
 * Copyright © 2026 Arthur Neto                      *
 *****************************************************/

#include <pspkernel.h>
#include <pspsdk.h>
#include <pspctrl.h>
#include "ctrl.h"

PSP_MODULE_INFO("PSPdispCtrl", PSP_MODULE_KERNEL, 1, 0);

int pspdisp_ctrl_read(SceCtrlData *data) {
	if (data == NULL) return false;

	const unsigned int k1 = pspSdkSetK1(0); // Set the K1 register to kernel-mode caller
	const int result = sceCtrlReadBufferPositive(data, 1); // Gives all the buttons (including sound, brightness, etc...) since we're on kernel-mode caller
	pspSdkSetK1(k1); // Set back the K1 register
	return result;
}

/**
 * @brief Called by the system once the module is loaded.
 *
 * @return 0.
 */
int module_start(SceSize size, void *arguments) {
	sceCtrlSetSamplingCycle(0); // 0 samples at each vertical blank of the screen
	sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
	return 0;
}

/**
 * @brief Called by the system before the module is unloaded.
 *
 * @return 0.
 */
int module_stop(SceSize size, void *arguments) {
	return 0;
}
