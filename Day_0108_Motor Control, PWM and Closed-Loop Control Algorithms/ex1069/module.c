#include "module.h"

bool decode(unsigned prev,unsigned next,int *delta){static const int map[4][4]={{0,1,-1,0},{-1,0,0,1},{1,0,0,-1},{0,-1,1,0}};if(!delta||prev>3||next>3||(prev^next)==3)return false;*delta=map[prev][next];return true;}
