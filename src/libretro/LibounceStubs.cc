// Switch 2 (libounce): POSIX functions that Tcl's Unix port calls and
// newlib declares but libounce doesn't have. There are no users, groups,
// processes or special files there; each call fails as on a system that
// refuses it.
#ifdef __SWITCH2__

#include <cerrno>
#include <grp.h>
#include <pwd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <termios.h>
#include <unistd.h>

extern "C" {

uid_t getuid() { return 0; }
uid_t geteuid() { return 0; }
struct passwd* getpwnam(const char*) { errno = ENOENT; return nullptr; }
struct passwd* getpwuid(uid_t) { errno = ENOENT; return nullptr; }
struct group* getgrnam(const char*) { errno = ENOENT; return nullptr; }
struct group* getgrgid(gid_t) { errno = ENOENT; return nullptr; }
int chown(const char*, uid_t, gid_t) { errno = ENOSYS; return -1; }
mode_t umask(mode_t) { return 022; }
int mkfifo(const char*, mode_t) { errno = ENOSYS; return -1; }
int pipe(int*) { errno = ENOSYS; return -1; }
int execvp(const char*, char* const*) { errno = ENOSYS; return -1; }

// no serial ports (build/libounce/include/sys/termios.h)
int tcgetattr(int, struct termios*) { errno = ENOTTY; return -1; }
int tcsetattr(int, int, const struct termios*) { errno = ENOTTY; return -1; }
int tcflush(int, int) { errno = ENOTTY; return -1; }
int cfsetispeed(struct termios*, speed_t) { return 0; }
int cfsetospeed(struct termios*, speed_t) { return 0; }

}

#endif
