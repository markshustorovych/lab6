#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/printk.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include <linux/bug.h>

MODULE_AUTHOR("IO-33 Student");
MODULE_DESCRIPTION("Lab 6 Task 1");
MODULE_LICENSE("Dual BSD/GPL");

static uint howmany = 1;
module_param(howmany, uint, 0444);
MODULE_PARM_DESC(howmany, "Number of times to print Hello, World!");

struct hello_data {
	struct list_head list;
	ktime_t time;
};

static LIST_HEAD(hello_list_head);

static int __init hello_init(void)
{
	int i;
	struct hello_data *data;

	BUG_ON(howmany > 10);

	if (howmany == 0 || (howmany >= 5 && howmany <= 10))
		pr_warn("WARNING: howmany is %u\n", howmany);

	for (i = 0; i < howmany; i++) {
		if (i == 2) {
			data = NULL;
		} else {
			data = kmalloc(sizeof(*data), GFP_KERNEL);
		}

		data->time = ktime_get();
		list_add_tail(&data->list, &hello_list_head);
		pr_emerg("Hello, world!\n");
	}

	return 0;
}

static void __exit hello_exit(void)
{
	struct hello_data *data, *tmp;
	list_for_each_entry_safe(data, tmp, &hello_list_head, list) {
		pr_info("Time: %lld ns\n", ktime_to_ns(data->time));
		list_del(&data->list);
		kfree(data);
	}
}

module_init(hello_init);
module_exit(hello_exit);
