//#include <stdio.h>
//#include <stdlib.h>
//#include <errno.h>
#include <linux/slab.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>

typedef struct node node_t;
 
struct node {
  node_t *next;
  int val;
};


 
static void print_list(node_t *node) {
  /* TODO */
  while (node != NULL){
    printk("%d", node->val);
    node = node->next;
  }
}
 
static void insert(node_t **list, int value) {
  /* TODO */ /*actually a push()*/
  node_t *new_node = (node_t*) kmalloc(sizeof(node_t), GFP_KERNEL);
  new_node->val = value;
  new_node->next = *list;
  *list = new_node;
}
 
static int del(node_t **list, int value) {
  /* TODO */
  if (*list != NULL){
    node_t *cur = *list;
    struct node *prev = NULL;
    while (cur != NULL){
      if (cur->val == value){
        if (prev == NULL){
          *list = cur->next;
        } else {
          prev->next = cur->next;
        }
        kfree(cur);
        return 0;
      }
      prev = cur;
      cur = cur->next;
    }
  }
  return -1;
}
 
static int __init linkedlist_init(void) {
  printk(KERN_INFO "888_linkedlist\n");
  static struct node *head = NULL;
  insert(&head, 1);
  insert(&head, 2);
  insert(&head, 3);
  print_list(head);
  del(&head, 2);
  print_list(head);
  return 0;
}

static void __exit linkedlist_exit(void) {
  printk(KERN_INFO "888_linkedlist out\n");
  static struct node *head = NULL;
  while (head != NULL){
    struct node *temp = head;
    head = head->next;
    kfree(temp);
  }
}
MODULE_DESCRIPTION("888_linkedlist");
module_init(linkedlist_init);
module_exit(linkedlist_exit);
MODULE_LICENSE("GPL");


/*
~ # insmod /net-next/drivers/misc/bryan_linkedlist.ko
[  186.577432] bryan_linkedlist: loading out-of-tree module taints kernel.
[  187.301190] 888_linkedlist
[  187.318546] 3
[  187.318775] 2
[  187.318841] 1
[  187.320236] 3
*/
/*
~ # lsmod
bryan_linkedlist 12288 0 - Live 0xffffffffc0200000 (O)
[  187.320490] 1
[  261.868544] lsmod (90) used greatest stack depth: 25904 bytes left
~ # 
*/