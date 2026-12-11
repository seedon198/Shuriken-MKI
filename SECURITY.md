# Security Policy

SHURIKEN Mk.I is an open hardware-hacking and radio-exploration tool. This policy
covers vulnerabilities in **this firmware and its tooling** — not the devices,
cards, or networks you point it at.

## Reporting a vulnerability

Please report security issues **privately**. Do not open a public issue for a
vulnerability.

- Preferred: use GitHub's **"Report a vulnerability"** button under the
  repository's **Security** tab (Private Vulnerability Reporting).
- Alternative: contact the maintainer through [hwdojo.com](https://www.hwdojo.com).

Include, where you can:

- affected version or commit,
- a description of the issue and its impact,
- steps to reproduce or a proof of concept,
- any suggested fix.

## What to expect

- Acknowledgement of your report within a reasonable time.
- An honest assessment of whether it's in scope and how it will be handled.
- Credit in the release notes once a fix ships, if you'd like it.

Because this is a hobbyist / pre-release project maintained in spare time, there
is no formal SLA. Reports are handled on a best-effort basis.

## Scope

**In scope**

- Memory-safety and logic bugs in the firmware or the desktop emulator.
- Issues in the build/CI scripts under `scripts/`.
- Flaws that let the device misbehave in ways its documentation says it won't
  (for example, transmitting while the boot-volatile TX-unlock is off).

**Out of scope**

- The *intended* capabilities of the tool. This project ships radio and RFID
  features (sub-GHz, LoRa, NFC, 2.4 GHz, IR, and research into a gated Wi-Fi
  deauth app). That these exist is by design, not a vulnerability.
- Misuse of the tool against systems you do not own or have permission to test
  — see **Responsible use** below and in the README.
- Vulnerabilities in third-party libraries; report those upstream.

## Responsible use

This project is for **authorized** security testing, education, and research.
Only operate it against devices, cards, and networks you own or have explicit
permission to test. Radio regulations differ by country — check which
frequencies and power levels you may transmit on before you do. Transmit
features are gated behind a TX-unlock toggle that resets off on every boot.

You are responsible for complying with the laws that apply to you. The authors
accept no liability for misuse.
