#include <pthread.h>
#include <sched.h>
#include <errno.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Single-threaded pthread shim for the initial WebAssembly build. Thread
 * creation is refused (EAGAIN) so blocking worker handshakes cannot stall the
 * browser; the game falls back to its no-thread paths.
 */

int pthread_attr_init(pthread_attr_t *attr)
{
    (void)attr;
    return 0;
}

int pthread_attr_destroy(pthread_attr_t *attr)
{
    (void)attr;
    return 0;
}

int pthread_attr_setschedparam(pthread_attr_t *attr, const struct sched_param *param)
{
    (void)attr;
    (void)param;
    return 0;
}

int pthread_attr_getschedparam(const pthread_attr_t *attr, struct sched_param *param)
{
    (void)attr;
    (void)param;
    return 0;
}

int pthread_attr_setdetachstate(pthread_attr_t *attr, int detachstate)
{
    (void)attr;
    (void)detachstate;
    return 0;
}

int pthread_attr_getdetachstate(const pthread_attr_t *attr, int *detachstate)
{
    (void)attr;
    if (detachstate != NULL) {
        *detachstate = PTHREAD_CREATE_JOINABLE;
    }
    return 0;
}

int pthread_attr_setstacksize(pthread_attr_t *attr, size_t stacksize)
{
    (void)attr;
    (void)stacksize;
    return 0;
}

int pthread_attr_getstacksize(const pthread_attr_t *attr, size_t *stacksize)
{
    (void)attr;
    if (stacksize != NULL) {
        *stacksize = 0;
    }
    return 0;
}

int pthread_create(pthread_t *tid, const pthread_attr_t *attr,
                   void *(*start)(void *), void *arg)
{
    (void)attr;
    (void)start;
    (void)arg;
    if (tid != NULL) {
        *tid = PTHREAD_NULL;
    }
    return EAGAIN;
}

int pthread_join(pthread_t thread, void **value_ptr)
{
    (void)thread;
    if (value_ptr != NULL) {
        *value_ptr = NULL;
    }
    return 0;
}

int pthread_detach(pthread_t thread)
{
    (void)thread;
    return 0;
}

pthread_t pthread_self(void)
{
    return PTHREAD_NULL;
}

int pthread_mutex_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attr)
{
    (void)mutex;
    (void)attr;
    return 0;
}

int pthread_mutex_destroy(pthread_mutex_t *mutex)
{
    (void)mutex;
    return 0;
}

int pthread_mutex_lock(pthread_mutex_t *mutex)
{
    (void)mutex;
    return 0;
}

int pthread_mutex_trylock(pthread_mutex_t *mutex)
{
    (void)mutex;
    return 0;
}

int pthread_mutex_timedlock(pthread_mutex_t *mutex, const struct timespec *abstime)
{
    (void)mutex;
    (void)abstime;
    return 0;
}

int pthread_mutex_unlock(pthread_mutex_t *mutex)
{
    (void)mutex;
    return 0;
}

int pthread_mutexattr_init(pthread_mutexattr_t *attr)
{
    (void)attr;
    return 0;
}

int pthread_mutexattr_destroy(pthread_mutexattr_t *attr)
{
    (void)attr;
    return 0;
}

int pthread_cond_init(pthread_cond_t *cond, const pthread_condattr_t *attr)
{
    (void)cond;
    (void)attr;
    return 0;
}

int pthread_cond_destroy(pthread_cond_t *cond)
{
    (void)cond;
    return 0;
}

int pthread_cond_wait(pthread_cond_t *cond, pthread_mutex_t *mutex)
{
    (void)cond;
    (void)mutex;
    return 0;
}

int pthread_cond_timedwait(pthread_cond_t *cond, pthread_mutex_t *mutex,
                           const struct timespec *abstime)
{
    (void)cond;
    (void)mutex;
    (void)abstime;
    return 0;
}

int pthread_cond_signal(pthread_cond_t *cond)
{
    (void)cond;
    return 0;
}

int pthread_cond_broadcast(pthread_cond_t *cond)
{
    (void)cond;
    return 0;
}

int pthread_once(pthread_once_t *once_control, void (*init_routine)(void))
{
    if (once_control != NULL && *once_control == 0) {
        *once_control = 1;
        if (init_routine != NULL) {
            init_routine();
        }
    }
    return 0;
}
