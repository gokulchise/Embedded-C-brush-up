#include "check.h"
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
typedef struct {const int *data;size_t cap,rows,cols,stride;} Matrix;
static bool valid(Matrix m)
{
    return m.data && m.rows && m.cols && m.stride>=m.cols &&
        m.cols<=m.cap && m.rows-1U<=(m.cap-m.cols)/m.stride;
}
static bool get(Matrix m,size_t row,size_t col,int *out)
{
    if(!out || !valid(m) || row>=m.rows || col>=m.cols) return false;
    *out=m.data[row*m.stride+col];return true;
}
int main(void)
{
    int a[]={1,2,3,999,4,5,6,999};Matrix m={a,8,2,3,4};int x=0;
    CHECK(get(m,1,2,&x)&&x==6);printf("Matrix[1][2]=%d\n",x);
    CHECK(!get(m,2,0,&x)&&x==6);CHECK(!get(m,0,3,&x));
    Matrix bad=m;bad.rows=SIZE_MAX;CHECK(!get(bad,0,0,&x));
    bad=m;bad.stride=2;CHECK(!get(bad,0,0,&x));
    bad=m;bad.cap=6;CHECK(!get(bad,0,0,&x));
    CHECK(!get(m,0,0,NULL));
    puts("Stride, overflow and bounds: PASS");return 0;
}
