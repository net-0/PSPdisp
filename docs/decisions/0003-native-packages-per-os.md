---
status: accepted
date: 2026-11-15
---

# Native packages per OS

## Context and Problem Statement

The old desktop app had an NSIS installer for Windows, which installed the app, its display driver, its SideShow driver and a tool to copy the PSP app to the memory stick.
All of them are replaced by the new desktop app (see [ADR-0001](0001-desktop-app-in-c-and-gtk-to-support-linux.md)) and its virtual display (see [ADR-0002](0002-virtual-display-for-linux-and-windows-10.md)).

The new desktop app needs more than its programs:
- On Linux, a udev rule that gives the PSP, `/dev/uinput` and `/dev/uhid` to the user at the computer, the EVDI module loaded at boot, and the autostart entry of the daemon.
- On Windows, the drivers of the virtual display and of the virtual gamepad, the certificate they're signed with, and GTK with its data.

How should PSPdisp be installed on each OS?

## Decision Drivers

- Install the system files the daemon needs, so it runs as the user.
- Get the dependencies from the system (e.g. GTK, EVDI) where it has them.
- Update and remove cleanly, stopping the running daemons first.

## Considered Options

- Native packages per OS: a .deb, an RPM, a PKGBUILD, and an Inno Setup installer
- Flatpak or AppImage on Linux
- Keep the NSIS installer of the old app on Windows

## Decision Outcome

Chosen option: "Native packages per OS: a .deb, an RPM, a PKGBUILD, and an Inno Setup installer", because they install the system files the daemon needs, which sandboxed and portable formats can't, and the package managers bring the dependencies.

Each package installs the same files, in the way of its system:
- The .deb for Debian and its derivatives (e.g. Ubuntu), the RPM for Fedora, and a PKGBUILD for Arch Linux, which makepkg builds into a package.
- The Inno Setup installer for Windows, which also removes the old desktop app installed by NSIS, and its settings if asked.

Once installed, the udev rule applies and the EVDI module loads without a restart, and the daemon starts for the users signed in to a desktop.

### Consequences

- Good, because PSPdisp works once installed, with no step by hand.
- Good, because the package managers bring the dependencies, and update and remove PSPdisp as any other package.
- Good, because the old desktop app is removed by the Windows installer, so both don't run at once.
- Bad, because there are four packages to keep in step, each with its own format and scripts.
- Bad, because the distributions outside the Debian, Fedora and Arch families have no package, so PSPdisp is built from source there.
- Bad, because the Windows installer ships its own copy of GTK, as Windows has none.

## Pros and Cons of the Options

### Native packages per OS: a .deb, an RPM, a PKGBUILD, and an Inno Setup installer

- Good, because they install the udev rule, the EVDI module loaded at boot and the drivers.
- Good, because the package managers bring the dependencies.
- Bad, because there's one package per family of distributions.

### Flatpak or AppImage on Linux

- Good, because one package runs on most distributions.
- Bad, because they can't install a udev rule or load a kernel module, so the daemon couldn't reach the PSP, `/dev/uhid` or EVDI as the user.

### Keep the NSIS installer of the old app on Windows

- Good, because it already existed.
- Bad, because it installed the old app and its drivers, all replaced, so it would be rewritten anyway.
