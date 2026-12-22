/* Asciiverse, Windows only: no password database; getpwuid() finds no
   one, so the games take the name from the environment or ask. */
#ifndef AV_PWD_H
#define AV_PWD_H
struct passwd {
	char *pw_name;
	char *pw_passwd;
	int pw_uid;
	int pw_gid;
	char *pw_gecos;
	char *pw_dir;
	char *pw_shell;
};
static struct passwd *av_no_passwd(void) { return 0; }
#define getpwuid(uid) av_no_passwd()
#define getpwnam(name) av_no_passwd()
#endif
