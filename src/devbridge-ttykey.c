/* devbridge-ttykey TTY CODE down|up
 *
 * Pushes one key into a console's input queue (TIOCSTI), for a game that reads
 * its keys from the console in mediumraw mode - Onion's RetroArch, through its
 * SDL 1.2. On the Miyoo Mini family the buttons come from a polled gpio-keys
 * driver that re-reports the real button state every 10-20 ms, so a press
 * written into its event node is undone by the next poll whatever the hold:
 * games saw 12-19 ms taps and missed most of them (2026-11-26). Bytes in the
 * console's queue are not touched by the driver.
 *
 * Exits 3 without pushing anything when the console is not in mediumraw mode
 * (a menu that reads the event node itself), so the caller can fall back. */
#include <fcntl.h>
#include <linux/kd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

int main(int argc, char **argv)
{
	if (argc != 4) {
		fprintf(stderr, "usage: %s TTY CODE down|up\n", argv[0]);
		return 2;
	}
	int code = atoi(argv[2]);
	if (code <= 0 || code > 127) return 2;
	int fd = open(argv[1], O_RDWR);
	if (fd < 0) { perror(argv[1]); return 1; }
	int mode = -1;
	if (ioctl(fd, KDGKBMODE, &mode) < 0 || mode != K_MEDIUMRAW) return 3;
	char c = (char)(code | (strcmp(argv[3], "up") ? 0 : 0x80));
	if (ioctl(fd, TIOCSTI, &c) < 0) { perror("TIOCSTI"); return 1; }
	return 0;
}
