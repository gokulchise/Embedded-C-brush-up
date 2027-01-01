#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {int value;struct Node *next;} Node;
static Node *remove_first(Node **head,int key){while(*head&&(*head)->value!=key)head=&(*head)->next;Node *n=*head;if(n){*head=n->next;n->next=NULL;}return n;}

int main(void){for(size_t target=0;target<8;++target){Node a[8];for(size_t i=0;i<8;++i)a[i]=(Node){(int)i,i+1<8?&a[i+1]:NULL};Node *h=a;Node *r=remove_first(&h,(int)target);assert(r==&a[target]&&!r->next);for(size_t i=0;i<8;++i)if(i!=target){assert(h==&a[i]);h=h->next;}assert(!h);}Node *h=NULL;assert(!remove_first(&h,0));puts("8 deletion positions and empty deletion verified.");return 0;}
