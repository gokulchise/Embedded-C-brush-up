#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {int value;struct Node *next;} Node;
static const Node *find(const Node *h,int key){while(h&&h->value!=key)h=h->next;return h;}

int main(void){unsigned cases=0;for(unsigned h=0;h<256;++h){Node a[8];for(size_t i=0;i<8;++i)a[i]=(Node){(int)((h>>i)&1U),i+1<8?&a[i+1]:NULL};for(int k=-1;k<=2;++k){size_t i=0;while(i<8&&a[i].value!=k)++i;assert(find(a,k)==(i<8?&a[i]:NULL));++cases;}}assert(!find(NULL,0));printf("%u searches verified.\n",cases);return 0;}
