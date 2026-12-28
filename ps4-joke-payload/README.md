# PS4 Joke Payload (firmware 14.05)

A prank payload for a jailbroken PS4. It shows 19 fake "hacking"
notifications for about 45 seconds, then plays 24 beeps with the console's
real front-panel buzzer and shows one last notification: **I ps4 your ps4**.

It does **not** change any files, settings, saves, or kernel memory.
When it ends, the payload process simply exits.

## What it shows (in order)

1. `PS4 Joke Payload 14.05: starting...`
2. `Firmware check: 14.05 detected. New features found: 0.`
3. `Hacking your PS4... done. Wait, that was the browser's job.`
4. `Cleaning your browser history...` / `Removed 4,217 entries. You're welcome.`
5. `Freeing disk space on your 500 GB drive...` / `Freed 0 bytes. Your games are still 80 GB each.`
6. `Downloading 500 free games... 4% / 37% / 71% / 100%`
7. `Download complete: 500 games installed.` / `Wait... all 500 are demos. Sorry.`
8. `Installing 16 GB more RAM...` / `Done. Your PS4 now has 24 GB of RAM. (It does not.)`
9. `Unlocking PS5 mode...` / `PS5 mode failed: PS4 detected. Sony says: buy a PS5.`
10. `Overclocking GPU to 10 TFLOPS...` / `Done. Actual speed: the same. Your fan just got louder.`
11. 24 short beeps from the console buzzer (`sceKernelIccSetBuzzer(1)` every 300 ms)
12. `I ps4 your ps4`

## Files

| File | Purpose |
| --- | --- |
| `joke_payload.elf.gz` | Built payload, gzip-compressed (19 KB). Unpack it to get `joke_payload.elf`, the file you send to the PS4. |
| `main.c` | Payload source. |
| `Makefile` | Builds the payload with gcc and the ps4-payload-sdk. |
| `build.sh` | Downloads the SDK if needed and runs `make`. |
| `crt-1405.patch` | Adds the 14.05 kernel offsets to the SDK CRT (the SDK source has 14.04 only). |
| `send.py` | Sends the ELF to elfldr on the PS4 (port 9021). |

## Get `joke_payload.elf`

Pick one:

- Unpack `joke_payload.elf.gz`: `gzip -d joke_payload.elf.gz` (on Windows: `tar -xf joke_payload.elf.gz`, or use 7-Zip).
- Download it from https://ps4-joke-payload-download-z8j6bj-preview.freebuff.site/
- Build it with `./build.sh` (see below).

The SHA-256 of `joke_payload.elf` is `47b99c74441637a3fba36dcf8b7f560421341edc00ee746e18be83e45fd9d59e`.

## Run it on the PS4

1. Jailbreak firmware 14.05 from the PS4 browser (for example with WebKitty)
   and start GoldHEN 2.4b19.2 or newer.
2. Send the payload from a PC on the same network. Two ways:

   **Way 1: GoldHEN's own PayLoader (no elfldr needed).**
   On the PS4, open GoldHEN > Server Settings and turn on
   **Enable PayLoader Server** (port 9090). Then:

   ```sh
   python3 send.py <PS4_IP> 9090 joke_payload.elf
   ```

   Do not test or scan port 9090 first: one connection that sends no
   payload can stop the server until you turn it off and on again.
   You can also copy `joke_payload.elf` to a `payloads` folder on a USB
   drive (or `/data/payloads/` over GoldHEN FTP, port 2121) and run it
   from GoldHEN > Utilities > PayLoader > LaunchPad.

   **Way 2: elfldr on port 9021.**

   ```sh
   python3 send.py <PS4_IP> 9021 joke_payload.elf
   ```

   or without Python:

   ```sh
   nc -q0 <PS4_IP> 9021 < joke_payload.elf
   ```

   The official `elfldr` v0.7 (GitHub releases, Brewology) and the
   `elfldr` in WebKitty are older builds and do not start payloads on
   14.05. A 14.05-capable `elfldr` comes with nexHEN (it starts one on
   port 9021 by itself), or build it from the `ps-payload-dev/elfldr-nxg`
   source (it uses `ps-payload-dev/lib-ptrace`, which added 14.05 on
   Dec 18, 2026). There is no standalone 14.05 `elfldr` release yet.

3. Watch the top-left of the PS4 screen. The notifications appear one by one,
   then the console beeps 24 times and shows the last message.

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
libraries, the libkernel calls, the joke text, and that the CRT source
has the 14.x offsets.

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
# speed up the notifications for testing (1000 ms between them)
make EXTRA_CFLAGS=-DJOKE_STEP_MS=1000
```

```sh
# change the beep count / gap
make EXTRA_CFLAGS='-DJOKE_BEEPS=40 -DJOKE_BEEP_GAP_MS=250'
```

Other macro: `-DJOKE_FIRMWARE='"14.05"'` to change the firmware text.

## Notes and limits

- Built and verified here as an ELF (entry point `_start`, PIE, dynamic
  links to `libkernel_web.sprx` and `libSceLibcInternal.sprx`, like the
  SDK hello-world sample). I could not run it on a real PS4 in this
  environment. The toast logic itself was tested on the host with a stub
  `sceKernelSendNotificationRequest`.
- The beeps use `sceKernelIccSetBuzzer(1)` from libkernel. This is the
  same hardware buzzer that plays the start-up beep. Value 1 is a short
  beep (the values were confirmed on PS5 hardware: 1 short, 2 error
  tone, 3 long). I did not test the beep on a real PS4. If it does not
  beep, your loader's process may be blocked from the ICC call, or the
  console is muted (PS4 has no mute option for this beep, so the loader
  is the likely cause).
- The payload uses only `sceKernelSendNotificationRequest`,
  `sceKernelIccSetBuzzer`, `usleep`, `vsnprintf`, and `memset`. It works
  on any firmware the SDK CRT supports, not only 14.05.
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
