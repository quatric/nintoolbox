/* Force-included (-include) in the legacy PowerPC build: what Mac OS X 10.3/10.4's libc lacks but the tools use.
   The implementations are in legacy-mac-compat.c. */
#ifndef LEGACY_MAC_COMPAT_H
#define LEGACY_MAC_COMPAT_H
#ifndef __ASSEMBLER__
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#ifdef __cplusplus
extern "C" {
#endif
size_t strnlen(const char *s, size_t max);
void *memmem(const void *hay, size_t hlen, const void *needle, size_t nlen);
ssize_t getline(char **line, size_t *cap, FILE *f);
FILE *open_memstream(char **buf, size_t *size);
#ifndef AT_FDCWD
#define AT_FDCWD (-100)
#endif
int utimensat(int dirfd, const char *path, const struct timespec ts[2], int flags);
extern long legacy_timezone;   /* seconds west of UTC, standard time */
#ifdef __cplusplus
}
#else
/* 10.4's stdin/stdout/stderr are addresses (&__sF[n]), but the tools assign to them (pager and output redirection) */
extern FILE *legacy_stdin, *legacy_stdout, *legacy_stderr;
#undef stdin
#undef stdout
#undef stderr
#define stdin legacy_stdin
#define stdout legacy_stdout
#define stderr legacy_stderr
#endif
#endif
#endif
