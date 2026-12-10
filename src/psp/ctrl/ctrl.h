/*****************************************************
 * SPDX-License-Identifier: BSD-3-Clause             *
 *                                                   *
 * ctrl.h - Interface of the controls of the app     *
 *                                                   *
 * Copyright © 2026 Arthur Neto                      *
 *****************************************************/

#pragma once

#include <psptypes.h>
#include <pspctrl.h>

/**
 * @brief Read the buttons and the analog stick, including the buttons only the kernel sees (e.g. HOME, volume, screen and note).
 *
 * It waits for the next sample of the controls, so a loop calling it runs once per sample.
 *
 * @param data Where to write the buttons and the analog stick.
 * @return 1 if they were read, 0 if an argument is invalid, or a negative number if it failed.
 */
int pspdisp_ctrl_read(SceCtrlData *data);
