#pragma once

#include <linux/hashtable.h>

struct bucket_search_ctx {
	unsigned int array_size;
	unsigned int num_buckets_bits;
	
	//~ DECLARE_HASHTABLE(htable, num_buckets_bits);
	
	int last_found;
	unsigned int last_value;
	unsigned int last_bucket;
	
	unsigned int current_bucket_id;
};

extern struct bucket_search_ctx mod_ctx;