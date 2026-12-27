#include <errno.h>
#include <stddef.h>
#include <sys/types.h>

void _exit(int status)
{
    (void)status;

#ifdef TT_EBREAK_QUIT
    __asm__ volatile ("ebreak");
#endif // TT_EBREAK_QUIT
    for (;;);
}

int unlink(char* path)
{
    (void)path;
    errno = ENOENT;
    return -1;
}

int rename(const char* oldpath, const char* newpath)
{
    (void)oldpath;
    (void)newpath;
    errno = ENOENT;
    return -1;
}

int open(const char* path, int flags, ...)
{
    (void)path;
    (void)flags;
    errno = ENOENT;
    return -1;
}

ssize_t read(int fd, void* buf, size_t count)
{
    (void)fd;
    (void)buf;
    (void)count;
    errno = EBADF;
    return -1;
}

ssize_t write(int fd, const void* data, size_t count)
{
    (void)fd;
    (void)data;
    (void)count;
    errno = EBADF;
    return -1;
}

off_t lseek(int fd, off_t offset, int whence)
{
    (void)fd;
    (void)offset;
    (void)whence;
    errno = EBADF;
    return -1;
}

int close(int fd)
{
    (void)fd;
    errno = EBADF;
    return -1;
}

