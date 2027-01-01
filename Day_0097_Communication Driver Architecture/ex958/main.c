#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

int main(void)
{
    for(size_t n=0;n<=24;++n){
        Line s={0}; size_t len=99;
        for(size_t i=0;i<n;++i) assert(feed(&s,(uint8_t)i+32U,&len)==MORE);
        Result r=feed(&s,'\n',&len);
        if(n<=CAP){assert(r==LINE && len==n);for(size_t i=0;i<n;++i)assert(s.a[i]==i+32U);}
        else assert(r==DROPPED && len==99);
        assert(feed(&s,'X',&len)==MORE && feed(&s,'\n',&len)==LINE && len==1 && s.a[0]=='X');
    }
    puts("25 line lengths; overflow resynchronization: PASS");
}
