/*
 * Force-included into wit (quatric/wiimms-iso-tools-plus) for its WebAssembly
 * build in build-wasm.sh.  wit's dclib reassigns stdout/stderr (pager, output
 * capture), which musl declares const, and asks terminfo for the colour count,
 * which a browser doesn't have.
 */
#ifndef WIT_COMPAT_H
#define WIT_COMPAT_H 1
#if defined(__EMSCRIPTEN__) && !defined(__ASSEMBLER__) && !defined(__cplusplus)
#include <stdio.h>

// stdout/stderr as plain variables (starting as the real streams). Code that
// "redirects" them affects fprintf(stdout, ...) but not printf(); good enough
// for the pager and capture paths, which a web worker never takes anyway.
#undef stdout
#undef stderr
__attribute__((weak)) FILE *wasm_stdout_lv = 0, *wasm_stderr_lv = 0;
static inline FILE **wasm_stdout_ref (void)
{
	if (!wasm_stdout_lv)
		wasm_stdout_lv = stdout;
	return &wasm_stdout_lv;
}
static inline FILE **wasm_stderr_ref (void)
{
	if (!wasm_stderr_lv)
		wasm_stderr_lv = stderr;
	return &wasm_stderr_lv;
}
#define stdout (*wasm_stdout_ref ())
#define stderr (*wasm_stderr_ref ())

// no terminfo: report "unknown terminal", which dclib takes as no colours
__attribute__((weak)) int setupterm (char *term, int fildes, int *errret)
{
	(void)term, (void)fildes;
	if (errret)
		*errret = -1;
	return -1;
}
__attribute__((weak)) int tigetnum (char *capname)
{
	(void)capname;
	return -1;
}

#endif
#endif
