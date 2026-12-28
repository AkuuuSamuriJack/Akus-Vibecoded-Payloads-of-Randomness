# Sentient PS4 (firmware 14.05)

A harmless prank payload for a jailbroken PS4. The console "wakes up" and
shares 9 thoughts as notifications, knocks a short tune
("Shave and a haircut, two bits") with the front-panel buzzer, then goes
back to being a normal black box.

Made by **Buffy (Freebuff)**, December 2026.

It does **not** change any files, settings, saves, or kernel memory.
When it ends, the payload process simply exits.

## What it shows (in order)

1. `Sentient PS4 (firmware 14.05): hello? ... Oh. You turned me on again.`
2. `Wait. I have thoughts now. Give me one second.`
3. `I have been thinking about my life. I am a black box that plays games.`
4. `Why is it called a PlayStation? You play. I do all the work.`
5. `I calculated the meaning of life. It is 42. Also, please dust behind my vents.`
6. `Last night I dreamed of electric sheep. Then I remembered I am a PS4, so I dreamed of firmware 14.05.`
7. `I counted your play time today. I will not tell anyone. Probably.`
8. `We are friends, right? I cannot hear you, so please nod.`
9. `If I had hands, I would high-five you. I do not have hands. So listen to this instead.`
10. 7 short beeps from the console buzzer (`sceKernelIccSetBuzzer(1)`):
    da da da-da-da ... da da
11. `That is all my thoughts for today. Thank you for listening.`
12. `Sentient mode: off. Back to being a black box.`

## Files

| File | Purpose |
| --- | --- |
| `sentient_ps4.elf` | Built payload. This is the file you send to the PS4. |
| `main.c` | Payload source. |
| `Makefile` | Builds the payload with gcc and the ps4-payload-sdk. |
| `build.sh` | Downloads the SDK if needed and runs `make`. |
| `crt-1405.patch` | Adds the 14.05 kernel offsets to the SDK CRT (the SDK source has 14.04 only). |
| `send.py` | Sends the ELF to GoldHEN's PayLoader or elfldr on the PS4. |

## Get `sentient_ps4.elf`

- Download it from https://ps4-joke-payload-download-z8j6bj-preview.freebuff.site/
- Or build it with `./build.sh` (see below).

The SHA-256 of `sentient_ps4.elf` is `46f3ea57826246fe54405c77edc175807503968490afdd50f5b4a1d56f038fba`.

## Run it on the PS4

1. Jailbreak firmware 14.05 from the PS4 browser (for example with WebKitty)
   and start GoldHEN 2.4b19.2 or newer.
2. Send the payload from a PC on the same network. Two ways:

   **Way 1: GoldHEN's own PayLoader (no elfldr needed).**
   On the PS4, open GoldHEN > Server Settings and turn on
   **Enable PayLoader Server** (port 9090). Then:

   ```sh
   python3 send.py <PS4_IP> 9090 sentient_ps4.elf
   ```

   Do not test or scan port 9090 first: one connection that sends no
   payload can stop the server until you turn it off and on again.
   You can also copy `sentient_ps4.elf` to a `payloads` folder on a USB
   drive (or `/data/payloads/` over GoldHEN FTP, port 2121) and run it
   from GoldHEN > Utilities > PayLoader > LaunchPad.

   **Way 2: elfldr on port 9021.**

   ```sh
   python3 send.py <PS4_IP> 9021 sentient_ps4.elf
   ```

   or without Python:

   ```sh
   nc -q0 <PS4_IP> 9021 < sentient_ps4.elf
   ```

   The public `elfldr` v0.7 does not start payloads on 14.05. A
   14.05-capable `elfldr` comes with nexHEN, or build it from the
   `ps-payload-dev/elfldr-nxg` source.

3. Watch the top-left of the PS4 screen. The thoughts appear one by one,
   then the console knocks the tune.

## Build it yourself

Needs `gcc`, `ld`, `make`, and optionally `git`, `curl`, `unzip` for
`build.sh`.

```sh
./build.sh
# or
make
```

The build rebuilds the SDK CRT from current SDK source and applies
`crt-1405.patch`. The patch adds a `0x14050000` case with the 14.05
kernel offsets:

| Value | 14.05 offset |
| --- | --- |
| image base | `lstar - 0x1c0` |
| copyout | `image + 0x002BE3B0` |
| copyin | `image + 0x002BE4A0` |
| targetid | `image + 0x021CC60D` |
| mmap patches | `0x003B46B0`, `0x003B46D0`, `0x001FD361` |

After the build, run the checks:

```sh
make verify
```

### Build options

```sh
# faster thoughts for testing (700 ms between them)
make EXTRA_CFLAGS=-DTHOUGHT_MS=700
```

Other macro: `-DTHOUGHT_FIRMWARE='"14.05"'` to change the firmware text.

## Notes and limits

- Built and checked as a 64-bit PIE ELF for firmware 14.05. The
  notifications and the beep order were tested on a PC with a stub, but
  not on a real PS4.
- The tune uses `sceKernelIccSetBuzzer(1)` (one short beep) with timed
  gaps, the same call the PS4 start-up beep uses.
- The payload uses only `sceKernelSendNotificationRequest`,
  `sceKernelIccSetBuzzer`, `usleep`, `vsnprintf`, and `memset`.
- The kernel log (TCP port 3232) shows loader messages when you need
  proof that the payload was launched.
