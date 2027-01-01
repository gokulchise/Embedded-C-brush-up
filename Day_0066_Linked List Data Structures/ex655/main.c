#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {int value;struct Node *prev,*next;} Node;
typedef struct {Node *head,*tail;} List;
static void append(List *l,Node *n){n->prev=l->tail;n->next=NULL;if(l->tail)l->tail->next=n;else l->head=n;l->tail=n;}
static void unlink_node(List *l,Node *n){if(n->prev)n->prev->next=n->next;else l->head=n->next;if(n->next)n->next->prev=n->prev;else l->tail=n->prev;n->prev=n->next=NULL;}

int main(void){for(size_t k=0;k<8;++k){List l={0};Node a[8]={0};for(size_t i=0;i<8;++i)append(&l,&a[i]);unlink_node(&l,&a[k]);assert(!a[k].prev&&!a[k].next);Node *p=l.head,*prev=NULL;for(size_t i=0;i<8;++i)if(i!=k){assert(p==&a[i]&&p->prev==prev);prev=p;p=p->next;}assert(!p&&l.tail==prev);while(l.head)unlink_node(&l,l.head);assert(!l.tail);}puts("8 unlink positions and complete drain verified.");return 0;}
