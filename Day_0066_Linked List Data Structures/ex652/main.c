#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {int value;struct Node *next;} Node;
static void insert(Node **head,Node *n){while(*head&&(*head)->value<=n->value)head=&(*head)->next;n->next=*head;*head=n;}

int main(void){unsigned cases=0;for(unsigned x=0;x<729;++x){Node a[6];Node *h=NULL;unsigned v=x;for(size_t i=0;i<6;++i){a[i]=(Node){(int)(v%3U),NULL};v/=3U;insert(&h,&a[i]);}for(int k=0;k<3;++k)for(size_t i=0;i<6;++i)if(a[i].value==k){assert(h==&a[i]);h=h->next;}assert(!h);++cases;}printf("%u stable insertion histories verified.\n",cases);return 0;}
