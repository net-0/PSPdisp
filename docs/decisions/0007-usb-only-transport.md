---
status: accepted
date: 2026-11-27
---

# USB-only transport

## Context and Problem Statement

The PSP app and the desktop app had two links: USB, and WLAN, where the PSP joins the wireless network and connects to the desktop over TCP.

WLAN has less bandwidth and more latency than USB, so fewer frames and slower controls.
The WLAN of the PSP is old and insecure: at best, with ARK4, it joins a network by 802.11b with WPA2.
On top of it, the protocol sends the password and the frames in clear, so anyone on the network can read them.

Over WLAN, what the PSP brings to the computer (e.g. the gamepad, see [ADR-0004](0004-dualshock-4-gamepad.md)) can only be virtual devices the desktop makes, which need a driver of PSPdisp on Windows and a udev rule on Linux.
Over USB, the PSP can be those devices itself, which the OS drives as any plugged one.

Should PSPdisp keep both links, or only USB?

## Decision Drivers

- The bandwidth and the latency of the link, for the frame rate and the controls.
- The security of the link, and of the network the PSP joins.
- The PSP as USB devices the OS drives, instead of virtual devices the desktop makes.

## Considered Options

- Keep USB and WLAN, as the original app
- USB only

## Decision Outcome

Chosen option: "USB only", because USB has more bandwidth and less latency, nothing goes over the network, and the PSP can be USB devices of its own instead of virtual ones.

The PSP app and the desktop only link by USB, and the WLAN mode, its settings and its Windows Firewall rule are gone.
The Windows installer removes the firewall rule that older versions added.

WLAN may come back later, in a decision that supersedes this one, but today USB only is the better link for PSPdisp in many aspects.

### Consequences

- Good, because the frames come at a higher rate, and the controls with less latency.
- Good, because nothing of the desktop goes over the network, so there's no password to set nor firewall rule to add.
- Good, because the PSP can be USB devices of its own (e.g. the gamepad), instead of virtual devices the desktop makes.
- Good, because the PSP app and the desktop have a single link to maintain.
- Bad, because the PSP has to be plugged to the computer by a cable.
- Bad, because the users of the WLAN mode have to switch to USB.

## Pros and Cons of the Options

### Keep USB and WLAN, as the original app

- Good, because the PSP can be used away from the computer, without a cable.
- Bad, because WLAN has less bandwidth and more latency than USB.
- Bad, because the PSP joins the network by 802.11b with WPA2 at best, and the protocol sends the password and the frames in clear.
- Bad, because a new protocol with encryption would only fix the clear text, not the bandwidth, the latency, nor the old WLAN of the PSP.
- Bad, because what the PSP brings to the computer can only be virtual devices the desktop makes.
- Bad, because each feature has to work over both links, in the PSP app and the desktop.

### USB only

- Good, because USB has more bandwidth and less latency than WLAN.
- Good, because nothing goes over the network.
- Good, because the PSP can be USB devices the OS drives, instead of virtual ones.
- Bad, because the PSP needs a cable to the computer.
