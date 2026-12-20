#include <iostream>
#include <cstdint>
#include <chrono>
#include <array>
#include <cassert>
#include <algorithm>
#include <iomanip>
#include <vector>
using namespace std;
using u64 = uint64_t;
struct Stats { u64 low=0, high=0, diff=0, aw=0, as=0; int mw=0,ms=0; };
// Integer oracle: int32_t handles every exact sum/difference for n <= 16.
// The fixed-width result is decoded from unsigned masked bits, without signed overflow.
void exhaustive(int n, bool sub) {
  int m=1<<(n-1), M=2*m, mask=M-1;
  Stats v;
  auto t=chrono::steady_clock::now();
  for(int a=-m;a<m;++a) for(int b=-m;b<m;++b) {
    int s=sub?a-b:a+b;
    bool lo=s<-m, hi=s>=m, ov=lo||hi;
    unsigned ua=unsigned(a)&mask, ub=unsigned(b)&mask;
    unsigned ub_eff=sub?(ub^mask):ub, cin=sub?1:0;
    unsigned sum=ua+ub_eff+cin, u=sum&mask;
    int r=u<unsigned(m)?int(u):int(u)-M;
    bool sign=(sub?((a<0)!=(b<0)):((a<0)==(b<0))) && ((a<0)!=(r<0));
    bool carry=((((ua&(m-1))+(ub_eff&(m-1))+cin)>>(n-1))^(sum>>n))!=0;
    v.low+=lo; v.high+=hi; v.diff+=!(ov==sign && ov==carry && ov==(r!=s));
    int sat=max(-m,min(m-1,s));
    int ew=abs(r-s), es=abs(sat-s);
    v.aw+=ew; v.as+=es; v.mw=max(v.mw,ew); v.ms=max(v.ms,es);
  }
  u64 total=u64(M)*M;
  u64 low=sub?u64(m)*(m-1)/2:u64(m)*(m+1)/2;
  u64 high=sub?u64(m)*(m+1)/2:u64(m)*(m-1)/2;
  assert(v.low==low && v.high==high && v.diff==0);
  cout<<"enum,"<<n<<','<<(sub?"sub":"add")<<','<<total<<','<<v.low<<','<<total-v.low-v.high<<','<<v.high<<','<<v.diff
      <<','<<v.aw<<','<<v.as<<','<<v.mw<<','<<v.ms<<','<<fixed<<setprecision(4)
      <<chrono::duration<double>(chrono::steady_clock::now()-t).count()<<'\n';
}
// Independent Boolean gate model: ripple carry through n full-adder stages.
// No integer addition is used to compute the bit outputs or carry signals.
bool gate_case(int n,int a,int b,bool sub) {
  unsigned m=1u<<(n-1), M=m*2, mask=M-1, ua=unsigned(a)&mask, ub=unsigned(b)&mask;
  bool c=sub, cs=false; unsigned out=0;
  for(int i=0;i<n;++i) {
    bool x=(ua>>i)&1, y=((ub>>i)&1)^sub, p=x^y;
    if(i==n-1) cs=c;
    bool z=p^c, next=(x&y)|(p&c);
    out|=unsigned(z)<<i;
    c=next;
  }
  int r=out<m?int(out):int(out)-int(M), s=sub?a-b:a+b;
  int expected=int((unsigned(s)+m)&mask)-int(m);
  return r==expected && (cs^c)==(s<-int(m)||s>=int(m));
}
void gates(int n,bool sub) {
  int m=1<<(n-1); u64 tested=0, bad=0;
  auto check=[&](int a,int b){++tested; bad+=!gate_case(n,a,b,sub);};
  if(n<=8) {
    for(int a=-m;a<m;++a) for(int b=-m;b<m;++b) check(a,b);
  } else {
    // Each row uses fixed extreme values and candidates producing exact
    // sums/differences just below/on/above both representable boundaries.
    for(int a=-m;a<m;++a) {
      vector<int> bs={-m,-m+1,-1,0,1,m-2,m-1};
      for(int s:{-m-1,-m,-m+1,m-2,m-1,m}) {
        int b=sub?a-s:s-a;
        if(b>=-m&&b<m)bs.push_back(b);
      }
      sort(bs.begin(),bs.end()); bs.erase(unique(bs.begin(),bs.end()),bs.end());
      for(int b:bs) check(a,b);
    }
  }
  assert(bad==0);
  cout<<"gate,"<<n<<','<<(sub?"sub":"add")<<','<<tested<<','<<bad<<'\n';
}
int main(){
  cout<<"mode,n,operation,total,below,within,above,mismatch,sum_abs_wrap,sum_abs_sat,max_wrap,max_sat,seconds\n";
  for(int n:{2,3,4,5,6,7,8,9,10,11,12,16}) for(bool sub:{false,true}) exhaustive(n,sub);
  for(int n:{4,8,16}) for(bool sub:{false,true}) gates(n,sub);
}
