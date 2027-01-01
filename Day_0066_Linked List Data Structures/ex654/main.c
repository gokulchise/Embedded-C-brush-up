#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {int value;struct Node *next;} Node;
static Node *entry(Node *head){Node *slow=head,*fast=head;while(fast&&fast->next){slow=slow->next;fast=fast->next->next;if(slow==fast){slow=head;while(slow!=fast){slow=slow->next;fast=fast->next;}return slow;}}return NULL;}

int main(void){unsigned cases=0;for(size_t n=1;n<=8;++n)for(size_t k=0;k<=n;++k){Node a[8];for(size_t i=0;i<n;++i)a[i]=(Node){(int)i,i+1<n?&a[i+1]:k<n?&a[k]:NULL};assert(entry(a)==(k<n?&a[k]:NULL));++cases;}assert(!entry(NULL));printf("%u cycle/acyclic cases verified.\n",cases);return 0;}
