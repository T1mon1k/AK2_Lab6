// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include <linux/errno.h>
#include <linux/bug.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("IO-35 Spivak Artem");
MODULE_DESCRIPTION("Hello module with uint parameter and time list (BUG_ON version)");
MODULE_VERSION("3.0");

static unsigned int count = 1;
module_param(count, uint, 0644);
MODULE_PARM_DESC(count, "How many times to print 'Hello, world!' (default 1)");

struct hello_item {
	struct list_head link;
	ktime_t time_start;
};

static LIST_HEAD(records_head);

static int __init hello_init(void)
{
	unsigned int i;

	if (count == 0 || (count >= 5 && count <= 10))
		pr_warn("Hello: count=%u (carefully, warning range)\n", count);

	BUG_ON(count > 10);

	for (i = 0; i < count; i++) {

		struct hello_item *it;

		if (count == 7 && i == 4) {
			pr_warn("Hello: FORCING kmalloc() failure at i=%u\n", i);
			it = NULL;
		} else {
			it = kmalloc(sizeof(*it), GFP_KERNEL);
		}

		it->time_start = ktime_get();
		list_add_tail(&it->link, &records_head);

		pr_info("Hello, world! (%u/%u)\n", i + 1, count);
	}

	return 0;
}

static void __exit hello_exit(void)
{
	struct hello_item *it, *tmp;

	list_for_each_entry_safe(it, tmp, &records_head, link) {
		long long ns = (long long)ktime_to_ns(it->time_start);

		pr_info("Hello: time = %lld ns\n", ns);

		list_del(&it->link);
		kfree(it);
	}

	pr_info("Hello: module unloaded\n");
}

module_init(hello_init);
module_exit(hello_exit);
