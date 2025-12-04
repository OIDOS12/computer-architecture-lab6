#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/moduleparam.h>

#include "hello1.h"

MODULE_AUTHOR("Koliesnik Volodymyr <koliesnik.volodymyr@lll.kpi.ua>");
MODULE_DESCRIPTION("hello2: calls print_hello() count times");
MODULE_LICENSE("Dual BSD/GPL");

static unsigned int count = 1;
module_param(count, uint, 0444);
MODULE_PARM_DESC(count, "Number of times to call print_hello()");

static int __init hello2_init(void)
{
    unsigned int i;

    if (count == 0 || (count >= 5 && count <= 10)) {
        pr_warn("hello2: parameter 'count' is either 0 or between 5 and 10\n");
    }

    if (count > 10) {
        pr_err("hello2: parameter 'count' is bigger than 10\n");
        return -EINVAL;
    }

    pr_info("hello2: module loaded, will call print_hello() %u times\n", count);

    for (i = 0; i < count; i++) {
        print_hello();
    }

    return 0;
}

static void __exit hello2_exit(void)
{
    pr_info("hello2: unloading\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
