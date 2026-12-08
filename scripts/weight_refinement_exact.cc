#include <gmpxx.h>
#include <array>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

using Z=mpz_class;
std::array<Z,71> P;
struct State { Z x; int b,r; };

bool smaller(const Z& x,const Z& n,int a,int q){
    const Z limit=Z(1)<<a;
    std::vector<State> stack{{x,0,0}};
    while(!stack.empty()){
        auto [w,b,r]=stack.back(); stack.pop_back();
        if(w<n && (P[q-r]<<b)<=limit)return true;
        int k=std::min(a-b,q-r);
        // All remaining odd inverses first is a lower bound in shifted coordinates.
        if((P[q-r-k]<<(b+k))>limit || ((w+1)<<k)>n*P[k])continue;
        if(r==q)continue;
        // Every useful reverse branch eventually uses an odd inverse.
        for(int e=0;e<a-b;++e){
            Z even=w<<e;
            if(even%3!=2)continue;
            stack.push_back({((even<<1)-1)/3,b+e+1,r+1});
        }
    }
    return false;
}

int main(int argc,char**argv){
    if(argc!=2)return 2;
    const int depth=std::stoi(argv[1]);
    if(depth<1||depth>70)return 2;
    P[0]=1;for(int i=1;i<=70;++i)P[i]=3*P[i-1];
    Z u;
    const Z modulus=Z(1)<<depth;
    while(std::cin>>u){
        if(u<1||u>=modulus||!mpz_odd_p(u.get_mpz_t()))return 2;
        Z n=(Z(1)<<71)+u, x=n;
        int q=0;
        bool found=false;
        for(int a=1;a<=depth;++a){
            if(mpz_odd_p(x.get_mpz_t())){++q;x=3*x+1;}
            x>>=1;
            if(x<n && P[q]<(Z(1)<<a)){
                std::cout<<"descent "<<a<<'\n';found=true;break;
            }
            if(smaller(x,n,a,q)){
                std::cout<<"merger "<<a<<'\n';found=true;break;
            }
        }
        if(!found)std::cout<<"none 0\n";
    }
    return std::cin.eof()?0:2;
}
