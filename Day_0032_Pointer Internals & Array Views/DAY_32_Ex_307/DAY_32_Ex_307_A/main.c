#include "check.h"
#include <stddef.h>
int main(void)
{
    int matrix[3][4]={{1,2,3,4},{5,6,7,8},{9,10,11,12}};
    int (*row)[4]=matrix;
    int (*whole)[3][4]=&matrix;
    int *first=matrix[0];
    int (*first_row)[4]=&matrix[0];
    CHECK(row==first_row && first==&(*whole)[0][0]);
    const int expected[]={10,26,42};
    for(size_t i=0;i<3U;++i){
        int sum=0;
        for(size_t j=0;j<4U;++j) sum+=(*(row+i))[j];
        CHECK(sum==expected[i]);
        printf("Row %zu sum=%d\n",i,sum);
    }
    CHECK(sizeof *row==4U*sizeof(int));
    CHECK(sizeof *whole==3U*sizeof *row);
    CHECK((row+1)-row==1);
    printf("Row stride=%zu bytes; matrix size=%zu bytes\n",sizeof *row,sizeof matrix);
    puts("Array pointer checks: PASS");
    return 0;
}
