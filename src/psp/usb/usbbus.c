#pragma once

/** Enumeration of the USB versions available to use */
typedef enum: u16 {
	PSPDISP_USBBUS_USB_1_0     = 0x0100, // USB 1.0 (low speed). Bandwidth (in theory) = 0.19 MB/s
	PSPDISP_USBBUS_USB_1_1     = 0x0110, // USB 1.1 (full speed). Bandwidth (in theory) = 1.5 MB/s
	PSPDISP_USBBUS_USB_2_0 	   = 0x0200, // USB 2.0 (high speed). Bandwidth (in theory) = 60 MB/s
	PSPDISP_USBBUS_USB_2_0_BOS = 0x0201, // USB 2.0 (high speed) + BOS descriptor. Bandwidth (in theory) = 60 MB/s
} PSPdispUSBBUSVersion;
