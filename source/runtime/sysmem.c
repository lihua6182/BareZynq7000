#include <errno.h>
#include <stddef.h>
#include <stdint.h>

extern uint32_t __heap_start__;
extern uint32_t __heap_end__;

void* _sbrk(ptrdiff_t incr) {
    static uintptr_t heap_end;
    uintptr_t prev;

    if (heap_end == 0U) {
        heap_end = (uintptr_t)&__heap_start__;
    }

    if ((incr >= 0 && (uintptr_t)incr > (uintptr_t)&__heap_end__ - heap_end) ||
        (incr < 0 && 0U - (uintptr_t)incr > heap_end - (uintptr_t)&__heap_start__)) {
        errno = ENOMEM;
        return (void*)-1;
    }

    prev = heap_end;
    heap_end += incr;
    return (void*)prev;
}
