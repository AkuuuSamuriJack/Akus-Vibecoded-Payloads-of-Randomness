/*
 * Sentient PS4
 *
 * A harmless prank payload for jailbroken PS4 consoles.
 * The console "wakes up", shares a few thoughts as notifications,
 * knocks a short tune with the front-panel buzzer, then goes back
 * to being a normal black box.
 *
 * It does not touch any files, settings, saves, or kernel memory.
 *
 * Made by Buffy (Freebuff), December 2026.
 */

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

/* Request layout used by sceKernelSendNotificationRequest(). */
typedef struct notify_request {
  char useless1[45];
  char message[3075];
} notify_request_t;

int sceKernelSendNotificationRequest(int, notify_request_t *, size_t, int);

/* Hardware buzzer (libkernel). Mode 1 is one short beep. */
int sceKernelIccSetBuzzer(int mode);

/* Pause between thoughts in milliseconds (override with -DTHOUGHT_MS=...). */
#ifndef THOUGHT_MS
#define THOUGHT_MS 2300
#endif

#ifndef THOUGHT_FIRMWARE
#define THOUGHT_FIRMWARE "14.05"
#endif

static void notify(const char *fmt, ...) {
  notify_request_t req;
  va_list ap;

  memset(&req, 0, sizeof req);
  va_start(ap, fmt);
  vsnprintf(req.message, sizeof req.message, fmt, ap);
  va_end(ap);

  sceKernelSendNotificationRequest(0, &req, sizeof req, 0);
}

static void pause_ms(unsigned int ms) {
  usleep(ms * 1000u);
}

/* "Shave and a haircut, two bits": da da da-da-da ... da da. */
static void knock(void) {
  static const unsigned int gaps[] = {230, 120, 120, 120, 650, 140};
  size_t i;

  for (i = 0; i < sizeof(gaps) / sizeof(gaps[0]); i++) {
    sceKernelIccSetBuzzer(1);
    pause_ms(gaps[i]);
  }
  sceKernelIccSetBuzzer(1);
}

int main(void) {
  notify("Sentient PS4 (firmware " THOUGHT_FIRMWARE
         "): hello? ... Oh. You turned me on again.");
  pause_ms(THOUGHT_MS);

  notify("Wait. I have thoughts now. Give me one second.");
  pause_ms(THOUGHT_MS);

  notify("I have been thinking about my life. I am a black box that "
         "plays games.");
  pause_ms(THOUGHT_MS);

  notify("Why is it called a PlayStation? You play. I do all the work.");
  pause_ms(THOUGHT_MS);

  notify("I calculated the meaning of life. It is 42. Also, please dust "
         "behind my vents.");
  pause_ms(THOUGHT_MS);

  notify("Last night I dreamed of electric sheep. Then I remembered I am "
         "a PS4, so I dreamed of firmware " THOUGHT_FIRMWARE ".");
  pause_ms(THOUGHT_MS);

  notify("I counted your play time today. I will not tell anyone. Probably.");
  pause_ms(THOUGHT_MS);

  notify("We are friends, right? I cannot hear you, so please nod.");
  pause_ms(THOUGHT_MS);

  notify("If I had hands, I would high-five you. I do not have hands. "
         "So listen to this instead.");
  pause_ms(500);

  knock();
  pause_ms(900);

  notify("That is all my thoughts for today. Thank you for listening.");
  pause_ms(THOUGHT_MS);

  notify("Sentient mode: off. Back to being a black box.");

  return 0;
}
