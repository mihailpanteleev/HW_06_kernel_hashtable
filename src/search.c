#define pr_fmt(fmt) KBUILD_MODNAME ": search: " fmt

#include <linux/list.h>
#include <linux/slab.h>
#include <linux/sort.h>
#include <linux/bsearch.h>

#include "main.h"


static int cmp1(const void * a, const void * b) {
	const struct hash_entry * entry_a = *(struct hash_entry **)a;
	const struct hash_entry * entry_b = *(struct hash_entry **)b;
	
	return entry_a->value - entry_b->value;
}


static int cmp2(const void * a, const void * b) {
	const unsigned int key = *(unsigned int * )a;
	const struct hash_entry * entry = *(struct hash_entry **)b;
	
	return key - entry->value;
}


int search_value(unsigned int value) {
	pr_info("search for %u\n", value);
	ctx.last_value = value;
	ctx.last_found = 0;

	if (value >= ctx.array_size)
		return BS_NOT_FOUND;
	
	unsigned int bucket = hash_min(value, NUM_BUCKETS_BITS);
	pr_info("bucket=%u\n", bucket);
	unsigned int entry_count = 0;
	{
		struct hlist_node * node;
		hlist_for_each(node, &ctx.htable[bucket]) {
			entry_count++;
		}
	}
	pr_info("entry_count=%u\n", entry_count);
	if (entry_count == 0)
		return BS_NOT_FOUND;
	
	struct hash_entry ** entry_array = kcalloc(entry_count, sizeof(struct hash_entry *), GFP_KERNEL);
	if (entry_array == NULL) 
		return BS_NOMEM;
	
	unsigned int i = 0;
	{
		struct hash_entry *entry_ptr;
		hlist_for_each_entry(entry_ptr, &ctx.htable[bucket], node) {
			entry_array[i] = entry_ptr;
			i++;
		}
	}
	
	sort(entry_array, entry_count, sizeof(struct hash_entry *), cmp1, NULL);

	struct hash_entry * entry_found = bsearch(&value, entry_array, entry_count, sizeof(struct hash_entry *), cmp2);
	kfree(entry_array);
	
	if (entry_found == NULL)
		return BS_NOT_FOUND;

	ctx.last_found = 1;
	ctx.last_value = value;
	ctx.last_bucket = bucket;
	return BS_OK;
}