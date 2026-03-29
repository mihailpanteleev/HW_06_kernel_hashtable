#define pr_fmt(fmt) KBUILD_MODNAME ": params: " fmt

#include <linux/moduleparam.h>
#include <linux/stat.h>
#include <linux/types.h>

#include "main.h"
#include "build.h"


static int start_search(const char *val, const struct kernel_param *kp) 
{
	unsigned int value;
	int res = kstrtouint(val, 0, &value);
	if (res != 0) {
		pr_warn("failed to convert \"%s\" to uint\n", val);
		return -EINVAL;
	}
	
	pr_info("search for %u\n", value);
	ctx.last_value = value;
	return 0;
}
static const struct kernel_param_ops search_param_ops = { .set = start_search };
module_param_cb(search, &search_param_ops, NULL, S_IWUSR | S_IWGRP);
MODULE_PARM_DESC(search, "write (uint) value to search for it in hash table");


static int start_rebuild(const char *val, const struct kernel_param *kp) 
{
	int value;
	if ( 0 != kstrtoint(val, 0, &value))
		return 0;
	if (value == 0)
		return 0;
	pr_info("regen random values and rebuild hashtable\n");
	
	build_table();
	return 0;
}
static const struct kernel_param_ops rebuild_param_ops = { .set = start_rebuild };
module_param_cb(rebuild, &rebuild_param_ops, NULL, S_IWUSR | S_IWGRP);
MODULE_PARM_DESC(rebuild, "write NONZERO integer value to regenerate random vaues and hash table");


static int write_bucket_id(const char *val, const struct kernel_param *kp) 
{
	unsigned int bucket_id;
	if (kstrtouint(val, 0, &bucket_id) != 0) {
		pr_warn("failed to convert \"%s\" to uint\n", val);
		return -EINVAL;
	}
	
	if (bucket_id >= (1 << NUM_BUCKETS_BITS)) {
		pr_warn("value too big\n");
		return -EINVAL;
	}
	
	ctx.current_bucket_id = bucket_id;
	pr_info("bucket_id=%u\n", bucket_id);
	return 0;
}
static const struct kernel_param_ops bucket_id_param_ops = { .set = write_bucket_id };
module_param_cb(bucket_id, &bucket_id_param_ops, NULL, S_IWUSR | S_IWGRP);
MODULE_PARM_DESC(bucket_id, "write (uint) bucket_id to view it's contents");


static int get_result(char *buffer, const struct kernel_param *kp)
{
	if (ctx.last_found == 0)
		return scnprintf(buffer, PAGE_SIZE, "found=0 value=%u\n", ctx.last_value);
	return scnprintf(buffer, PAGE_SIZE, "found=1 value=%u bucket=%u\n", ctx.last_value, ctx.last_bucket);
	
}
static const struct kernel_param_ops result_param_ops = { .get = get_result };
module_param_cb(result, &result_param_ops, NULL, S_IRUGO);
MODULE_PARM_DESC(result, "read search result");


static int get_bucket_dump(char *buffer, const struct kernel_param *kp)
{
	unsigned int count = 0;
	struct hash_entry *entry;
	hlist_for_each_entry(entry, &ctx.htable[ctx.current_bucket_id], node) {
		count++;
	}
	int n = scnprintf(buffer, PAGE_SIZE, "bucket_id=%u len=%u:", ctx.current_bucket_id, count);	
	hlist_for_each_entry(entry, &ctx.htable[ctx.current_bucket_id], node) {
		n += scnprintf(buffer+n, PAGE_SIZE-n, " %u", entry->value);
	}
	n += scnprintf(buffer+n, PAGE_SIZE-n, "\n");
	return n;
}
static const struct kernel_param_ops bucket_dump_param_ops = { .get = get_bucket_dump };
module_param_cb(bucket_dump, &bucket_dump_param_ops, NULL, S_IRUGO);
MODULE_PARM_DESC(bucket_dump, "view contents of bucket[bucket_id]");
