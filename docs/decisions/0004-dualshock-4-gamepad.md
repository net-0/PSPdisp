---
status: accepted
date: 2026-11-16
---

# DualShock 4 gamepad

## Context and Problem Statement

The original app had no gamepad: the PSP buttons only drove the keyboard and the mouse of the computer, as a control file says.
Many games are made to be played with a gamepad, and with keys they lose the analog movement of the stick, or need their controls set by hand for each game.

Should the PSP drive a gamepad, which the computer sees as a plugged controller, and which controller should it be?

## Decision Drivers

- Games made for a gamepad are playable with the PSP, with nothing to configure for each game.
- The analog stick of the PSP reads as a stick, not as keys.
- Games show the symbols of the PSP buttons (cross, circle, square and triangle) in their button prompts.

## Considered Options

- Keep only the keyboard and the mouse, as the original app
- An Xbox 360 controller
- A DualShock 4

## Decision Outcome

Chosen option: "A DualShock 4", because games know it with nothing to configure, as the Xbox 360 controller, and they show the symbols of the PSP buttons in their prompts, which the Xbox 360 controller doesn't have.

The gamepad is what the PSP controls drive by default, and the keyboard and the mouse of a control file stay as the other choice.
It's a DualShock 4 plugged by USB, with its identity, its report descriptor and its reports:
- On Linux, through uhid, so the kernel drives it with its own DualShock 4 driver.
- On Windows, through a HID driver of PSPdisp, which is the DualShock 4.

The PSP buttons go to the DualShock 4 buttons with the same symbols, and the parts the PSP doesn't have (e.g. the right stick, the touchpad and the motion sensors) stay at rest.

### Consequences

- Good, because games made for a gamepad are playable with the PSP, with its analog stick as a stick.
- Good, because SDL and Steam know it as a real DualShock 4, with nothing to configure, and games show the symbols of the PSP buttons.
- Bad, because on Windows the games that only read Xbox controllers through XInput don't see it, unless Steam Input stands for it.
- Bad, because writing to `/dev/uhid` needs root, so the installers give it to the user at the computer with a udev rule.
- Bad, because Windows needs a driver of PSPdisp for it, and that driver is built with MSVC, so the DualShock 4 code shared with it is plain C17, without the C23 of the rest of the desktop.

## Pros and Cons of the Options

### Keep only the keyboard and the mouse, as the original app

- Good, because it needs no gamepad device, nor a driver for it on Windows.
- Bad, because the analog stick only drives keys or the mouse, without its analog movement.
- Bad, because each game needs its controls set by hand, in the game or in a control file.

### An Xbox 360 controller

- Good, because most games know it, with nothing to configure.
- Bad, because the games show the Xbox symbols (A, B, X and Y) in their prompts, not the ones of the PSP buttons.
- Bad, because on Windows XInput doesn't see HID devices, so it needs another kind of driver than the HID one.

### A DualShock 4

- Good, because SDL and Steam know it, with nothing to configure.
- Good, because the games show the symbols of the PSP buttons in their prompts, as the PSP has the same ones.
- Good, because it's a HID device on both OSes, plugged through uhid on Linux and a HID driver on Windows.
- Bad, because the games that only read XInput don't see it on Windows.
