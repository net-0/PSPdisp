---
status: accepted
date: 2026-10-31
---

# Desktop app in C and GTK, to support Linux

## Context and Problem Statement

PSPdisp is a rewrite of [PSPdisp by JJS](http://jjs.at/software/pspdisp.html) (2008-2015), started on the desktop side, keeping the PSP app and its protocol.

The original desktop app was a Delphi program for Windows (a Borland Developer Studio project), with small C and C++ helpers for the USB and the sound loopback.
It was one process: a tray icon and an options window, with a worker thread that streamed to the PSP.
So it only ran on Windows, and it needed Delphi to build.

In which language and toolkit should the new desktop app be, and how should it be split?

## Decision Drivers

- Run on Linux and Windows from one code base.
- Share code with the PSP app, which is in C.
- Serve a PSP as soon as it's plugged in, without a window open.

## Considered Options

- Keep the Delphi code, ported to Free Pascal
- C with GTK 4, as a UI and a daemon

## Decision Outcome

Chosen option: "C with GTK 4, as a UI and a daemon", because it's more stable, and the desktop can share code with the PSP app, which is in C.

The desktop side is two programs in C23, with GLib and GTK 4, built with GCC and make (MinGW through MSYS2 on Windows):
- `pspdisp-daemon` waits for a PSP and streams to it: the virtual display, the sound, and the PSP buttons as a virtual gamepad, keyboard or mouse.
  It has no window and starts at sign-in.
- `pspdisp-ui`, the desktop app, edits the settings and shows what the daemon is doing.
  Closing it doesn't stop the streaming.

GLib gives both programs the key files, the file watching, the sockets and the threads on both OSes, and GTK 4 gives the app its window.

The two programs share:
- The settings folder, with key files in the INI format of the old app: `pspdisp.conf`, the presets and the `.control` files.
  Both write them, under a lock, and the app watches them, so a change made on the PSP and saved by the daemon shows at once.
- A local socket, on which the daemon sends its status about every second, and the app can ask it to stop.

Both run as the user, in the desktop session, and the daemon refuses to run as an administrator.

What depends on the OS is in a connector per platform, picked at compile time, e.g. EVDI and IddCx for the virtual display, PipeWire and WASAPI for the sound.

### Consequences

- Good, because PSPdisp runs on Linux, and on Windows from the same code.
- Good, because the desktop is in the language of the PSP app, so both can compile the same protocol definitions.
- Good, because a PSP is served when it's plugged in, with the desktop app closed.
- Good, because the old `.control` files keep working, as their format didn't change.
- Bad, because there are two programs to install and start, so each OS needs an installer that sets up the autostart of the daemon.
- Bad, because the Windows installer ships GTK, the MSYS2 DLLs it needs and its data.
- Bad, because two programs write the same settings, so each write changes only the keys it's about, under a lock.
- Bad, because the status socket is a small protocol of its own between the two programs.

## Pros and Cons of the Options

### Keep the Delphi code, ported to Free Pascal

- Bad, because it brings a lot of technical conflicts between Windows and Linux.
- Bad, because most of the Delphi app would be rewritten from scratch anyway.
- Bad, because the desktop would stay in another language than the PSP app, so they couldn't share code.

### C with GTK 4, as a UI and a daemon

- Good, because it's more stable.
- Good, because the desktop and the PSP app share code, both in C.
- Neutral, because it's a rewrite of the desktop app from scratch, as the port would mostly be.
