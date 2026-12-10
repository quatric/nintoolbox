/* What Mac OS X 10.3/10.4's libc lacks that nintoolbox uses; see legacy-mac-compat.h. Built without that header. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/time.h>

FILE *legacy_stdin, *legacy_stdout, *legacy_stderr;
long legacy_timezone;

__attribute__((constructor)) static void legacy_init(void)
{
    legacy_stdin = &__sF[0];
    legacy_stdout = &__sF[1];
    legacy_stderr = &__sF[2];
    /* standard-time offset: the smaller UTC offset of January and July (tm_gmtoff is seconds east of UTC) */
    time_t now = time(NULL);
    struct tm tm = *localtime(&now);
    tm.tm_mon = 0; tm.tm_mday = 1;
    time_t jan = mktime(&tm);
    long off1 = localtime(&jan)->tm_gmtoff;
    tm.tm_mon = 6;
    time_t jul = mktime(&tm);
    long off2 = localtime(&jul)->tm_gmtoff;
    legacy_timezone = -(off1 < off2 ? off1 : off2);
}

size_t strnlen(const char *s, size_t max)
{
    const char *e = memchr(s, 0, max);
    return e ? (size_t)(e - s) : max;
}

void *memmem(const void *hay, size_t hlen, const void *needle, size_t nlen)
{
    const char *h = hay;
    if (!nlen) return (void *)hay;
    while (hlen >= nlen) {
        const char *p = memchr(h, *(const char *)needle, hlen - nlen + 1);
        if (!p) return NULL;
        if (!memcmp(p, needle, nlen)) return (void *)p;
        hlen -= (size_t)(p + 1 - h);
        h = p + 1;
    }
    return NULL;
}

ssize_t getline(char **line, size_t *cap, FILE *f)
{
    size_t n = 0;
    int c;
    if (!*line || !*cap) { *cap = 128; *line = malloc(*cap); if (!*line) return -1; }
    while ((c = getc(f)) != EOF) {
        if (n + 2 > *cap) {
            char *p = realloc(*line, *cap * 2);
            if (!p) return -1;
            *line = p; *cap *= 2;
        }
        (*line)[n++] = (char)c;
        if (c == '\n') break;
    }
    if (!n) return -1;
    (*line)[n] = 0;
    return (ssize_t)n;
}

struct memstream { char **buf; size_t *size; size_t len, cap; char *data; };

static int ms_write(void *cookie, const char *p, int n)
{
    struct memstream *m = cookie;
    if (m->len + (size_t)n + 1 > m->cap) {
        size_t cap = m->cap ? m->cap : 64;
        while (cap < m->len + (size_t)n + 1) cap *= 2;
        char *d = realloc(m->data, cap);
        if (!d) return -1;
        m->data = d; m->cap = cap;
    }
    memcpy(m->data + m->len, p, (size_t)n);
    m->len += (size_t)n;
    m->data[m->len] = 0;
    *m->buf = m->data;
    *m->size = m->len;
    return n;
}

static int ms_close(void *cookie) { free(cookie); return 0; }

FILE *open_memstream(char **buf, size_t *size)
{
    struct memstream *m = calloc(1, sizeof *m);
    if (!m) return NULL;
    m->buf = buf; m->size = size;
    m->data = malloc(64); m->cap = 64;
    if (!m->data) { free(m); return NULL; }
    m->data[0] = 0;
    *buf = m->data; *size = 0;
    FILE *f = funopen(m, NULL, ms_write, NULL, ms_close);
    if (!f) { free(m->data); free(m); }
    return f;
}

int utimensat(int dirfd, const char *path, const struct timespec ts[2], int flags)
{
    struct timeval tv[2];
    (void)dirfd; (void)flags;
    tv[0].tv_sec = ts[0].tv_sec; tv[0].tv_usec = ts[0].tv_nsec / 1000;
    tv[1].tv_sec = ts[1].tv_sec; tv[1].tv_usec = ts[1].tv_nsec / 1000;
    return utimes(path, tv);
}
