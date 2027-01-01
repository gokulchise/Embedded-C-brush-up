#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {int value;struct Node *next;} Node;
typedef struct {Node *head,*tail;} Queue;
static void append(Queue *q,Node *n){n->next=NULL;if(q->tail) q->tail->next=n;else q->head=n;q->tail=n;}
static Node *take(Queue *q){Node *n=q->head;if(n){q->head=n->next;if(!q->head)q->tail=NULL;n->next=NULL;}return n;}

int main(void){Queue q={0};Node a[3]={0};for(unsigned r=0;r<1000;++r){for(size_t i=0;i<3;++i)append(&q,&a[i]);for(size_t i=0;i<3;++i)assert(take(&q)==&a[i]);assert(!q.head&&!q.tail&&!take(&q));}puts("1000 FIFO fill/drain cycles verified.");return 0;}
