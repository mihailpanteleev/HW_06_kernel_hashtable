PWD := $(shell pwd)
KERNEL_DIR ?= /lib/modules/$(shell uname -r)/build
MOD_NAME := kernel_hashtable_search

build:
	$(MAKE) -C $(KERNEL_DIR) M=$(PWD)
	
clean:
	$(MAKE) -C $(KERNEL_DIR) M=$(PWD) clean

start:
	insmod $(MOD_NAME).ko array_size=100 num_buckets_bits=4

stop:
	rmmod $(MOD_NAME)
