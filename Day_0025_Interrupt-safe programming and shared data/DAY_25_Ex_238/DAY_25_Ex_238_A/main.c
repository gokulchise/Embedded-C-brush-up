#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define CAP 4U
typedef struct{int a[CAP];size_t n;} Table;
static bool insert(Table *t,int key){size_t i=0;while(i<t->n&&t->a[i]<key)++i;if(t->n==CAP||(i<t->n&&t->a[i]==key))return false;memmove(&t->a[i+1U],&t->a[i],(t->n-i)*sizeof(int));t->a[i]=key;++t->n;return true;}
int main(void){Table t={0};assert(insert(&t,30));assert(insert(&t,10));assert(!insert(&t,10));assert(insert(&t,20));assert(insert(&t,40));assert(!insert(&t,50));for(size_t i=0;i<4U;i++){assert(t.a[i]==(int)(i+1U)*10);printf("%d ",t.a[i]);}puts("\nUnique/full checks: PASS");}
