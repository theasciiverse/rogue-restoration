/* Asciiverse, Windows only: the console has no termios. srogue reads the
   erase and kill characters from it; they are Backspace and Ctrl-U. */
#ifndef AV_TERMIOS_H
#define AV_TERMIOS_H
#include <string.h>
#define NCCS 32
#define VERASE 2
#define VKILL 3
struct termios {
	unsigned int c_iflag, c_oflag, c_cflag, c_lflag;
	unsigned char c_cc[NCCS];
};
static int av_tcgetattr(int fd, struct termios *t)
{
	(void)fd;
	memset(t, 0, sizeof *t);
	t->c_cc[VERASE] = 8;
	t->c_cc[VKILL] = 21;
	return 0;
}
#define tcgetattr(fd, t) av_tcgetattr((fd), (t))
#define tcsetattr(fd, how, t) 0
#endif
