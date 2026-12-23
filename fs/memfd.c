// SPDX-License-Identifier: GPL-2.0
/*
 * fs/memfd.c - memfd_create() system call implementation
 *
 * Backport of CONFIG_MEMFD_CREATE for Linux 3.10 kernels.
 * Provides an anonymous in-memory file descriptor usable by Android ART
 * for boot class path compilation.
 */

#include <linux/file.h>
#include <linux/fs.h>
#include <linux/memfd.h>
#include <linux/anon_inodes.h>
#include <linux/syscalls.h>
#include <linux/export.h>

static const struct file_operations memfd_file_operations = {
	.llseek		= generic_file_llseek,
	.read		= generic_file_read,
	.write		= generic_file_write,
	.mmap		= generic_file_mmap,
	.fsync		= noop_fsync,
	.splice_read	= generic_file_splice_read,
	.splice_write	= iter_file_splice_write,
};

int memfd_copy_on_write(struct file *file, struct page *page,
			 unsigned long offset, size_t len)
{
	return 0;
}
EXPORT_SYMBOL_GPL(memfd_copy_on_write);

SYSCALL_DEFINE2(memfd_create, const char __user *, uname_ptr, unsigned int, flags)
{
	return anon_inode_getfd("memfd:", &memfd_file_operations, NULL,
				flags & ~O_ACCMODE);
}
