#pragma once

#include <linux/hashtable.h>


#define BS_OK		0
#define BS_INVALID	-EINVAL
#define BS_NOMEM		-ENOMEM
#define BS_NOT_FOUND	-ENOENT

#define NUM_BUCKETS_BITS 6

struct bucket_search_ctx {
	unsigned int array_size;

	DECLARE_HASHTABLE(htable, NUM_BUCKETS_BITS);
	
	int last_found;
	unsigned int last_value;
	unsigned int last_bucket;
	
	unsigned int current_bucket_id;
};

struct hash_entry {
	struct hlist_node node;
	unsigned int value;
};

extern struct bucket_search_ctx ctx;