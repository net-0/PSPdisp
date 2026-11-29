---
status: accepted
date: 2026-10-31
---

# Virtual display for Linux and Windows 10+

## Context and Problem Statement

The old desktop app made its display with a kernel display driver of its own, based on the framebuffer sample of the Windows Server 2003 DDK, in the XPDM driver model.
Windows 8 and later don't load XPDM display drivers, and the driver only existed for Windows.
On Windows 10 and later, a kernel driver also has to be signed by Microsoft: a self-signed one only loads with the driver signature enforcement turned off, which lasts a single boot.

The new desktop app (see [ADR-0001](0001-desktop-app-in-c-and-gtk-to-support-linux.md)) runs on Linux and Windows, so it needs another way to give the PSP a display.

How should the desktop give the PSP a display on Linux and modern Windows?

## Decision Drivers

- The PSP is a display of its own, which the OS places, rotates and scales in its display settings, as a monitor.
- Run on Linux and modern Windows (Windows 10 and later).
- Install on Windows with the self-signed certificate of PSPdisp, without a signature from Microsoft.
- Run as the user, as the rest of the desktop app.

## Considered Options

- Keep the XPDM display driver of the old app
- Stream an existing display, without a virtual one
- A virtual display through EVDI on Linux and IddCx on Windows

## Decision Outcome

Chosen option: "A virtual display through EVDI on Linux and IddCx on Windows", because each OS then has a real display the size of the PSP, through a framework made for virtual displays, and an IddCx driver runs in user mode, so the self-signed certificate of PSPdisp is enough to install it.

The daemon connects a virtual display when a PSP is served, and disconnects it when the PSP leaves:
- On Linux, through EVDI, the virtual display module of DisplayLink.
- On Windows, through an Indirect Display (IddCx) driver of PSPdisp.

The display describes itself as a monitor, with an EDID built from the model, the region and the serial number of the PSP, and its native mode is the PSP resolution, 480x272.
When the computer sets a bigger mode, the frames are scaled down to the PSP resolution.

### Consequences

- Good, because the OS sees a monitor of its own, which it places, rotates and scales in its display settings.
- Good, because the desktop has no kernel code of its own: EVDI is an existing module, and IddCx drivers run in user mode, so none needs a signature from Microsoft.
- Bad, because Linux needs the EVDI kernel module (`evdi-dkms`), built for each kernel, so it needs the kernel headers, and it may fail to load after a kernel upgrade until a restart.
- Bad, because only root can create an EVDI device, so the installers load the module at boot with one device, and the daemon asks for the password to create another when none is free (e.g. a DisplayLink dock took it).
- Bad, because Windows needs Windows 10 1709 or later (IddCx 1.2), on x64 only.
- Bad, because the IddCx driver is signed with a self-signed certificate, which the Windows installer adds to the trusted certificates of the computer.

## Pros and Cons of the Options

### Keep the XPDM display driver of the old app

- Good, because it already existed.
- Bad, because Windows 8 and later don't load it.
- Bad, because it's a kernel driver, which Windows 10 and later only load when Microsoft signed it, or for a single boot with the driver signature enforcement turned off.
- Bad, because it's Windows only.

### Stream an existing display, without a virtual one

- Good, because there's no driver or module to install.
- Bad, because the PSP only mirrors a display the computer already has, or a part of it, instead of extending the desktop.

### A virtual display through EVDI on Linux and IddCx on Windows

- Good, because the PSP is a display of its own, on both OSes.
- Good, because both are frameworks made for virtual displays, maintained by others (DisplayLink and Microsoft).
- Good, because an IddCx driver runs in user mode, so a self-signed certificate is enough to install it on Windows.
- Bad, because there are two different frameworks, one per OS, each with its own install.
