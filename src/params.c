#define pr_fmt(fmt) KBUILD_MODNAME ": params: " fmt

#include <linux/moduleparam.h>
#include <linux/stat.h>
#include <linux/types.h>


static int start_search(const char *val, const struct kernel_param *kp) 
{
	unsigned int value;
	int res = kstrtouint(val, 0, &value);
	if (res != 0) {
		pr_warn("failed to convert \"%s\" to uint\n", val);
		return -EINVAL;
	}
	
	pr_info("search for %u\n", value);
	return 0;
}
static const struct kernel_param_ops search_param_ops = { .set = start_search };
module_param_cb(search, &search_param_ops, NULL, S_IWUSR | S_IWGRP);
MODULE_PARM_DESC(search, "write (uint) value to search for it in hash table");


static int start_rebuild(const char *val, const struct kernel_param *kp) 
{
	pr_info("regen random values and rebuild hashtable\n");
	return 0;
}
static const struct kernel_param_ops rebuild_param_ops = { .set = start_rebuild };
module_param_cb(rebuild, &rebuild_param_ops, NULL, S_IWUSR | S_IWGRP);
MODULE_PARM_DESC(rebuild, "write ANY value to regenerate random vaues and hash table");


static int write_bucket_id(const char *val, const struct kernel_param *kp) 
{
	unsigned int bucket_id;
	int res = kstrtouint(val, 0, &bucket_id);
	if (res != 0) {
		pr_warn("failed to convert \"%s\" to uint\n", val);
		return -EINVAL;
	}
	
	pr_info("bucket_id=%u\n", bucket_id);
	return 0;
}
static const struct kernel_param_ops bucket_id_param_ops = { .set = write_bucket_id };
module_param_cb(bucket_id, &bucket_id_param_ops, NULL, S_IWUSR | S_IWGRP);
MODULE_PARM_DESC(bucket_id, "write (uint) bucket_id to view it's contents");


static int get_result(char *buffer, const struct kernel_param *kp)
{
	return scnprintf(buffer, PAGE_SIZE, "found=1 value=42 bucket=10\n");
}
static const struct kernel_param_ops result_param_ops = { .get = get_result };
module_param_cb(result, &result_param_ops, NULL, S_IRUGO);
MODULE_PARM_DESC(result, "read search result");


static int get_bucket_dump(char *buffer, const struct kernel_param *kp)
{
	return scnprintf(buffer, PAGE_SIZE, "bucket_id=5 len=7: 1 5 9 13 17 21 25\n");
}
static const struct kernel_param_ops bucket_dump_param_ops = { .get = get_bucket_dump };
module_param_cb(bucket_dump, &bucket_dump_param_ops, NULL, S_IRUGO);
MODULE_PARM_DESC(bucket_dump, "view contents of bucket[bucket_id]");
