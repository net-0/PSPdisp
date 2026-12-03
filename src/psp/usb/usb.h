/*****************************************************
 * SPDX-License-Identifier: BSD-3-Clause             *
 *                                                   *
 * usb.h - Interface of the USB driver of the app    *
 *                                                   *
 * Copyright © 2026 Arthur Neto                      *
 *****************************************************/

/*
 * What the app needs to use the USB driver of the kernel module `usb.prx` (see `usb.c`).
 * The app loads the module, connects to the desktop with `pspdisp_usb_connect()` and one of the product IDs, talks to it with `pspdisp_usb_read()` and `pspdisp_usb_write()`, and disconnects with `pspdisp_usb_disconnect()`.
 */

#pragma once

#include <psptypes.h>

#define PSPDISP_USB_PRODUCT_ID_TYPE_B 0x01C9 // Product ID of the PSP as type B, to connect with
#define PSPDISP_USB_PRODUCT_ID_TYPE_C 0x01CA // Product ID of the PSP as type C (the default "USB driver" of the app), to connect with

/**
 * @brief Connect to the desktop, as a USB device with a product ID.
 *
 * The desktop sees the PSP once it's plugged, and configures it, then `pspdisp_usb_read()` and `pspdisp_usb_write()` can transfer.
 * It stays connected until `pspdisp_usb_disconnect()`, and connecting again meanwhile does nothing.
 *
 * @param product_id The product ID, `PSPDISP_USB_PRODUCT_ID_TYPE_B` or `PSPDISP_USB_PRODUCT_ID_TYPE_C`.
 * @return `true` if it's connected, or `false` if it failed.
 */
bool pspdisp_usb_connect(u32 product_id);

/**
 * @brief Disconnect from the desktop, which no longer sees the PSP.
 *
 * It ends the read or write being done, so another thread can call it to stop one waiting for the desktop.
 * It does nothing if it's not connected.
 */
void pspdisp_usb_disconnect();

/**
 * @brief Read data from the desktop, all of it.
 *
 * It fails at once while the desktop didn't configure the PSP (e.g. it's not plugged, or not connected).
 * Otherwise it waits for the desktop to send the data, until the PSP is unplugged or disconnected.
 * One read or write is done at a time, the others wait for it.
 *
 * @param data Where to write the data.
 * @param size The size of the data, in bytes.
 * @return `true` if all of it was read, or `false` if it failed.
 */
bool pspdisp_usb_read(void *data, u32 size);

/**
 * @brief Write data to the desktop, all of it.
 *
 * It fails at once while the desktop didn't configure the PSP (e.g. it's not plugged, or not connected).
 * Otherwise it waits for the desktop to take the data, until the PSP is unplugged or disconnected.
 * One read or write is done at a time, the others wait for it.
 *
 * @param data The data.
 * @param size The size of the data, in bytes.
 * @return `true` if all of it was written, or `false` if it failed.
 */
bool pspdisp_usb_write(const void *data, u32 size);
