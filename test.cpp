#include "names.h"
#include <cassert>
int main(){
 unsigned char b[1500]={255,255,255,255,68,2};
 std::vector<names::Row> r={{"Sam",0,10},{"Игрок",-2,11}};
 assert(!names::rewrite(b,26,26,r));
 assert(!names::rewrite(b,25,100,r));
 assert(!names::rewrite(b,26,100,{r[0]}));
 b[4]=73; assert(!names::rewrite(b,26,100,r)); b[4]=68;
 int n=names::rewrite(b,26,100,r);
 assert(n==39 && !strcmp((char*)b+7,"Sam") && !strcmp((char*)b+20,"Игрок"));
 assert(!names::rewrite(b,n,100,r));
}
