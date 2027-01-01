#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Transactional configuration dictionary */
typedef struct{unsigned key,val;} Entry;
typedef struct{Entry a[4];size_t n;} Map;
static bool put(Map *m,Entry e){size_t i=0;while(i<m->n&&m->a[i].key<e.key)++i;if(i<m->n&&m->a[i].key==e.key){m->a[i]=e;return true;}if(m->n==4)return false;for(size_t j=m->n;j>i;--j)m->a[j]=m->a[j-1];m->a[i]=e;++m->n;return true;}
static bool batch(Map *m,const Entry *a,size_t n){if(!m||n>4||(!a&&n))return false;Map t=*m;for(size_t i=0;i<n;i++)if(!put(&t,a[i]))return false;*m=t;return true;}

int main(void)
{
for(unsigned code=0;code<625;code++){Map m={.a={{0,7},{2,8}},.n=2};Entry a[4];unsigned x=code,mask=5,values[5]={7,0,8,0,0};for(unsigned i=0;i<4;i++){unsigned k=x%5;x/=5;a[i]=(Entry){k,i+10};mask|=1U<<k;values[k]=i+10;}bool ok=mask!=31;assert(batch(&m,a,4)==ok);if(!ok){assert(m.n==2&&m.a[0].key==0&&m.a[0].val==7&&m.a[1].key==2&&m.a[1].val==8);}else{size_t j=0;for(unsigned k=0;k<5;k++)if(mask&(1U<<k)){assert(j<m.n&&m.a[j].key==k&&m.a[j].val==values[k]);++j;}assert(j==m.n);}}puts("625 dictionary batches; transaction rollback: PASS");
return 0;
}
