#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {int value;struct Node *next;} Node;
static Node *merge(Node *a,Node *b){Node dummy={0};Node *t=&dummy;while(a&&b){if(a->value<=b->value){t->next=a;a=a->next;}else{t->next=b;b=b->next;}t=t->next;}t->next=a?a:b;return dummy.next;}

int main(void){unsigned cases=0;for(size_t n=0;n<=4;++n)for(size_t m=0;m<=4;++m){Node a[4],b[4];for(size_t i=0;i<n;++i)a[i]=(Node){(int)i,i+1<n?&a[i+1]:NULL};for(size_t i=0;i<m;++i)b[i]=(Node){(int)i,i+1<m?&b[i+1]:NULL};Node *h=merge(n?a:NULL,m?b:NULL);for(size_t i=0;i<4;++i){if(i<n){assert(h==&a[i]);h=h->next;}if(i<m){assert(h==&b[i]);h=h->next;}}assert(!h);++cases;}printf("%u merges verified.\n",cases);return 0;}
