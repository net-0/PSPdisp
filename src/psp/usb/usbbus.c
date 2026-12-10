#pragma once

/**
 * @brief Enumeration of the USB versions available to use
 */
typedef enum: u16 {
	PSPDISP_USBBUS_USB_1_0     = 0x0100, // USB 1.0 (low speed). Bandwidth (in theory) = 0.19 MB/s
	PSPDISP_USBBUS_USB_1_1     = 0x0110, // USB 1.1 (full speed). Bandwidth (in theory) = 1.5 MB/s
	PSPDISP_USBBUS_USB_2_0 	   = 0x0200, // USB 2.0 (high speed). Bandwidth (in theory) = 60 MB/s
	PSPDISP_USBBUS_USB_2_0_BOS = 0x0201, // USB 2.0 (high speed) + BOS descriptor. Bandwidth (in theory) = 60 MB/s
} PSPdispUSBBUSVersion;

/**
 * @brief Enumeration of the USB Class Codes available to use
 *
 * Based on https://www.usb.org/defined-class-codes
 */
typedef enum: u8 {
	PSPDISP_USBBUS_CLASS_PER_INTERFACE        = 0x00, // (device only) Use the interface descriptors
	PSPDISP_USBBUS_CLASS_AUDIO                = 0x01, // (interface only) Audio interface
	PSPDISP_USBBUS_CLASS_CDC                  = 0x02, // (both) Communications (CDC control)
	PSPDISP_USBBUS_CLASS_HID                  = 0x03, // (interface only) Human Interface Device (HID)
	PSPDISP_USBBUS_CLASS_PID                  = 0x05, // (interface only) Physical Interface Device
	PSPDISP_USBBUS_CLASS_STILL_IMAGE          = 0x06, // (interface only) Still Imaging
	PSPDISP_USBBUS_CLASS_PRINTER              = 0x07, // (interface only) Printer
	PSPDISP_USBBUS_CLASS_MASS_STORAGE         = 0x08, // (interface only) Mass storage
	PSPDISP_USBBUS_CLASS_HUB                  = 0x09, // (device only) Hub device
	PSPDISP_USBBUS_CLASS_CDC_DATA             = 0x0A, // (interface only) CDC data
	PSPDISP_USBBUS_CLASS_CSCID                = 0x0B, // (interface only) Chip/Smart Card Interface Device
	PSPDISP_USBBUS_CLASS_CONTENT_SECURITY     = 0x0D, // (interface only) Content Security
	PSPDISP_USBBUS_CLASS_VIDEO                = 0x0E, // (interface only) Video Device
	PSPDISP_USBBUS_CLASS_PHDC                 = 0x0F, // (interface only) Personal Healthcare Device Class (PHDC)
	PSPDISP_USBBUS_CLASS_AVDC                 = 0x10, // (interface only) Audio/Video Device Class
	PSPDISP_USBBUS_CLASS_BDP                  = 0x13, // (interface only) USB Bulk Display Protocol
	PSPDISP_USBBUS_CLASS_MCTP                 = 0x14, // (interface only) MCTP over USB
	PSPDISP_USBBUS_CLASS_I3C                  = 0x3C, // (interface only) I3C
	PSPDISP_USBBUS_CLASS_WIRELESS_CONTROLLER  = 0xE0, // (interface only) Wireless controller
	PSPDISP_USBBUS_CLASS_MISCELLANEOUS        = 0xEF, // (both) Miscellaneous device
	PSPDISP_USBBUS_CLASS_APPLICATION_SPECIFIC = 0xFE, // (interface only) Application specific
	PSPDISP_USBBUS_CLASS_VENDOR_SPECIFIC      = 0xFF, // (both) Vendor specific
} PSPdispUSBBUSClass;

const u8 PSPDISP_USBBUS_CLASS_PER_INTERFACE_SUBCLASS_NONE = 0x00; // No subclass defined
const u8 PSPDISP_USBBUS_CLASS_PER_INTERFACE_PROTOCOL_NONE = 0x00; // No protocol defined

const u8 PSPDISP_USBBUS_CLASS_AUDIO_SUBCLASS_CONTROL        = 0x01; // One per audio function (interface or device). Its descriptors describe how the audio flow. The host sets volume and mute through requests to it
const u8 PSPDISP_USBBUS_CLASS_AUDIO_SUBCLASS_STREAMING      = 0x02; // One per stream (playback or capture) over isochronous endpoint. Alt 0 has no endpoint (no bandwidth reserved), and alt 1+ have the endpoint and the formats (in class-specific descriptors)
const u8 PSPDISP_USBBUS_CLASS_AUDIO_SUBCLASS_MIDI_STREAMING = 0x03; // MIDI messages (notes, not sound) over bulk endpoints
const u8 PSPDISP_USBBUS_CLASS_AUDIO_PROTOCOL_UAC1           = 0x00; // UAC1, made for full speed (USB 1.1).
const u8 PSPDISP_USBBUS_CLASS_AUDIO_PROTOCOL_UAC2           = 0x20; // UAC2, made for high speed (USB 2.0)
