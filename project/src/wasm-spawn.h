/*
 * Process spawning for the WebAssembly build (make SYSTEM=wasm), force-included
 * into every C file there.  A browser has no fork()/exec(), so the usual
 *
 *	pid = fork(); if (!pid) { ...; execv(tool, argv); _Exit(127); } waitpid(pid, ...)
 *
 * runs the "child" inline: fork() saves the cwd and fds 0-2 and returns 0,
 * execv() runs the tool to completion in a fresh WebAssembly instance (another
 * web worker, see web/site/runner.js and web/wasm/spawn.js), restores the cwd
 * and fds and longjmp()s back into fork(), which then returns a fake pid that
 * waitpid() reports the exit code for.  system() and popen() split their
 * command line like a shell (quotes, redirections to /dev/null) and do the same.
 * Every tool lives in /nt/bin, which is on PATH.
 */

#ifndef WASM_SPAWN_H
#define WASM_SPAWN_H 1
#if defined(__EMSCRIPTEN__) && !defined(__cplusplus) && !defined(__ASSEMBLER__)

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <pthread.h>

// Not <sys/wait.h>: in musl it pulls in <signal.h>, whose si_ptr/si_value
// macros clash with ordinary variable names in dclib.
pid_t waitpid (pid_t pid, int *status, int options);

// From <emscripten/proxying.h>, which can't be included here: it pulls in
// <stdbool.h>, whose bool macro breaks dclib's own bool type.
typedef struct em_proxying_queue em_proxying_queue;
typedef struct em_proxying_ctx em_proxying_ctx;
em_proxying_queue *emscripten_proxy_get_system_queue (void);
int emscripten_proxy_sync_with_ctx (em_proxying_queue *q, pthread_t target_thread,
	void (*func) (em_proxying_ctx *, void *), void *arg);
pthread_t emscripten_main_runtime_thread_id (void);

typedef struct wasm_spawn_req
{
	char *const *argv; // NULL-terminated; argv[0] names the tool
	const char *cwd;
	int code;	   // exit code, 127 if there is no such tool
	unsigned char *out; // the tool's stdout and stderr, malloc()ed by spawn.js
	int out_len;
	unsigned char *err;
	int err_len;
} wasm_spawn_req;

// web/wasm/spawn.js: runs on the main runtime thread, finishes CTX when done
void wasm_spawn_js (em_proxying_ctx *ctx, wasm_spawn_req *req);

static void wasm_spawn_on_main (em_proxying_ctx *ctx, void *arg)
{
	wasm_spawn_js (ctx, (wasm_spawn_req *)arg);
}

static void wasm_write_all (int fd, const unsigned char *p, int n)
{
	while (n > 0)
	{
		const ssize_t w = write (fd, p, n);
		if (w <= 0)
			break;
		p += w;
		n -= (int)w;
	}
}

// Run ARGV to completion.  Its stdout goes to *OUT (malloc()ed) if OUT is set,
// else to fd 1; its stderr goes to fd 2 unless DROP_ERR.
static int wasm_run (char *const argv[], unsigned char **out, int *out_len, int drop_err)
{
	char cwd[PATH_MAX];
	wasm_spawn_req req = { argv, getcwd (cwd, sizeof (cwd)) ? cwd : "/", 127, 0, 0, 0, 0 };
	fflush (0);
	if (!emscripten_proxy_sync_with_ctx (emscripten_proxy_get_system_queue (),
		    emscripten_main_runtime_thread_id (), wasm_spawn_on_main, &req))
		return 127;
	if (out)
	{
		*out = req.out;
		*out_len = req.out_len;
	}
	else
	{
		wasm_write_all (1, req.out, req.out_len);
		free (req.out);
	}
	if (!drop_err)
		wasm_write_all (2, req.err, req.err_len);
	free (req.err);
	return req.code;
}

//--- fork() + exec*() + waitpid()

static jmp_buf wasm_fork_jb;
static int wasm_fork_fd[3] = { -1, -1, -1 };
static char wasm_fork_cwd[PATH_MAX];
static int wasm_fork_code;
static int wasm_fork_child; // between fork() and the exec()/exit() that ends the "child"

static pid_t wasm_fork_begin (void)
{
	wasm_fork_child = 1;
	if (!getcwd (wasm_fork_cwd, sizeof (wasm_fork_cwd)))
		strcpy (wasm_fork_cwd, "/");
	for (int i = 0; i < 3; i++)
		wasm_fork_fd[i] = dup (i);
	return 0; // continue as the "child"
}

static pid_t wasm_fork_end (void)
{
	return 0x4000; // the "child" ran and exited; this is its pid
}

static void wasm_fork_restore (void)
{
	wasm_fork_child = 0;
	fflush (0);
	for (int i = 0; i < 3; i++)
		if (wasm_fork_fd[i] >= 0)
		{
			dup2 (wasm_fork_fd[i], i);
			close (wasm_fork_fd[i]);
			wasm_fork_fd[i] = -1;
		}
	if (chdir (wasm_fork_cwd))
		; // the directory was removed meanwhile: nothing better to do
}

// Like exec() of a program that isn't there: fail with ENOENT, so the caller's
// fallback runs (e.g. wbmsx's built-in BMS interpreter when QuickBMS is absent).
static int wasm_exec_missing (const char *path)
{
	char p[PATH_MAX];
	if (!strchr (path, '/'))
		snprintf (p, sizeof (p), "/nt/bin/%s", path), path = p;
	return access (path, X_OK) != 0;
}

static int wasm_execv (const char *path, char *const argv[])
{
	if (wasm_exec_missing (path))
		return errno = ENOENT, -1;
	int n = 0;
	while (argv[n])
		n++;
	char **av = calloc (n + 1, sizeof (*av));
	if (!av)
		return errno = ENOMEM, -1;
	memcpy (av, argv, n * sizeof (*av));
	av[0] = (char *)path;
	wasm_fork_code = wasm_run (av, 0, 0, 0);
	free (av);
	wasm_fork_restore ();
	longjmp (wasm_fork_jb, 1);
}

static int wasm_execlp (const char *file, const char *arg, ...)
{
	char *av[64];
	int n = 0;
	if (arg) {
		av[n++] = (char *)arg;
		va_list ap;
		va_start (ap, arg);
		while (n < 63 && (av[n] = va_arg (ap, char *)))
			n++;
		va_end (ap);
	}
	av[n] = 0;
	return wasm_execv (file, av);
}

// exit() in the "child" ends just the child: back into fork(), like exec does.
static void wasm_exit (int code)
{
	if (!wasm_fork_child)
		exit (code);
	wasm_fork_code = code;
	wasm_fork_restore ();
	longjmp (wasm_fork_jb, 1);
}

static pid_t wasm_waitpid (pid_t pid, int *status, int options)
{
	(void)options;
	if (status)
		*status = (wasm_fork_code & 0xff) << 8; // WIFEXITED, WEXITSTATUS = code
	return pid;
}

//--- system() + popen()

// Split CMD like /bin/sh into AV (at most MAX-1 words, NULL-terminated), in
// BUF.  Redirections are dropped; *QUIET is set if stdout goes to /dev/null.
static int wasm_split (const char *cmd, char *buf, char **av, int max, int *quiet, int *quiet_err)
{
	int n = 0;
	*quiet = *quiet_err = 0;
	while (*cmd)
	{
		while (*cmd == ' ' || *cmd == '\t')
			cmd++;
		if (!*cmd)
			break;
		char *word = buf;
		char q = 0;
		for (; *cmd && (q || (*cmd != ' ' && *cmd != '\t')); cmd++)
		{
			if (q && *cmd == q)
				q = 0;
			else if (!q && (*cmd == '"' || *cmd == '\''))
				q = *cmd;
			else if (*cmd == '\\' && q != '\'' && cmd[1])
				*buf++ = *++cmd;
			else
				*buf++ = *cmd;
		}
		*buf++ = 0;
		if (!strcmp (word, "2>&1"))
			*quiet_err = *quiet;
		else if (!strncmp (word, "2>", 2))
			*quiet_err = 1;
		else if (*word == '>' || !strncmp (word, "1>", 2))
			*quiet = 1;
		else if (n < max - 1)
			av[n++] = word;
	}
	av[n] = 0;
	return n;
}

static int wasm_rm_rf (const char *path)
{
	struct stat st;
	if (lstat (path, &st))
		return 0;
	if (S_ISDIR (st.st_mode))
	{
		DIR *d = opendir (path);
		if (d)
		{
			struct dirent *e;
			while ((e = readdir (d)))
				if (strcmp (e->d_name, ".") && strcmp (e->d_name, ".."))
				{
					char sub[PATH_MAX];
					snprintf (sub, sizeof (sub), "%s/%s", path, e->d_name);
					wasm_rm_rf (sub);
				}
			closedir (d);
		}
		return rmdir (path);
	}
	return unlink (path);
}

static int wasm_system (const char *cmd)
{
	if (!cmd)
		return 1; // a "shell" is available
	char *buf = malloc (strlen (cmd) + 1), *av[256];
	if (!buf)
		return -1;
	int quiet, quiet_err, code = 0;
	const int n = wasm_split (cmd, buf, av, 256, &quiet, &quiet_err);
	if (n && !strcmp (av[0], "rm"))
	{
		for (int i = 1; i < n; i++)
			if (*av[i] != '-')
				code |= wasm_rm_rf (av[i]) != 0;
	}
	else if (n)
	{
		unsigned char *out = 0;
		int len = 0;
		code = wasm_run (av, quiet ? &out : 0, &len, quiet_err);
		free (out);
	}
	free (buf);
	return (code & 0xff) << 8;
}

static int wasm_popen_code;

static FILE *wasm_popen (const char *cmd, const char *mode)
{
	if (*mode != 'r')
		return errno = ENOSYS, (FILE *)0;
	char *buf = malloc (strlen (cmd) + 1), *av[256];
	if (!buf)
		return 0;
	int quiet, quiet_err;
	unsigned char *out = 0;
	int len = 0;
	FILE *f = 0;
	if (wasm_split (cmd, buf, av, 256, &quiet, &quiet_err))
	{
		wasm_popen_code = wasm_run (av, &out, &len, quiet_err);
		char path[64];
		static int seq;
		snprintf (path, sizeof (path), "/tmp/.wasm-popen-%d", ++seq);
		FILE *w = fopen (path, "wb");
		if (w)
		{
			fwrite (out, 1, len, w);
			fclose (w);
			f = fopen (path, "rb");
			unlink (path);
		}
		free (out);
	}
	free (buf);
	return f;
}

static int wasm_pclose (FILE *f)
{
	if (!f) return -1;
	fclose (f);
	return (wasm_popen_code & 0xff) << 8;
}

#define fork() (setjmp (wasm_fork_jb) ? wasm_fork_end () : wasm_fork_begin ())
#define execv wasm_execv
#define execvp wasm_execv
#define execlp wasm_execlp
#define waitpid wasm_waitpid
#define exit(code) wasm_exit (code)
#define _exit(code) wasm_exit (code)
#define _Exit(code) wasm_exit (code)
#define system wasm_system
#define popen wasm_popen
#define pclose wasm_pclose

#endif // __EMSCRIPTEN__ && !__cplusplus
#endif // WASM_SPAWN_H
