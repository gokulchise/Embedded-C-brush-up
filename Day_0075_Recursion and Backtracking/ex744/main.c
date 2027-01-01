#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static bool path(unsigned blocked,unsigned u,unsigned used){if((blocked|used)&(1U<<u))return false;if(u==8)return true;used|=1U<<u;for(unsigned v=0;v<9;++v){unsigned dr=u/3>v/3?u/3-v/3:v/3-u/3,dc=u%3>v%3?u%3-v%3:v%3-u%3;if(dr+dc==1&&path(blocked,v,used))return true;}return false;}
static bool bfs(unsigned blocked){if(blocked&1U)return false;unsigned q[9]={0},h=0,t=1,seen=1;while(h<t){unsigned u=q[h++];if(u==8)return true;for(unsigned v=0;v<9;++v){int dr=(int)(u/3)-(int)(v/3),dc=(int)(u%3)-(int)(v%3);if(dr*dr+dc*dc==1&&!((blocked|seen)&(1U<<v))){seen|=1U<<v;q[t++]=v;}}}return false;}
int main(void){for(unsigned m=0;m<512;++m)assert(path(m,0,0)==bfs(m));puts("512 obstacle configurations compared with BFS: PASS");}

