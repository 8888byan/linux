#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
 
typedef struct node node_t;
 
struct node {
  node_t *next;
  int val;
};

 
void print_list(node_t *node) {
  /* TODO */
  while (node != NULL){
    printf("%d", node->val);
    node = node->next;
  }
}
 
void insert(node_t **list, int value) {
  /* TODO */ /*actually a push()*/
  node_t *new_node = (node_t*) malloc(sizeof(node_t));
  new_node->val = value;
  new_node->next = *list;
  *list = new_node;
}
 
int del(node_t **list, int value) {
  /* TODO */
  if (*list != NULL){
    struct node_t *cur = *list;
    struct node_t *prev = NULL;
    while (cur != NULL){
      if (cur->val == value){
        if (prev == NULL){
          *list = cur->next;
        } else {
          prev->next = cur->next;
        }
        free(cur);
        return 0;
      }
      prev = cur;
      cur = cur->next;
    }
  }
  return -1;
}
 
int main(int argc, char *argv[]) {
  node_t *list = NULL;
  int rc;
  print_list(list);
  insert(&list, 1);
  insert(&list, 2);
  insert(&list, 3);
  print_list(list); 
  rc = del(&list, 2);
  print_list(list);
}