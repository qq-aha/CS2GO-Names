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

 unsigned char buf[1500]={255,255,255,255,68,10};
 std::vector<names::Row> ten(10, {std::string(128,'x'),-3,1});
 unsigned char original[1500];
 std::memcpy(original,buf,sizeof buf);
 auto reject=[&](int size,int limit){
   assert(!names::rewrite(buf,size,limit,ten));
   assert(!std::memcmp(original,buf,sizeof buf));
 };
 for(int i=0;i<106;++i) reject(i,sizeof buf);
 reject(107,sizeof buf);
 reject(106,1385);
 ten[0].name=std::string("a\0b",3);
 reject(106,sizeof buf);
 ten[0].name=std::string(129,'x');
 reject(106,sizeof buf);
 ten[0]=ten[1];
 ten.push_back(ten[1]);
 original[5]=buf[5]=11;
 reject(116,sizeof buf);
 ten.pop_back();
 buf[5]=10;
 assert(names::rewrite(buf,106,1386,ten)==1386);
 int32_t score;
 std::memcpy(&score,buf+136,4);
 assert(score==-3);
}
