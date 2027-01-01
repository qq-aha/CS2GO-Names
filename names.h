#pragma once
#include <string>
#include <vector>
#include <cstring>
#include <cstdint>
namespace names {
struct Row { std::string name; int32_t score; float seconds; };
inline int rewrite(void* data,int n,int cap,const std::vector<Row>& rows){
 if(!data || n<6 || n>cap || rows.empty() || rows.size()>255) return 0;
 auto p=static_cast<unsigned char*>(data);
 if(std::memcmp(p,"\xff\xff\xff\xff" "D",5) || p[5]!=rows.size()) return 0;
 int pos=6;
 bool blank=false;
 for(size_t i=0;i<rows.size();++i){
  if(n-pos<10) return 0;
  ++pos;
  if(!p[pos]) blank=true;
  while(pos<n && p[pos]) ++pos;
  if(n-pos<9) return 0;
  pos+=9;
 }
 if(pos!=n || !blank) return 0;
 std::string out(reinterpret_cast<char*>(p),6);
 unsigned char id=0;
 for(const auto& r:rows){
  if(r.name.empty() || r.name.size()>128 || r.name.find('\0')!=std::string::npos) return 0;
  out.push_back(static_cast<char>(id++));
  out.append(r.name); out.push_back(0);
  out.append(reinterpret_cast<const char*>(&r.score),4);
  out.append(reinterpret_cast<const char*>(&r.seconds),4);
 }
 if(out.size()>static_cast<size_t>(cap) || out.size()>1400) return 0;
 std::memcpy(data,out.data(),out.size());
 return static_cast<int>(out.size());
}
}
