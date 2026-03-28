#define pr_fmt(fmt) KBUILD_MODNAME ": main: " fmt

#include <linux/module.h>
#include <linux/init.h>
#include <linux/random.h>

#include "main.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("M.Panteleev");
MODULE_DESCRIPTION("OTUS course Linux kernel development: HW 6: kernel hashtable + binary search");
MODULE_VERSION("0.0.1");

struct bucket_search_ctx mod_ctx = {};

unsigned int array_size = 1024;
module_param(array_size, uint, S_IRUGO);

unsigned int num_buckets_bits = 6;
module_param(num_buckets_bits, uint, S_IRUGO);

static int __init ht_init(void) 
{
	pr_info("%s\n", __FUNCTION__);
	if (array_size == 0) {
		pr_warn("ERROR array_size == 0\n");
		return -EINVAL;
	}
	if (array_size > 0xFFFFFFFF) {
		pr_warn("ERROR array_size > 0xFFFFFFFF\n");
		return -EINVAL;
	}
	if ((num_buckets_bits == 0) || (num_buckets_bits > 16)) {
		pr_warn("ERROR num_buckets_bits == 0 OR num_buckets_bits > 16\n");
		return -EINVAL;
	}

	mod_ctx.array_size = array_size;
	mod_ctx.num_buckets_bits = num_buckets_bits;

	if (array_size <= 0xFF) {
		for (unsigned int i = 0; i < array_size; i++) {
			unsigned int val = get_random_u8() % array_size;
		}
	}
	else if (array_size <= 0xFFFF) {
		for (unsigned int i = 0; i < array_size; i++) {
			unsigned int val = get_random_u16() % array_size;
		}
	}
	else {
		for (unsigned int i = 0; i < array_size; i++) {
			unsigned int val = get_random_u32() % array_size;
		}
	}
		
	pr_info("%s done: array_size=%d num_buckets_bits=%d \n", __FUNCTION__, mod_ctx.array_size, mod_ctx.num_buckets_bits);
	return 0;
} 
module_init(ht_init);


static void __exit ht_exit(void) 
{
	pr_info("%s\n", __FUNCTION__);
}
module_exit(ht_exit);
