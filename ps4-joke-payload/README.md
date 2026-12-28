# PS4 to PS5 Converter (WORKING) (firmware 14.05)

This payload turns your PS4 into a PS5.

Made by AkuuuSamuriJack and Buffy (Freebuff).

## Files

| File | Purpose |
| --- | --- |
| `ps4 to ps5 converter (WORKING).elf` | Built payload. This is the file you send to the PS4. |
| `main.c` | Payload source. |
| `Makefile` | Builds the payload with gcc and the ps4-payload-sdk. |
| `build.sh` | Downloads the SDK if needed and runs `make`. |
| `crt-1405.patch` | Adds the 14.05 kernel offsets to the SDK CRT (the SDK source has 14.04 only). |
| `send.py` | Sends the ELF to GoldHEN's PayLoader or elfldr on the PS4. |

## Get `ps4 to ps5 converter (WORKING).elf`

- Download it from https://ps4-joke-payload-download-z8j6bj-preview.freebuff.site/
  or from GitHub Pages (after it is turned on): https://akuuusamurijack.github.io/Akus-Vibecoded-Payloads-of-Randomness/
- Or build it with `./build.sh` (see below).

The SHA-256 of `ps4 to ps5 converter (WORKING).elf` is `47b99c74441637a3fba36dcf8b7f560421341edc00ee746e18be83e45fd9d59e`.

## Run it on the PS4

1. Jailbreak firmware 14.05 from the PS4 browser (for example with WebKitty)
   and start GoldHEN 2.4b19.2 or newer.
2. Send the payload from a PC on the same network. Two ways:

   **Way 1: GoldHEN's own PayLoader (no elfldr needed).**
   On the PS4, open GoldHEN > Server Settings and turn on
   **Enable PayLoader Server** (port 9090). Then:

   ```sh
   python3 send.py <PS4_IP> 9090 "ps4 to ps5 converter (WORKING).elf"
   ```

   Do not test or scan port 9090 first: one connection that sends no
   payload can stop the server until you turn it off and on again.
   You can also copy the ELF to a `payloads` folder on a USB drive
   (or `/data/payloads/` over GoldHEN FTP, port 2121) and run it
   from GoldHEN > Utilities > PayLoader > LaunchPad.

   **Way 2: elfldr on port 9021.**

   ```sh
   python3 send.py <PS4_IP> 9021 "ps4 to ps5 converter (WORKING).elf"
   ```

   or without Python:

   ```sh
   nc -q0 <PS4_IP> 9021 < "ps4 to ps5 converter (WORKING).elf"
   ```

   The official `elfldr` v0.7 (GitHub releases, Brewology) and the
   `elfldr` in WebKitty are older builds and do not start payloads on
   14.05. A 14.05-capable `elfldr` comes with nexHEN (it starts one on
   port 9021 by itself), or build it from the `ps-payload-dev/elfldr-nxg`
   source (it uses `ps-payload-dev/lib-ptrace`, which added 14.05 on
   Dec 18, 2026). There is no standalone 14.05 `elfldr` release yet.

3. Watch the top-left of the PS4 screen.

You can run it again without a reboot: just start elfldr again if it is no
longer running and resend the file.

## Build it yourself

Needs `gcc`, `ld`, `make`, and optionally `git`, `curl`, `unzip` for
`build.sh`.

```sh
./build.sh
# or
make
```

`./build.sh` uses the SDK copy in `../.ps4-sdk/` (already downloaded here).
On a clean machine it downloads the ps4-payload-sdk release zip (v0.9)
and the current SDK source. Tools you need: `gcc`, `ld`, `make`
(plus `git`, `curl`, `unzip` for `build.sh`). Clang and lld are not
needed.

After the build, run the checks:

```sh
make verify
```

It checks the ELF header, the entry point (`_start`), the needed
libraries, the libkernel calls, the embedded text, and that the CRT
source has the 14.x offsets.

The CRT (`crt1.o`) is rebuilt from the current SDK source, because the
v0.9 release zip predates the 13.52+ firmware offsets and its payloads
die before `main()` on newer firmware. The SDK source has the
14.00 / 14.02 / 14.04 offsets only. Its scan fallback for newer firmware
is broken (it always rejects the targetid), so the build copies the CRT
sources and applies `crt-1405.patch`. The patch adds a `0x14050000`
case with the 14.05 kernel offsets:

| Value | 14.05 offset |
| --- | --- |
| image base | `lstar - 0x1c0` |
| copyout | `image + 0x002BE3B0` |
| copyin | `image + 0x002BE4A0` |
| targetid | `image + 0x021CC60D` |
| mmap patches | `0x003B46B0`, `0x003B46D0`, `0x001FD361` |

The build links `build/crt1.o` (the rebuilt CRT with the 14.05 patch), not the
old `crt1.o` from the SDK zip. `make verify` checks that the final ELF contains
the 14.05 kernel case.

These offsets come from the community 14.05 tables (Al-Azif's
ps4-payload-sdk commit "Add 14.05 support" and ps4debug-NG v1.3.5).
The payload itself is linked with gcc, so clang and lld are not needed.

The earlier build linked the wrong `crt1.o` (the old one from the SDK zip,
which has no 13.52+ offsets), so it exited before `main()` on 14.05. That is
fixed now.

### Build options

```sh
# change the firmware text
make EXTRA_CFLAGS='-DJOKE_FIRMWARE="14.05"'
```

Other tuning macros are in `main.c`.

## Notes and limits

- Built and verified here as an ELF (entry point `_start`, PIE, dynamic
  links to `libkernel_web.sprx` and `libSceLibcInternal.sprx`, like the
  SDK hello-world sample). I could not run it on a real PS4 in this
  environment.
- The payload works on any firmware the SDK CRT supports, not only 14.05.
- GoldHEN's BinLoader on port 9090 takes the old kernel `.bin` format.
  You do not need that here. On 14.05, payloads are ELF files loaded by
  elfldr (port 9021) or by the GoldHEN payloader page.
- If nothing happens at all on 14.02+, the payload build and the loader
  are the two things to check:
  - The ELF must be built with the patched CRT. An old build (before
    `crt-1405.patch`) exits before `main()` on 14.05. GoldHEN issue #439
    ("launched, but does not run" on 14.02) has the same symptom, and
    happens when the payload is built with an old CRT.
  - Try GoldHEN's PayLoader on port 9090 first (see above). If that
    fails, use a 14.05-capable `elfldr` on port 9021. GoldHEN's own
    launcher can report "launched" without running the ELF on 14.02+;
    the public `elfldr` v0.7 cannot start payloads on 14.05 either.
- The kernel log (TCP port 3232) shows loader messages when you need
  proof that the payload was launched.
