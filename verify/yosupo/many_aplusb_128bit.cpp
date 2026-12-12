#define PROBLEM "https://judge.yosupo.jp/problem/many_aplusb_128bit"

#include "../../library/template/template.hpp"
#include "../../library/function/fastIO.hpp"

using namespace nosulib;
using lll = __int128;
int main(void){
    int t = fIn.nextNum();
    int i;
    rep(i,t){
        lll a = fIn.nextNum();
        lll b = fIn.nextNum();
        fOut.printNum(a+b);
        *fOut.pos++ = '\n';
    }
}