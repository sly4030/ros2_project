#include <stdio.h>
#include <errno.h>
#include <stddef.h>

extern char _heap_start, _heap_end;
void *_sbrk(ptrdiff_t increment)
{
    static char *current;
    if (!current) current = &_heap_start;
    if (increment < 0 || increment > &_heap_end - current) {
        errno = ENOMEM;
        return (void *)-1;
    }
    char *previous = current;
    current += increment;
    return previous;
}

/* newlib printf uses _write, while Keil uses fputc directly. */
int _write(int fd, char *buffer, int length)
{
    (void)fd;
    for (int i = 0; i < length; ++i) fputc(buffer[i], stdout);
    return length;
}
