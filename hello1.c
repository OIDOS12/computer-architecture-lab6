//#define DEBUG

#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include "hello1.h"

MODULE_AUTHOR("Koliesnik Volodymyr <koliesnik.volodymyr@lll.kpi.ua>");
MODULE_DESCRIPTION("hello1: provides print_hello and logs timings");
MODULE_LICENSE("Dual BSD/GPL");

struct hello_log_entry {
    struct list_head list;
    ktime_t start;
    ktime_t end;
};

static LIST_HEAD(hello_event_list);

void print_hello(void)
{
    struct hello_log_entry *entry;
    ktime_t s, e;

    entry = kmalloc(sizeof(*entry), GFP_KERNEL);
    if (!entry) {
        pr_err("hello1: kmalloc failed in print_hello()\n");
        return;
    }

    s = ktime_get();

    pr_info("Hello, world!\n");
    e = ktime_get();

    entry->start = s;
    entry->end = e;

    list_add_tail(&entry->list, &hello_event_list);
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
    pr_info("hello1: module loaded\n");
    return 0;
}

static void __exit hello1_exit(void)
{
    struct hello_log_entry *entry, *next;
    int idx = 0;

    pr_debug("hello1: Starting exit procedure.\n");

    pr_info("hello1: unloading. Per-call durations (ns):\n");

    list_for_each_entry_safe(entry, next, &hello_event_list, list) {
        s64 dur = ktime_to_ns(ktime_sub(entry->end, entry->start));
        pr_debug("hello1: call %d duration = %lld ns\n", idx + 1, dur);

        list_del(&entry->list);
        kfree(entry);
        idx++;
    }

    pr_debug("hello1: Finished processing events.\n");

    pr_info("hello1: unloaded, total %d events.\n", idx);
}

module_init(hello1_init);
module_exit(hello1_exit);
