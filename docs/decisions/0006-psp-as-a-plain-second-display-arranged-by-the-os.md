---
status: accepted
date: 2026-11-22
---

# PSP as a plain second display, arranged by the OS

## Context and Problem Statement

The old desktop app sent the PSP an area of a display of the computer, so the PSP app and its protocol had settings to choose and draw that area:
- Screen modes: the whole display scaled down, cropped to 16:9, a viewport following the mouse, or a viewport at a fixed origin.
- Viewport sizes, from bigger than the PSP screen to a zoom on a part of it.
- Rotation of the image by 90, 180 or 270 degrees, for a PSP held vertically.
- A SideShow mode, which showed Windows SideShow gadgets instead of the display.
- PNG frames, besides JPEG and uncompressed ones.

With the virtual display (see [ADR-0002](0002-virtual-display-for-linux-and-windows-10.md)), the display is already the size of the PSP, and the display settings of the OS place and rotate it.
So the new desktop app turned those settings back to their defaults and sent them back, and it never sent PNG frames.
Windows SideShow was dropped by Windows 8.

Should the PSP app and the protocol keep those settings?

## Decision Drivers

- The PSP menu only shows the settings that work.
- The PSP app and the protocol only keep what the desktop uses.

## Considered Options

- Keep the settings, turned back to their defaults by the desktop
- Drop them from the PSP app and the protocol

## Decision Outcome

Chosen option: "Drop them from the PSP app and the protocol", because the virtual display and the display settings of the OS do what they did, and the desktop no longer uses them.

The PSP shows its virtual display as it is, 480x272, not rotated, in JPEG or uncompressed frames.
The screen mode, the viewport, the rotation and the SideShow mode are gone from the PSP menu and the protocol, and the PSP app no longer decodes PNG frames.

### Consequences

- Good, because the PSP menu only shows the settings that work.
- Good, because the PSP app and the protocol are smaller, without the code to rotate the image or decode PNG.
- Neutral, because a PSP held vertically needs the display rotated in the display settings of the computer, instead of on the PSP menu.
- Bad, because following the mouse over a bigger display, or zooming on a part of it, is gone, as the PSP shows a display of its own.
- Bad, because the PSP app and the desktop without those settings don't work with the versions that have them, as the settings sent between them changed.

## Pros and Cons of the Options

### Keep the settings, turned back to their defaults by the desktop

- Good, because the protocol doesn't change.
- Bad, because the PSP menu shows settings that do nothing.
- Bad, because the PSP app keeps code that never runs.

### Drop them from the PSP app and the protocol

- Good, because the PSP menu and the protocol match what works.
- Bad, because the protocol changes, so the PSP app and the desktop are updated together.
