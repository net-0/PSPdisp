---
status: accepted
date: 2026-11-22
---

# USB driver of the PSP app, with nothing to install on Windows

## Context and Problem Statement

The PSP app talked to the desktop over USB through USBHostFS, the USB driver of PSPLink, made to give the PSP access to the files of the computer.
PSPdisp only used its two bulk endpoints, and its handshake before the first frame.

On Windows, the desktop reached the PSP through WinUSB, which needed a driver package of PSPdisp (an INF), signed and installed, to bind WinUSB to the PSP.

How should the PSP app show up on USB, so the desktop reaches it on Linux and Windows?

## Decision Drivers

- Windows reaches the PSP with no USB driver package to install.
- The PSP side only does what PSPdisp needs: send and receive the data.
- The desktop opens the PSP and starts streaming at once.

## Considered Options

- Keep USBHostFS of PSPLink, with the WinUSB driver package on Windows
- A USB driver of the PSP app, with Microsoft OS descriptors

## Decision Outcome

Chosen option: "A USB driver of the PSP app, with Microsoft OS descriptors", because it's a fraction of USBHostFS, and it can answer the requests Windows makes to bind WinUSB by itself.

The PSP app runs a USB driver of its own, with two bulk endpoints, one from the desktop and one to it:
- It keeps the product IDs and the endpoints of USBHostFS, as the PSP had them.
- It answers the Microsoft OS descriptors, which give the PSP the compatible ID of WinUSB and a device interface, so Windows binds WinUSB to it by itself.
- It has no handshake: once the desktop opens the PSP, it drops what the PSP may still send to a previous connection, then the frames go through the endpoints as they are.

### Consequences

- Good, because Windows binds WinUSB to the PSP by itself, with no driver package to sign and install.
- Good, because the USB driver of the PSP app only does what PSPdisp needs, and it's a fraction of the size of USBHostFS.
- Good, because the desktop starts streaming as soon as it opens the PSP.
- Bad, because the PSP app and the desktop without the handshake don't work with the versions that have it, so both are updated together.
- Bad, because Windows keeps the Microsoft OS descriptors per vendor, product and release of a device, so a release that changes them needs a new device release number.

## Pros and Cons of the Options

### Keep USBHostFS of PSPLink, with the WinUSB driver package on Windows

- Good, because it already worked.
- Bad, because it's a driver made to share files, of which PSPdisp only used the endpoints.
- Bad, because Windows needs a driver package to bind WinUSB to the PSP.

### A USB driver of the PSP app, with Microsoft OS descriptors

- Good, because Windows binds WinUSB to the PSP by itself.
- Good, because it's small, and only does what PSPdisp needs.
- Bad, because it's a driver to maintain, instead of one maintained by PSPLink.
