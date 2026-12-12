#define PROBLEM "https://judge.yosupo.jp/problem/matrix_product"



#include "../../library/template/template.hpp"
#include "../../library/math/modint.hpp"
#include "../../library/math/matrix.hpp"

using namespace nosulib;
using mint = modint<0>;
int main(void){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    int n,m,k; cin >> n >> m >> k;
    dynamic_matrix<mint> a(n,m), b(m,k);
    int i,j;
    rep(i,n){
        rep(j,m){
            cin >> a[i][j];
        }
    }
    rep(i,m){
        rep(j,k){
            cin >> b[i][j];
        }
    }
    auto c = a*b;
    rep(i,n){
        rep(j,k){
            cout << c[i][j] << " ";
        }
        cout << "\n";
    }
}
