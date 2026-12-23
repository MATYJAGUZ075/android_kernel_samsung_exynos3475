#ifndef _LINUX_MEMFD_H
#define _LINUX_MEMFD_H

#include <linux/file.h>
#include <linux/fs.h>

struct memfd_ops {
	int (*fill)(struct file *file, void __user *buf, size_t count, loff_t *ppos);
};

extern const struct file_operations memfd_file_operations;

int memfd_copy_on_write(struct file *file, struct page *page,
			 unsigned long offset, size_t len);

#endif /* _LINUX_MEMFD_H */
