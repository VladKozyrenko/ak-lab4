// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>
#include <linux/errno.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("IO-33 Kozyrenko Vladyslav");
MODULE_DESCRIPTION("Hello world module with parameter and ktime list");

static unsigned int hello_count = 1;
module_param(hello_count, uint, 0444);
MODULE_PARM_DESC(hello_count, "How many times to print 'Hello, world!' (default=1)");

struct hello_event {
	struct list_head list;
	ktime_t time;
};

static LIST_HEAD(hello_event_list);

static int __init hello_init(void)
{
	unsigned int i;

	if (hello_count == 0 || (hello_count >= 5 && hello_count <= 10))
		pr_warn("hello: hello_count=%u (warning case), continuing\n", hello_count);

	if (hello_count > 10) {
		pr_err("hello: hello_count=%u is too large, refusing to load\n", hello_count);
		return -EINVAL;
	}

	for (i = 0; i < hello_count; i++) {
		struct hello_event *ev;

		ev = kmalloc(sizeof(*ev), GFP_KERNEL);
		if (!ev)
			return -ENOMEM;

		ev->time = ktime_get();
		list_add_tail(&ev->list, &hello_event_list);

		pr_info("Hello, world!\n");
	}

	return 0;
}

static void __exit hello_exit(void)
{
	struct hello_event *ev, *tmp;

	list_for_each_entry_safe(ev, tmp, &hello_event_list, list) {
		s64 ns = ktime_to_ns(ev->time);

		pr_info("hello: event time = %lld ns\n", ns);
		list_del(&ev->list);
		kfree(ev);
	}

	pr_info("Goodbye, world!\n");
}

module_init(hello_init);
module_exit(hello_exit);

