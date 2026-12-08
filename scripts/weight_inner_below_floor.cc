#include <algorithm>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <limits>
#include <string>

using U=__uint128_t;
std::string dec(U n) {
    std::string s;
    do { s.push_back('0'+n%10); n/=10; } while(n);
    std::reverse(s.begin(),s.end());
    return s;
}
int main(int argc,char**argv) {
    if(argc!=3)return 2;
    int first=std::stoi(argv[1]),cap=std::stoi(argv[2]);
    constexpr int floor_bit=71;
    if(first<1||first>=64||cap<1)return 2;
    unsigned long long root;
    int left;
    while(std::cin>>root>>left) {
        if(!(root&1)||root==1||U(root)>=(U(1)<<first)||
            left<1||left>floor_bit-first||__builtin_popcountll(root)+left!=12)return 2;
        unsigned long long count=0;
        int longest=0;
        U witness=0;
        std::function<void(U,int,int)> visit=[&](U n,int lo,int k) {
            if(k) {
                for(int p=lo;p<=floor_bit-k;++p)visit(n+(U(1)<<p),p+1,k-1);
                return;
            }
            ++count;
            U x=n;
            for(int j=1;j<=cap;++j) {
                if(x&1) {
                    if(x>(std::numeric_limits<U>::max()-1)/3)std::exit(4);
                    x=3*x+1;
                }
                x>>=1;
                if(x<n) {
                    if(j>longest||(j==longest&&n<witness)) {longest=j;witness=n;}
                    return;
                }
            }
            std::cerr<<"no drop within cap for "<<dec(n)<<'\n';
            std::exit(3);
        };
        visit(root,first,left);
        std::cout<<root<<' '<<left<<' '<<count<<' '<<longest<<' '<<dec(witness)<<'\n';
    }
    return std::cin.eof() ? 0 : 2;
}
