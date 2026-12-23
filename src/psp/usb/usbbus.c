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

const u8 PSPDISP_USBBUS_CLASS_PER_INTERFACE_SUBCLASS_NONE = 0x00; // None, no subclass was ever defined for the 'per interface' class
const u8 PSPDISP_USBBUS_CLASS_PER_INTERFACE_PROTOCOL_NONE = 0x00; // None, no protocol was ever defined for the 'per interface' class

const u8 PSPDISP_USBBUS_CLASS_AUDIO_SUBCLASS_CONTROL        = 0x01; // One per audio function (interface or device). Its descriptors describe how the audio flow. The host sets volume and mute through requests to it
const u8 PSPDISP_USBBUS_CLASS_AUDIO_SUBCLASS_STREAMING      = 0x02; // One per stream (playback or capture) over isochronous endpoint. Alt 0 has no endpoint (no bandwidth reserved), and alt 1+ have the endpoint and the formats (in class-specific descriptors)
const u8 PSPDISP_USBBUS_CLASS_AUDIO_SUBCLASS_MIDI_STREAMING = 0x03; // MIDI messages (notes, not sound) over bulk endpoints
const u8 PSPDISP_USBBUS_CLASS_AUDIO_PROTOCOL_UAC1           = 0x00; // UAC1, made for full speed (USB 1.1).
const u8 PSPDISP_USBBUS_CLASS_AUDIO_PROTOCOL_UAC2           = 0x20; // UAC2, made for high speed (USB 2.0)

const u8 PSPDISP_USBBUS_CLASS_CDC_SUBCLASS_DIRECT_LINE        = 0x01; // Direct line, the host drives an analog phone-line modem itself (software modems)
const u8 PSPDISP_USBBUS_CLASS_CDC_SUBCLASS_ACM                = 0x02; // ACM, a modem or serial por controlled with AT commands
const u8 PSPDISP_USBBUS_CLASS_CDC_SUBCLASS_TELEPHONE          = 0x03; // Telephone that the host controls: dialing, ringing
const u8 PSPDISP_USBBUS_CLASS_CDC_SUBCLASS_MULTI_CHANNEL      = 0x04; // ISDN adapters with several channels
const u8 PSPDISP_USBBUS_CLASS_CDC_SUBCLASS_CAPI               = 0x05; // ISDN through CAPI, ISDN's common API
const u8 PSPDISP_USBBUS_CLASS_CDC_SUBCLASS_ECM                = 0x06; // ECM, an Ethener adapter: one Ethernet frame per bulk transfer
const u8 PSPDISP_USBBUS_CLASS_CDC_SUBCLASS_ATM                = 0x07; // ATM network adapters, like old ADSL modems
const u8 PSPDISP_USBBUS_CLASS_CDC_SUBCLASS_WIRELESS_HANDSET   = 0x08; // A mobile phone as a group of functions
const u8 PSPDISP_USBBUS_CLASS_CDC_SUBCLASS_DEVICE_MANAGEMENT  = 0x09; // Manages a mobile phone with AT commands
const u8 PSPDISP_USBBUS_CLASS_CDC_SUBCLASS_MOBILE_DIRECT_LINE = 0x0A; // A mobile phone's own data channels
const u8 PSPDISP_USBBUS_CLASS_CDC_SUBCLASS_OBEX               = 0x0B; // Object exchange with phones: contacts, files
const u8 PSPDISP_USBBUS_CLASS_CDC_SUBCLASS_EEM                = 0x0C; // Simpler Ethernet frames with a 2-byte header, no control requests
const u8 PSPDISP_USBBUS_CLASS_CDC_SUBCLASS_NCM                = 0x0D; // Ethernet that packs several frames per transfer, for high speed
const u8 PSPDISP_USBBUS_CLASS_CDC_SUBCLASS_MBIM               = 0x0E; // LTE/5G modems
const u8 PSPDISP_USBBUS_CLASS_CDC_PROTOCOL_NONE               = 0x00; // No command set, most models besides ACM (ECM, NCM, MBIM, etc...)
const u8 PSPDISP_USBBUS_CLASS_CDC_PROTOCOL_ATV250             = 0x01; // AT V.250, the standard modem AT commands (Hayes)
const u8 PSPDISP_USBBUS_CLASS_CDC_PROTOCOL_ATPPCA101          = 0x02; // AT PPCA-101, extensions for wireless modems
const u8 PSPDISP_USBBUS_CLASS_CDC_PROTOCOL_ATPPCA101AO        = 0x03; // AT PPCA-101 + Annex O, extensions for wireless modems with Annex O
const u8 PSPDISP_USBBUS_CLASS_CDC_PROTOCOL_ATGSM0707          = 0x04; // AT GSM 07.07, AT commands for GSM phones
const u8 PSPDISP_USBBUS_CLASS_CDC_PROTOCOL_AT3GPP27007        = 0x05; // AT 3GPP 27.007, AT commands for 3G/LTE phones
const u8 PSPDISP_USBBUS_CLASS_CDC_PROTOCOL_ATTIACDMA          = 0x06; // AT TIA CDMA/ AT commands for CDMA phones
const u8 PSPDISP_USBBUS_CLASS_CDC_PROTOCOL_EEM                = 0x07; // Simpler Ethernet frames, intended to be used with the EEM sub-class
const u8 PSPDISP_USBBUS_CLASS_CDC_PROTOCOL_EXTERNAL           = 0xFE; // The command set is given by a functional descriptor
const u8 PSPDISP_USBBUS_CLASS_CDC_PROTOCOL_VENDOR             = 0xFF; // Vendor specific

const u8 PSPDISP_USBBUS_CLASS_HID_SUBCLASS_NONE     = 0x00; // None, the device only uses its own report format, descibed by its report descriptor
const u8 PSPDISP_USBBUS_CLASS_HID_SUBCLASS_BOOT     = 0x01; // The device supports the fixed boot format, so a BIOS or UEFI can use it
const u8 PSPDISP_USBBUS_CLASS_HID_PROTOCOL_NONE     = 0x00; // No boot format, used with the 'none' (0x00) subclass
const u8 PSPDISP_USBBUS_CLASS_HID_PROTOCOL_KEYBOARD = 0x01; // 8-byte boot keyboard report
const u8 PSPDISP_USBBUS_CLASS_HID_PROTOCOL_MOUSE    = 0x02; // 3-byte boot mouse report

const u8 PSPDISP_USBBUS_CLASS_STILL_IMAGE_SUBCLASS_PTP = 0x00; // The only subclass available, Picture Transfer Protocol (PTP)
const u8 PSPDISP_USBBUS_CLASS_STILL_IMAGE_PROTOCOL_PTP = 0x00; // The only protocol available, Picture Transfer Protocol (PTP)

const u8 PSPDISP_USBBUS_CLASS_PRINTER_SUBCLASS_PRINTER        = 0x01; // The only subclass available
const u8 PSPDISP_USBBUS_CLASS_PRINTER_PROTOCOL_UNIDIRECTIONAL = 0x01; // Bulk OUT only, the host only sends print data
const u8 PSPDISP_USBBUS_CLASS_PRINTER_PROTOCOL_BIDIRECTIONAL  = 0x02; // Bulk IN and OUT, the host sends print data and receive printer's status (paper, ink, ...)
const u8 PSPDISP_USBBUS_CLASS_PRINTER_PROTOCOL_IEEE12844      = 0x03; // IEEE 1284.4, bidirectional with several logical channels, allowing a printer to print and scan at the same time
const u8 PSPDISP_USBBUS_CLASS_PRINTER_PROTOCOL_IPP            = 0x04; // IPP over USB, HTTP over the bulk endpoints, intended for driverless printers

const u8 PSPDISP_USBBUS_CLASS_MASS_STORAGE_SUBCLASS_SCSI_NOT_REPORTED     = 0x00; // None on theory, but many early devices use this subclass while using the SCSI, prefer the subclass 0x06 (official SCSI subclass) instead
const u8 PSPDISP_USBBUS_CLASS_MASS_STORAGE_SUBCLASS_RBC                   = 0x01; // Reduced Block Commands (RBC), a smaller SCSI command set for simple block devices
const u8 PSPDISP_USBBUS_CLASS_MASS_STORAGE_SUBCLASS_MMC5                  = 0x02; // MMC-5 (ATAPI), the command set for optical drives (CD, DVD, Blu-ray)
const u8 PSPDISP_USBBUS_CLASS_MASS_STORAGE_SUBCLASS_UFI                   = 0x04; // USB Floppy Interface (UFI), for floppy drives
const u8 PSPDISP_USBBUS_CLASS_MASS_STORAGE_SUBCLASS_SCSI                  = 0x06; // Full SCSI command set, used by almost every flash drive, disk and card reader
const u8 PSPDISP_USBBUS_CLASS_MASS_STORAGE_SUBCLASS_LSDFS                 = 0x07; // Lockable Storage Devices (LSD FS), for storage that can be locked with a password
const u8 PSPDISP_USBBUS_CLASS_MASS_STORAGE_SUBCLASS_IEEE1667              = 0x08; // IEEE 1667, for storage that requires authentication (certificates, passwords, silos, ...)
const u8 PSPDISP_USBBUS_CLASS_MASS_STORAGE_SUBCLASS_VENDOR                = 0xFF; // Vendor specific
const u8 PSPDISP_USBBUS_CLASS_MASS_STORAGE_PROTOCOL_CBI_WITH_INTERRUPT    = 0x00; // Control/Bulk/Interrupt (CBI), for commands over control, data over bulk and status over interrupt
const u8 PSPDISP_USBBUS_CLASS_MASS_STORAGE_PROTOCOL_CBI_WITHOUT_INTERRUPT = 0x01; // Control/Bulk/Interrupt (CBI), for commands over control and data over bulk (status is a command)
const u8 PSPDISP_USBBUS_CLASS_MASS_STORAGE_PROTOCOL_BULK_ONLY             = 0x50; // Command, data and status all over bulk, one command at a time
const u8 PSPDISP_USBBUS_CLASS_MASS_STORAGE_PROTOCOL_UAS                   = 0x62; // USB Attached SCSI (UAS), for several commands at once but with separate endpoints for commands, status and data
const u8 PSPDISP_USBBUS_CLASS_MASS_STORAGE_PROTOCOL_VENDOR                = 0xFF; // Vendor specific

const u8 PSPDISP_USBBUS_CLASS_HUB_SUBCLASS_NONE                 = 0x00; // None, no subclass was ever defined for the USB hub class
const u8 PSPDISP_USBBUS_CLASS_HUB_PROTOCOL_FULL_SPEED           = 0x00; // USB 1.1 hub, up to 1.5 MB/s of bandwidth
const u8 PSPDISP_USBBUS_CLASS_HUB_PROTOCOL_HIGH_SPEED_SINGLE_TT = 0x01; // USB 2.0, up to 60 MB/s of bandwidth, with one Transaction Translator (TT) for the whole hub (slow devices share, and therefore compete, for the same TT)
const u8 PSPDISP_USBBUS_CLASS_HUB_PROTOCOL_HIGH_SPEED_MULTI_TT  = 0x02; // USB 2.0, up to 60 MB/s of bandwidth, with multiple Transaction Translators (TT), one TT per port (slow devices have their own TT, therefore, they don't compete for the same TT)

const u8 PSPDISP_USBBUS_CLASS_CDC_DATA_SUBCLASS_NONE = 0x00;        // None, no subclass was ever defined for the USB CDC data class
const u8 PSPDISP_USBBUS_CLASS_CDC_DATA_PROTOCOL_NONE = 0x00;        // No framing (raw bytes), for ACM serial data, ECM Ethernet frames, ...
const u8 PSPDISP_USBBUS_CLASS_CDC_DATA_PROTOCOL_NCM = 0x01;         // Network Control Model (NCM), several Ethernet frames packed per transfer
const u8 PSPDISP_USBBUS_CLASS_CDC_DATA_PROTOCOL_MBIM = 0x02;        // Mobile Broadband Interface Model (MBIM), several Ethernet frames packed per transfer carrying IP packets with no Ethernet header
const u8 PSPDISP_USBBUS_CLASS_CDC_DATA_PROTOCOL_I430 = 0x30;        // ITU-T I.430, the physical layer of ISDN's Basic Rate Interface (the raw B channels)
const u8 PSPDISP_USBBUS_CLASS_CDC_DATA_PROTOCOL_HDLC = 0x31;        // High-Level Data Link Control (HDLC), a well adopted ISO standard for framing data on a serial link
const u8 PSPDISP_USBBUS_CLASS_CDC_DATA_PROTOCOL_TRANSPARENT = 0x32; // Raw bit stream, no frames, no erro checking, nothing added nor removed
const u8 PSPDISP_USBBUS_CLASS_CDC_DATA_PROTOCOL_Q921M = 0x50;       // The management protocol of Q.921, the ISDN's data link layer
const u8 PSPDISP_USBBUS_CLASS_CDC_DATA_PROTOCOL_Q921 = 0x51;        // The data protocol of Q.921, the ISDN's data link layer
const u8 PSPDISP_USBBUS_CLASS_CDC_DATA_PROTOCOL_Q921TM = 0x52;      // The TEI multiplexer (TM) of Q.921, the ISDN's data link layer, which splits the D channel among those terminals by their Terminal Endpoint Identifier (TEI)
const u8 PSPDISP_USBBUS_CLASS_CDC_DATA_PROTOCOL_V42B = 0x90;        // Byte stream compressed with V.42bis, which analog modems used
const u8 PSPDISP_USBBUS_CLASS_CDC_DATA_PROTOCOL_Q931 = 0x91;        // Q.931, the call control, a layer over Q.921, the ISDN's data link layer
const u8 PSPDISP_USBBUS_CLASS_CDC_DATA_PROTOCOL_V120 = 0x92;        // Carries a serial data stream over a 64 kbit/s ISDN channel, for serial devices at lower speeds
const u8 PSPDISP_USBBUS_CLASS_CDC_DATA_PROTOCOL_CAPI20 = 0x93;      // Common ISDN API (CAPI) 2.0, the data is CAPI messages, so a CAPI application on the host drives the ISDN adapter
const u8 PSPDISP_USBBUS_CLASS_CDC_DATA_PROTOCOL_HOST = 0xFD;        // Placeholder, used to mark the host's part of a protocol stack, a protocol that the host's driver runs
const u8 PSPDISP_USBBUS_CLASS_CDC_DATA_PROTOCOL_DESCRIPTORS = 0xFE; // Hand the description of to the communications interface's descriptors, when it can't be defined in a single byte
const u8 PSPDISP_USBBUS_CLASS_CDC_DATA_PROTOCOL_VENDOR = 0xFF;      // Vendor specific

const u8 PSPDISP_USBBUS_CLASS_CSCID_SUBCLASS_NONE = 0x00;   // None, no subclass was ever defined for the CSCID class
const u8 PSPDISP_USBBUS_CLASS_CSCID_PROTOCOL_CCID = 0x00;   // Chip/Smart Card Interface Device (CCID), a card reader with removable card
const u8 PSPDISP_USBBUS_CLASS_CSCID_PROTOCOL_ICCD_A = 0x01; // Integrated Circuit(s) Card Device (ICCD) version A, for USB devices where the chip is built in, therefore there's no card to insert
const u8 PSPDISP_USBBUS_CLASS_CSCID_PROTOCOL_ICCD_B = 0x02; // Integrated Circuit(s) Card Device (ICCD) version B, for USB devices where the chip is built in, therefore there's no card to insert

const u8 PSPDISP_USBBUS_CLASS_CONTENT_SECURITY_SUBCLASS_NONE = 0x00; // None, no subclass was ever defined for the 'Content Security' class
const u8 PSPDISP_USBBUS_CLASS_CONTENT_SECURITY_PROTOCOL_NONE = 0x00; // None, no protocol was ever defined for the 'Content Security' class

const u8 PSPDISP_USBBUS_CLASS_VIDEO_SUBCLASS_CONTROL = 0x01;              // One per camera, with endpoint 0 and an optiona interrupt IN
const u8 PSPDISP_USBBUS_CLASS_VIDEO_SUBCLASS_STREAMING = 0x02;            // Carries the frames, on an isochronous or bulk endpoint
const u8 PSPDISP_USBBUS_CLASS_VIDEO_SUBCLASS_INTERFACE_COLLECTION = 0x03; // Subclass in the Interface Association Descriptor (IAD) that groups the control and streaming interfaces into one function
const u8 PSPDISP_USBBUS_CLASS_VIDEO_PROTOCOL_UVC11 = 0x00;                // USB Video Class (UVC) 1.0 (2003) and 1.1 (2005), supporting streaming formats like uncompressed YUY2/NV12, MJPEG, DV, etc...
const u8 PSPDISP_USBBUS_CLASS_VIDEO_PROTOCOL_UVC15 = 0x01;                // USB Video Class (UVC) 1.5 (2012), supporting streaming formats of UVC 1.1, H.264 and VP8, also adds encoding units so the host can control the encoder

const u8 PSPDISP_USBBUS_CLASS_AVDC_SUBCLASS_CONTROL = 0x01; // One per AV function, with endpoint 0, describes and controls the function's parts (audio and video)
const u8 PSPDISP_USBBUS_CLASS_AVDC_SUBCLASS_VIDEO = 0x02;   // AV data video streaming, carries the frames on an isochronous or bulk endpoint
const u8 PSPDISP_USBBUS_CLASS_AVDC_SUBCLASS_AUDIO = 0x03;   // AV audio streaming, carries the frames on an isochronous endpoint
const u8 PSPDISP_USBBUS_CLASS_AVDC_PROTOCOL_NONE = 0x00;    // None, no protocol was ever defined for the 'Audio/Video Device Class' class

const u8 PSPDISP_USBBUS_CLASS_MCTP_SUBCLASS_MANAGED = 0x00; // MCTP endpoint, it's either the management controller (the BMC) or a device it manages (GPU, network card, SSD)
const u8 PSPDISP_USBBUS_CLASS_MCTP_SUBCLASS_HOST = 0x01;    // Host interface, with MCTP endpoint, it's a bridge between software on the host OS and the management side
const u8 PSPDISP_USBBUS_CLASS_MCTP_PROTOCOL_1 = 0x01;       // MCTP 1.x (latest is 1.4.0 on 2026)
const u8 PSPDISP_USBBUS_CLASS_MCTP_PROTOCOL_2 = 0x02;       // MCTP 2.x (newer, no version finished yet)

const u8 PSPDISP_USBBUS_CLASS_I3C_SUBCLASS_NONE = 0x00; // None, no subclass was ever defined for the 'I3C' class
const u8 PSPDISP_USBBUS_CLASS_I3C_PROTOCOL_NONE = 0x00; // None, no protocol was ever defined for the 'I3C' class

const u8 PSPDISP_USBBUS_CLASS_WIRELESS_CONTROLLER_SUBCLASS_RF = 0x01;                       // RF controller, a radio the host drives itself
const u8 PSPDISP_USBBUS_CLASS_WIRELESS_CONTROLLER_SUBCLASS_WA = 0x02;                       // Wire adapter, part of wireless USB
const u8 PSPDISP_USBBUS_CLASS_WIRELESS_CONTROLLER_SUBCLASS_RF_PROTOCOL_BLUETOOTH = 0x01;    // Bluetooth adapter, controlled with HCI commands
const u8 PSPDISP_USBBUS_CLASS_WIRELESS_CONTROLLER_SUBCLASS_RF_PROTOCOL_UWB = 0x02;          // UWB radio control, used by wireless USB
const u8 PSPDISP_USBBUS_CLASS_WIRELESS_CONTROLLER_SUBCLASS_RF_PROTOCOL_RNDIS = 0x03;        // Microsoft's remote NDIS network devices (Android's USB tethering uses it)
const u8 PSPDISP_USBBUS_CLASS_WIRELESS_CONTROLLER_SUBCLASS_RF_PROTOCOL_BLUETOOH_AMP = 0x04; // Wi-Fi radio of Bluetooth 3.0 "High Speed"
const u8 PSPDISP_USBBUS_CLASS_WIRELESS_CONTROLLER_SUBCLASS_WA_PROTOCOL_HWA = 0x01;          // Host wire adapter, makes the host a wireless USB host
const u8 PSPDISP_USBBUS_CLASS_WIRELESS_CONTROLLER_SUBCLASS_WA_PROTOCOL_DWA = 0x02;          // Device wire adapter, a device that allow wired USB devices to connect over wireless USB
const u8 PSPDISP_USBBUS_CLASS_WIRELESS_CONTROLLER_SUBCLASS_WA_PROTOCOL_DWAI = 0x01;         // Device wire adapter isochronous, a device that allow wired USB devices to connect over wireless USB using isochronous traffic
