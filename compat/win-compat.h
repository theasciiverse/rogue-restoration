/*
 * Asciiverse, Windows only: what the games use from POSIX that MinGW's C
 * library lacks, included before every source file (-include), with the
 * stand-in headers in compat/win/ (pwd.h, termios.h, sys/wait.h,
 * arpa/inet.h) on the include path. The games' Windows code (mdport.c)
 * is the Restoration Project's own.
 */
#ifndef AV_WIN_COMPAT_H
#define AV_WIN_COMPAT_H
#ifdef _WIN32
/* bool is C's _Bool, as with ncurses, not PDCurses' unsigned char */
#include <stdbool.h>
#include <io.h>
#include <process.h>
#include <direct.h>
/* conio.h's getch() before PDCurses' getch() macro, which would break it */
#include <conio.h>
#include <curses.h>
/*
 * The games' mdport.c tell old curses (termcap) from newer ones by
 * whether attron is a macro, as in ncurses; in PDCurses it is a function.
 */
#ifndef attron
#define attron(a) wattron(stdscr, (a))
#define attroff(a) wattroff(stdscr, (a))
#endif
/* srogue's wizard password, without echo */
#include <stdio.h>
static char *av_getpass(const char *prompt)
{
	static char buf[128];
	size_t n = 0;
	int c;

	fputs(prompt, stderr);
	while ((c = _getch()) != '\r' && c != '\n' && c != EOF) {
		if (c == '\b') {
			if (n > 0)
				n--;
		} else if (n + 1 < sizeof buf)
			buf[n++] = (char)c;
	}
	buf[n] = '\0';
	fputs("\n", stderr);
	return buf;
}
#define getpass(p) av_getpass(p)
/* srogue: the C library's 48-bit generator, as POSIX defines it */
static unsigned long long av_rand48_x = 0x1234abcd330eULL;
static void av_srand48(long seed)
{
	av_rand48_x = ((unsigned long long)(unsigned long)seed << 16 | 0x330e) & 0xffffffffffffULL;
}
static long av_lrand48(void)
{
	av_rand48_x = (av_rand48_x * 0x5deece66dULL + 0xb) & 0xffffffffffffULL;
	return (long)(av_rand48_x >> 17);
}
#define srand48(s) av_srand48(s)
#define lrand48() av_lrand48()
/* srogue shows sbrk(0) in two messages about memory; Windows has none */
#define sbrk(n) 0
#define setenv(name, value, overwrite) _putenv_s((name), (value))
/* one player, no user ids */
#define getuid() 0
#define getgid() 0
#define geteuid() 0
#define getegid() 0
#define setuid(u) 0
#define setgid(g) 0
#endif
#endif
