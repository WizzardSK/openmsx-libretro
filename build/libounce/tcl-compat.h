/* Forced into Tcl's sources for the Switch 2 (libounce, newlib): what its
 * Unix port expects and newlib leaves out. */
#include <sys/types.h>
#include <errno.h>

/* newlib has strlcpy: fake-rfc2553.c must not define its own */
#define HAVE_STRLCPY 1

/* no device files there: file copy fails on them, as without permission */
static inline int mknod(const char *path, mode_t mode, dev_t dev)
{
	(void)path; (void)mode; (void)dev;
	errno = ENOSYS;
	return -1;
}
