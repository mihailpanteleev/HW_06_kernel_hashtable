#define pr_fmt(fmt) KBUILD_MODNAME ": main: " fmt

#include <linux/module.h>
#include <linux/init.h>

#include "main.h"
#include "build.h"


MODULE_LICENSE("GPL");
MODULE_AUTHOR("M.Panteleev");
MODULE_DESCRIPTION("OTUS course Linux kernel development: HW 6: kernel hashtable + binary search");
MODULE_VERSION("0.0.1");


struct bucket_search_ctx ctx = {};

unsigned int array_size = 1024;
module_param(array_size, uint, S_IRUGO);

static int __init ht_init(void) 
{
	if (array_size == 0) {
		pr_warn("ERROR array_size == 0\n");
		return -EINVAL;
	}
	if (array_size > 0xFFFFFFFF) {
		pr_warn("ERROR array_size > 0xFFFFFFFF\n");
		return -EINVAL;
	}

	hash_init(ctx.htable);

	ctx.array_size = array_size;

	int ret = build_table();
	if (ret != BS_OK) {
		pr_warn("failed to build_table()\n");
		return ret;
	}
	
	pr_info("%s: array_size=%d bucket_count=%u\n", __FUNCTION__, ctx.array_size, (1<<NUM_BUCKETS_BITS));
	return 0;
} 
module_init(ht_init);


static void __exit ht_exit(void) 
{
	pr_info("%s\n", __FUNCTION__);
	clean_table();
}
module_exit(ht_exit);
