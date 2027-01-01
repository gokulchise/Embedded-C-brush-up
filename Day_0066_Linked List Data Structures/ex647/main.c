#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {int value;struct Node *next;} Node;
static void push(Node **head,Node *n){n->next=*head;*head=n;}
static Node *pop(Node **head){Node *n=*head;if(n){*head=n->next;n->next=NULL;}return n;}

int main(void){Node a[8]={0};Node *head=NULL;for(size_t i=0;i<8;++i){a[i].value=(int)i;push(&head,&a[i]);}for(size_t i=8;i>0;--i){Node *n=pop(&head);assert(n==&a[i-1]&&!n->next);}assert(!pop(&head));puts("8 pushes, 8 pops and empty pop verified.");return 0;}
