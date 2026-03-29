#define pr_fmt(fmt) KBUILD_MODNAME ": build: " fmt

#include <linux/random.h>
#include <linux/slab.h>

#include "main.h"
#include "build.h"


static struct hash_entry *new_entry(unsigned int value) {
	struct hash_entry *entry = kmalloc(sizeof(struct hash_entry), GFP_KERNEL);
	if (entry == NULL)
		return entry;
	entry->value = value;
	return entry;
}


int build_table(void) {
	ctx.last_found = 0;
	struct hash_entry *entry;
	if (ctx.array_size <= 0xFF) {
		for (unsigned int i = 0; i < ctx.array_size; i++) {
			entry = new_entry(get_random_u8() % ctx.array_size);
			if (entry == NULL) 
				goto build_failed;
			hash_add(ctx.htable, &entry->node, entry->value);
		}
	}
	else if (ctx.array_size <= 0xFFFF) {
		for (unsigned int i = 0; i < ctx.array_size; i++) {
			entry = new_entry(get_random_u16() % ctx.array_size);
			if (entry == NULL) 
				goto build_failed;
			hash_add(ctx.htable, &entry->node, entry->value);
		}
	}
	else {
		for (unsigned int i = 0; i < ctx.array_size; i++) {
			entry = new_entry(get_random_u32() % ctx.array_size);
			if (entry == NULL) 
				goto build_failed;
			hash_add(ctx.htable, &entry->node, entry->value);
		}
	}
	return BS_OK;
	
build_failed:
	clean_table();
	return BS_NOMEM;
}

void clean_table(void) {
	unsigned int bkt;
	struct hlist_node *tmp;
	struct hash_entry *entry;
	
	hash_for_each_safe(ctx.htable, bkt, tmp, entry, node) {
		hash_del(&entry->node);
		kfree(entry);
	}
}
