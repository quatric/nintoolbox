/* QuickBMS reads other processes' memory with ptrace(); a browser has no
 * other processes, so every request fails like an unsupported system call. */
#ifndef WASM_SYS_PTRACE_H
#define WASM_SYS_PTRACE_H
#include <errno.h>
enum {
	PTRACE_TRACEME, PTRACE_PEEKTEXT, PTRACE_PEEKDATA, PTRACE_PEEKUSER, PTRACE_POKETEXT,
	PTRACE_POKEDATA, PTRACE_POKEUSER, PTRACE_CONT, PTRACE_KILL, PTRACE_SINGLESTEP,
	PTRACE_GETREGS, PTRACE_SETREGS, PTRACE_GETFPREGS, PTRACE_SETFPREGS, PTRACE_ATTACH,
	PTRACE_DETACH, PTRACE_GETFPXREGS, PTRACE_SETFPXREGS, PTRACE_SYSCALL, PTRACE_SETOPTIONS,
	PTRACE_GETEVENTMSG, PTRACE_GETSIGINFO, PTRACE_SETSIGINFO
};
static inline long ptrace (int request, ...) { (void)request; errno = ENOSYS; return -1; }
#endif
