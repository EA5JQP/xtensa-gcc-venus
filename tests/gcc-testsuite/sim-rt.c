// SPDX-FileCopyrightText: 2026 ea5jqp
// SPDX-License-Identifier: GPL-3.0-or-later
//
// newlib system calls for the GCC testsuite in Cadence's simulator (xt-run).
// The tests are compiled against this toolchain's newlib, as real programs
// are, and linked with Cadence's startup code (crt1-sim, vectors, HAL) but
// not Cadence's C library. This toolchain's newlib leaves the system calls
// and abort to the application (defconfig): these make them simulator
// calls (SIMCALL; a2 = number, a3.. = arguments, return a2, errno a3).

#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/times.h>
#include <unistd.h>


enum {
    SYS_exit = 1, SYS_read = 3, SYS_write = 4, SYS_open = 5, SYS_close = 6,
    SYS_unlink = 10, SYS_lseek = 19,
};

static int
simcall(int nr, int a, int b, int c)
{
    register int a2 __asm__("a2") = nr;
    register int a3 __asm__("a3") = a;
    register int a4 __asm__("a4") = b;
    register int a5 __asm__("a5") = c;
    __asm__ volatile("simcall" : "+a"(a2), "+a"(a3) : "a"(a4), "a"(a5) : "memory");
    if (a3)
        errno = a3;
    return a2;
}

void
_exit(int status)
{
    for (;;)
        simcall(SYS_exit, status, 0, 0);
}

// SIGABRT's exit status, as on a host
void
abort(void)
{
    _exit(128 + SIGABRT);
}

int _read(int fd, void *buf, size_t n) { return simcall(SYS_read, fd, (int)buf, n); }
int _write(int fd, const void *buf, size_t n) { return simcall(SYS_write, fd, (int)buf, n); }
int _close(int fd) { return simcall(SYS_close, fd, 0, 0); }
off_t _lseek(int fd, off_t off, int whence) { return simcall(SYS_lseek, fd, off, whence); }
int _unlink(const char *path) { return simcall(SYS_unlink, (int)path, 0, 0); }

// The simulator's open flags (Cadence's xtensa/simcall-fcntl.h) differ from
// newlib's in O_CREAT, O_TRUNC and O_EXCL.
int
_open(const char *path, int flags, int mode)
{
    int f = flags & 3;
    if (flags & O_APPEND) f |= 0x008;
    if (flags & O_CREAT) f |= 0x100;
    if (flags & O_TRUNC) f |= 0x200;
    if (flags & O_EXCL) f |= 0x400;
    return simcall(SYS_open, (int)path, f, mode);
}

// The host's struct stat doesn't match newlib's: everything is a
// character device, the standard streams terminals.
int
_fstat(int fd, struct stat *st)
{
    (void)fd;
    st->st_mode = S_IFCHR;
    st->st_blksize = 0;
    return 0;
}

// newlib is built with SIGNAL_PROVIDED: signal and raise are the
// application's. Bare metal, no hardware exception becomes a signal
// (gcc,signal_suppress in xtensa-sim.exp); raise calls the handler or ends
// the program as the default action would.
static _sig_func_ptr handlers[NSIG];

_sig_func_ptr
signal(int sig, _sig_func_ptr handler)
{
    if (sig <= 0 || sig >= NSIG) {
        errno = EINVAL;
        return SIG_ERR;
    }
    _sig_func_ptr old = handlers[sig];
    handlers[sig] = handler;
    return old ? old : SIG_DFL;
}

int
raise(int sig)
{
    if (sig <= 0 || sig >= NSIG) {
        errno = EINVAL;
        return -1;
    }
    _sig_func_ptr h = handlers[sig];
    if (h == SIG_IGN)
        return 0;
    if (h == SIG_DFL || h == 0)
        _exit(128 + sig);
    handlers[sig] = SIG_DFL;
    h(sig);
    return 0;
}

int _isatty(int fd) { return fd <= 2; }
int _getpid(void) { return 1; }

int
_kill(int pid, int sig)
{
    if (pid == 1)
        return raise(sig);
    errno = EINVAL;
    return -1;
}

int
_gettimeofday(struct timeval *tv, void *tz)
{
    (void)tz;
    tv->tv_sec = 0;
    tv->tv_usec = 0;
    return 0;
}

clock_t
_times(struct tms *t)
{
    t->tms_utime = t->tms_stime = t->tms_cutime = t->tms_cstime = 0;
    return 0;
}

int
_link(const char *old, const char *new)
{
    (void)old; (void)new;
    errno = EMLINK;
    return -1;
}

int
_stat(const char *path, struct stat *st)
{
    (void)path;
    st->st_mode = S_IFREG;
    return 0;
}

// Heap: from the end of BSS up to _heap_sentry (Cadence's linker scripts).
extern char _end, _heap_sentry;

void *
_sbrk(ptrdiff_t incr)
{
    static char *brk = &_end;
    char *old = brk;
    if (incr > &_heap_sentry - brk) {
        errno = ENOMEM;
        return (void *)-1;
    }
    brk += incr;
    return old;
}

// Called by crt1-sim in place of Cadence's C library's: environment,
// destructors (_fini, by newlib's exit) and constructors (_init).
extern char **environ;

void
__clibrary_init(int argc, char **argv, char **envp, void (*init)(void), void (*fini)(void))
{
    (void)argc; (void)argv;
    environ = envp;
    if (fini)
        atexit(fini);
    if (init)
        init();
}

// Only for cores other than 0 (crt1-sim).
void _init_reent_bss(void) {}
