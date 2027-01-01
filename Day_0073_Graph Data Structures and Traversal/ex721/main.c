#include "../graph.h"

int main(void) {
    Graph g={0}; assert(components(&g)==5);
    add(&g,0,1,true); add(&g,1,2,true); assert(components(&g)==3);
    add(&g,3,4,true); assert(components(&g)==2);
    add(&g,2,3,true); assert(components(&g)==1);
    puts("Components 5 -> 3 -> 2 -> 1: PASS");
}
