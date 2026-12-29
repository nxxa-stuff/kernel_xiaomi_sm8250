#ifndef __KSU_H_KERNEL_COMPAT_419
#define __KSU_H_KERNEL_COMPAT_419

#include <linux/version.h>
#include <linux/sched.h>
#include <linux/fdtable.h>

/* task_work_add() notify argument before TWA_RESUME enum was introduced */
#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 7, 0) && !defined(TWA_RESUME)
#define TWA_RESUME 1
#endif

/* close_fd() was introduced in 5.11, __close_fd() is the internal helper */
#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 11, 0) && LINUX_VERSION_CODE >= KERNEL_VERSION(3, 7, 0)
#ifndef close_fd
#define close_fd(fd) __close_fd(current->files, fd)
#endif
#endif

#endif /* __KSU_H_KERNEL_COMPAT_419 */
