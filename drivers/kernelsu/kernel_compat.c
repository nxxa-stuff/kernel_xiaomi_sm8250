// SPDX-License-Identifier: GPL-2.0
#include <linux/version.h>
#include <linux/fs.h>
#include <linux/dcache.h>
#include <linux/errno.h>
#include <linux/uaccess.h>
#include <linux/mount.h>

/*
 * path_mount() was added in 5.9. On older kernels (including 4.19) provide a
 * weak fallback implemented on top of do_mount() + set_fs(KERNEL_DS).
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 9, 0)
__weak int path_mount(const char *dev_name, struct path *path,
		      const char *type_page, unsigned long flags, void *data_page)
{
	char buf[384] = { 0 };
	char *realpath;
	mm_segment_t old_fs;
	long ret;

	/* -1 on the size as implicit null termination as we zero init the thing */
	realpath = d_path(path, buf, sizeof(buf) - 1);
	if (!(realpath && realpath != buf))
		return -ENOENT;

	old_fs = get_fs();
	set_fs(KERNEL_DS);
	ret = do_mount(dev_name, (const char __user *)realpath, type_page, flags, data_page);
	set_fs(old_fs);
	return ret;
}
#endif
