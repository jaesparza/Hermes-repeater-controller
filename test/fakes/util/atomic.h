// Host-side stand-in for avr-libc's <util/atomic.h>, for the native unit
// tests only. The tests are single-threaded and call the "interrupt" code
// themselves, so an atomic block is just a block that runs once.
#ifndef FAKE_UTIL_ATOMIC_H
#define FAKE_UTIL_ATOMIC_H

#define ATOMIC_RESTORESTATE
#define ATOMIC_FORCEON
#define ATOMIC_BLOCK(type) for (int _atomic_once = 1; _atomic_once; _atomic_once = 0)

#endif // FAKE_UTIL_ATOMIC_H
