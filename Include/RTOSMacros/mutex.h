#ifndef __RTOSM_MUTEX
#define __RTOSM_MUTEX

#define OS_ACQUIRE(mutex, time) osMutexAcquire(mutex, time)
#define OS_RELEASE(mutex) osMutexRelease(mutex)

#endif /* __RTOSM_MUTEX */
