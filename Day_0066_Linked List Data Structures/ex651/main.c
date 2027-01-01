#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {int value;struct Node *next;} Node;
static Node *reverse(Node *h){Node *prev=NULL;while(h){Node *next=h->next;h->next=prev;prev=h;h=next;}return prev;}

int main(void){for(size_t n=0;n<=8;++n){Node a[8];for(size_t i=0;i<n;++i)a[i]=(Node){(int)i,i+1<n?&a[i+1]:NULL};Node *h=reverse(n?a:NULL);for(size_t i=n;i>0;--i){assert(h==&a[i-1]);h=h->next;}assert(!h);h=reverse(n?&a[n-1]:NULL);assert(h==(n?a:NULL));}puts("9 list lengths and double reversal verified.");return 0;}
