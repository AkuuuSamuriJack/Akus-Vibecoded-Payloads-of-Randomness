/*
 * PS4 Joke Payload
 *
 * A harmless prank payload for jailbroken PS4 consoles.
 * It shows a series of fake "hacking" notifications, then beeps the
 * console a lot with the hardware buzzer and shows one last message.
 *
 * It does not touch any files, settings, or kernel memory.
 * Works on any firmware supported by the loader (built and
 * tested for the build here with the 14.x SDK offsets).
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

/* Delay between notifications in milliseconds (override with -DJOKE_STEP_MS=...). */
#ifndef JOKE_STEP_MS
#define JOKE_STEP_MS 2400
#endif

/* How many beeps to play and the pause between them (override with
 * -DJOKE_BEEPS=... and -DJOKE_BEEP_GAP_MS=...). */
#ifndef JOKE_BEEPS
#define JOKE_BEEPS 24
#endif

#ifndef JOKE_BEEP_GAP_MS
#define JOKE_BEEP_GAP_MS 300
#endif

#ifndef JOKE_FIRMWARE
#define JOKE_FIRMWARE "14.05"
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

int main(void) {
  static const char *progress[] = {"4%", "37%", "71%", "100%"};
  size_t i;

  notify("PS4 Joke Payload " JOKE_FIRMWARE ": starting...");
  pause_ms(JOKE_STEP_MS);

  notify("Firmware check: " JOKE_FIRMWARE " detected. New features found: 0.");
  pause_ms(JOKE_STEP_MS);

  notify("Hacking your PS4... done. Wait, that was the browser's job.");
  pause_ms(JOKE_STEP_MS);

  notify("Cleaning your browser history...");
  pause_ms(JOKE_STEP_MS);
  notify("Removed 4,217 entries. You're welcome.");
  pause_ms(JOKE_STEP_MS);

  notify("Freeing disk space on your 500 GB drive...");
  pause_ms(JOKE_STEP_MS);
  notify("Freed 0 bytes. Your games are still 80 GB each.");
  pause_ms(JOKE_STEP_MS);

  for (i = 0; i < sizeof(progress) / sizeof(progress[0]); i++) {
    notify("Downloading 500 free games... %s", progress[i]);
    pause_ms(JOKE_STEP_MS);
  }
  notify("Download complete: 500 games installed.");
  pause_ms(JOKE_STEP_MS);
  notify("Wait... all 500 are demos. Sorry.");
  pause_ms(JOKE_STEP_MS);

  notify("Installing 16 GB more RAM...");
  pause_ms(JOKE_STEP_MS);
  notify("Done. Your PS4 now has 24 GB of RAM. (It does not.)");
  pause_ms(JOKE_STEP_MS);

  notify("Unlocking PS5 mode...");
  pause_ms(JOKE_STEP_MS);
  notify("PS5 mode failed: PS4 detected. Sony says: buy a PS5.");
  pause_ms(JOKE_STEP_MS);

  notify("Overclocking GPU to 10 TFLOPS...");
  pause_ms(JOKE_STEP_MS);
  notify("Done. Actual speed: the same. Your fan just got louder.");
  pause_ms(800);

  /* Beep a ton with the console's real front-panel buzzer. */
  for (i = 0; i < JOKE_BEEPS; i++) {
    sceKernelIccSetBuzzer(1);
    pause_ms(JOKE_BEEP_GAP_MS);
  }

  notify("I ps4 your ps4");

  return 0;
}
