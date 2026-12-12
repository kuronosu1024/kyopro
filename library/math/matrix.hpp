#pragma once

#include <vector>
#include <array>
#include <cstddef>
#include <utility>
#include <cassert>
#include <optional>
#include <cstdint>
#include <initializer_list>
#include <stdexcept>
#include <type_traits>
using namespace std;

namespace nosulib{

    template<typename F, size_t H, size_t W>
    struct matrix{
        array<array<F,W>, H> val;

        constexpr matrix(F x = F{})
            : matrix(x, std::make_index_sequence<H>{}, std::make_index_sequence<W>{}) {}
        
        constexpr matrix(const std::array<std::array<F, W>, H>& a) : val(a) {}

        constexpr auto& operator[](size_t i) { return val[i]; }
        constexpr const auto& operator[](size_t i) const { return val[i]; }
        
        static constexpr matrix id() {
            assert(H==W);
            matrix res(F{0});
            for (size_t i = 0; i < H; ++i) res.val[i][i] = F{1};
            return res;
        }
        

        constexpr matrix& operator+=(const matrix& rhs) {
            for (size_t i = 0; i < H; ++i)
                for (size_t j = 0; j < W; ++j)
                    val[i][j] += rhs[i][j];
            return *this;
        }
        constexpr matrix operator+(const matrix& rhs) const { return matrix(*this) += rhs; }

        constexpr matrix& operator-=(const matrix& rhs) {
            for (size_t i = 0; i < H; ++i)
                for (size_t j = 0; j < W; ++j)
                    val[i][j] -= rhs[i][j];
            return *this;
        }
        constexpr matrix operator-(const matrix& rhs) const { return matrix(*this) -= rhs; }

        constexpr matrix operator-() const { return matrix(0) - *this; }
        constexpr matrix operator+() const { return *this; }


        constexpr matrix& operator*=(const F& x) {
            for(size_t i = 0; i < H; i++){
                for(size_t j = 0; j < W; j++){
                    val[i][j] *= x;
                }   
            }
            return *this;
        }
        constexpr matrix operator*(const F& x) const { return matrix(*this) *= x; }

        constexpr matrix& operator/=(const F& x)  {
            for(size_t i = 0; i < H; i++){
                for(size_t j = 0; j < W; j++){
                    val[i][j] /= x;
                }   
            }
            return *this;
        }
        constexpr matrix operator/(const F& x) const { return matrix(*this) /= x; }


        template <size_t K>
        constexpr matrix<F, H, K> operator*(const matrix<F, W, K>& rhs) const {
            matrix<F, H, K> res(F{0});
            for (size_t i = 0; i < H; ++i) {
                for (size_t k = 0; k < W; ++k) {
                    if (val[i][k] == F{0}) continue; 
                    for (size_t j = 0; j < K; ++j) {
                        res[i][j] += val[i][k] * rhs[k][j];
                    }
                }
            }
            return res;
        }

        constexpr matrix& operator*=(const matrix& rhs) {
            assert(H==W);
            return *this = (*this) * rhs;
        }

        constexpr F det_naive(){ //最も普遍的に使える ただしO(N^4)
            assert(H==W);
            size_t n = H;
            if (n == 0) return F{1};
            auto a = *this;

            // dp[head][curr] : 現在の閉路の最小頂点(head)と現在位置(curr)での重み和
            std::vector<std::vector<F>> dp(n, std::vector<F>(n, F{}));
            for (int i = 0; i < n; ++i) {
                dp[i][i] = F{1};
            }

            // ステップ数（辺の本数）を 1 から n まで進める
            for (int step = 0; step < n; ++step) {
                std::vector<std::vector<F>> next_dp(n, std::vector<F>(n, F{}));
                for (int head = 0; head < n; ++head) {
                    for (int curr = head; curr < n; ++curr) {
                        if (dp[head][curr] == F{}) continue;

                        // 1. 閉路を継続する（next > head の頂点へ遷移）
                        for (int nxt = head + 1; nxt < n; ++nxt) {
                            next_dp[head][nxt] = next_dp[head][nxt] + dp[head][curr] * a[curr][nxt];
                        }

                        // 2. 閉路を閉じて（curr -> head）、次の新しい閉路を開始する
                        F closed_val = dp[head][curr] * a[curr][head];
                        if (step == n - 1) {
                            // 全N辺を使い切った場合、最後に (n-1) に集約する
                            next_dp[n - 1][n - 1] = next_dp[n - 1][n - 1] + closed_val;
                        } else {
                            // 閉路が1つ増えるごとに置換の符号が反転するためマイナスを掛ける
                            for (int nxt_head = head + 1; nxt_head < n; ++nxt_head) {
                                next_dp[nxt_head][nxt_head] = next_dp[nxt_head][nxt_head] - closed_val;
                            }
                        }
                    }
                }
                dp = std::move(next_dp);
            }

            // 置換全体の符号 (-1)^(n - 閉路数) を調整
            // 上記DPでは閉路を閉じるたびに -1 を掛けているため、
            // 閉路数が k 個のとき (-1)^(k-1) が掛かっている。
            // 本来の符号 (-1)^(n-k) と合わせるため、n が偶数のとき全体を反転する。
            F ans = dp[n - 1][n - 1];
            return (n % 2 == 0) ? -ans : ans;
        }

        constexpr F det_E(){ //Fがユークリッド整域であるとき O( N^3 + N^2 * log(d(N)) )
            assert(H==W);
            size_t n = H;
            F res{1};
            bool neg = false;
            auto a = *this;


            for (int col = 0; col < n; ++col) {
                for (int row = col + 1; row < n; ++row) {
                    while (!(a[row][col] == F{})) {
                        F q = a[col][col] / a[row][col];
                        if (!(q == F{})) {
                            for (int k = col; k < n; ++k) {
                                a[col][k] = a[col][k] - q * a[row][k];
                            }
                        }
                        std::swap(a[col], a[row]);
                        neg = !neg;
                    }
                }
                if (a[col][col] == F{}) return F{};
                res = res * a[col][col];
            }
            return neg ? -res : res;
        }

        constexpr F det(){  //Fに逆元が定義されているとき O( N^3 )
            assert(H==W);
            size_t n = H;
            F res{1};
            bool neg = false;
            auto a = *this;

            for (int col = 0; col < n; ++col) {
                int pivot = -1;
                for (int row = col; row < n; ++row) {
                    if (!(a[row][col] == F{})) {
                        pivot = row;
                        break;
                    }
                }
                if (pivot == -1) return F{};

                if (pivot != col) {
                    std::swap(a[pivot], a[col]);
                    neg = !neg;
                }

                res = res * a[col][col];
                F inv_pivot = a[col][col].inv();

                for (int row = col + 1; row < n; ++row) {
                    if (a[row][col] == F{}) continue;
                    F factor = a[row][col] * inv_pivot;
                    for (int k = col + 1; k < n; ++k) {
                        a[row][k] = a[row][k] - factor * a[col][k];
                    }
                }
            }
            return neg ? -res : res;
        }

        constexpr optional<matrix> inv_E(){ //ユークリッド整域上で O(N^3 + N^2 log(d(N)))
            assert(H==W);
            int n = H;
            matrix inverse{};
            auto a = *this;

            
            for (int i = 0; i < n; ++i) inverse[i][i] = F{1};

            // 1. 互除法で上三角行列にする
            for (int col = 0; col < n; ++col) {
                for (int row = col + 1; row < n; ++row) {
                    while (!(a[row][col] == F{})) {
                        F q = a[col][col] / a[row][col];
                        if (!(q == F{})) {
                            for (int k = col; k < n; ++k) {
                                a[col][k] = a[col][k] - q * a[row][k];
                            }
                            for (int k = 0; k < n; ++k) {
                                inverse[col][k] = inverse[col][k] - q * inverse[row][k];
                            }
                        }
                        std::swap(a[col], a[row]);
                        std::swap(inverse[col], inverse[row]);
                    }
                }
                if (a[col][col] == F{}) return std::nullopt;
            }

            // 2. 下から上へ後退代入し、対角成分が単元（1 を割り切るか）を検証
            for (int col = n - 1; col >= 0; --col) {
                F d = a[col][col];
                // d が単元（d * u == 1 となる u が存在）かチェック
                if (!(F{1} % d == F{})) return std::nullopt;
                F u = F{1} / d;

                for (int k = 0; k < n; ++k) {
                    inverse[col][k] = inverse[col][k] * u;
                }
                a[col][col] = F{1};

                for (int row = 0; row < col; ++row) {
                    F factor = a[row][col];
                    if (factor == F{}) continue;
                    for (int k = 0; k < n; ++k) {
                        inverse[row][k] = inverse[row][k] - factor * inverse[col][k];
                    }
                    a[row][col] = F{};
                }
            }
            return inverse;
        }


        constexpr optional<matrix> inv(){ //逆元があって O(N^3)
            assert(H==W);
            int n = H;
            matrix inverse{};
            for (int i = 0; i < n; ++i) inverse[i][i] = F{1};
            auto a = *this;


            for (int col = 0; col < n; ++col) {
                int pivot = -1;
                for (int row = col; row < n; ++row) {
                    if (!(a[row][col] == F{})) {
                        pivot = row;
                        break;
                    }
                }
                if (pivot == -1) return std::nullopt;

                if (pivot != col) {
                    std::swap(a[pivot], a[col]);
                    std::swap(inverse[pivot], inverse[col]);
                }

                F inv_pivot = a[col][col].inv();
                for (int k = 0; k < n; ++k) {
                    a[col][k] = a[col][k] * inv_pivot;
                    inverse[col][k] = inverse[col][k] * inv_pivot;
                }

                for (int row = 0; row < n; ++row) {
                    if (row == col || a[row][col] == F{}) continue;
                    F factor = a[row][col];
                    for (int k = 0; k < n; ++k) {
                        a[row][k] = a[row][k] - factor * a[col][k];
                        inverse[row][k] = inverse[row][k] - factor * inverse[col][k];
                    }
                }
            }
            return inverse;
        }


        constexpr matrix pow(uint64_t n){ //負数は入りません（逆元を別途構築しろ）
            assert(H==W);
            matrix res = id();
            matrix base = *this;
            while(n>0){
                if(n&1) res *= base;
                base *= base;
                n>>=1;
            }
            return res;
        }

        template <typename Func> 
        const auto map(Func&& f) const {
            using G = std::invoke_result_t<Func, const F&>;
            matrix<G, H, W> res;
            for (size_t i = 0; i < H; ++i) {
                for (size_t j = 0; j < W; ++j) {
                    res[i][j] = f(val[i][j]);
                }
            }
            return res;
        }

    private:
        template <size_t... Is, size_t... Js>
        constexpr matrix(F x, std::index_sequence<Is...>, std::index_sequence<Js...>)
            : val{{ ((void)Is, std::array<F, W>{((void)Js, x)...})... }} {}
    };

    template<typename F>
    struct dynamic_matrix{
        dynamic_matrix() = default;

        dynamic_matrix(size_t h, size_t w, const F& x = F{})
            : val(h, std::vector<F>(w, x)), width_(w) {}

        explicit dynamic_matrix(std::vector<std::vector<F>> values)
            : val(std::move(values)), width_(val.empty() ? 0 : val.front().size()) {
            for (const auto& row : val) {
                if (row.size() != width_) {
                    throw std::invalid_argument("matrix rows must have equal lengths");
                }
            }
        }

        dynamic_matrix(std::initializer_list<std::initializer_list<F>> values)
            : width_(values.size() == 0 ? 0 : values.begin()->size()) {
            val.reserve(values.size());
            for (const auto& row : values) {
                if (row.size() != width_) {
                    throw std::invalid_argument("matrix rows must have equal lengths");
                }
                val.emplace_back(row);
            }
        }

        size_t height() const noexcept { return val.size(); }
        size_t width() const noexcept { return width_; }

        std::vector<F>& operator[](size_t i) { return val[i]; }
        const std::vector<F>& operator[](size_t i) const { return val[i]; }

        static dynamic_matrix id(size_t n) {
            dynamic_matrix res(n, n, F{});
            for (size_t i = 0; i < n; ++i) res[i][i] = F{1};
            return res;
        }

        dynamic_matrix& operator+=(const dynamic_matrix& rhs) {
            require_same_size(rhs);
            for (size_t i = 0; i < height(); ++i)
                for (size_t j = 0; j < width_; ++j)
                    val[i][j] += rhs[i][j];
            return *this;
        }
        dynamic_matrix operator+(const dynamic_matrix& rhs) const {
            return dynamic_matrix(*this) += rhs;
        }

        dynamic_matrix& operator-=(const dynamic_matrix& rhs) {
            require_same_size(rhs);
            for (size_t i = 0; i < height(); ++i)
                for (size_t j = 0; j < width_; ++j)
                    val[i][j] -= rhs[i][j];
            return *this;
        }
        dynamic_matrix operator-(const dynamic_matrix& rhs) const {
            return dynamic_matrix(*this) -= rhs;
        }

        dynamic_matrix operator-() const {
            return dynamic_matrix(height(), width_, F{}) - *this;
        }
        dynamic_matrix operator+() const { return *this; }

        dynamic_matrix& operator*=(const F& x) {
            for (auto& row : val)
                for (auto& value : row)
                    value *= x;
            return *this;
        }
        dynamic_matrix operator*(const F& x) const {
            return dynamic_matrix(*this) *= x;
        }

        dynamic_matrix& operator/=(const F& x) {
            for (auto& row : val)
                for (auto& value : row)
                    value /= x;
            return *this;
        }
        dynamic_matrix operator/(const F& x) const {
            return dynamic_matrix(*this) /= x;
        }

        dynamic_matrix operator*(const dynamic_matrix& rhs) const {
            if (width_ != rhs.height()) {
                throw std::invalid_argument("matrix dimensions do not match for multiplication");
            }
            dynamic_matrix res(height(), rhs.width_, F{});
            for (size_t i = 0; i < height(); ++i) {
                for (size_t k = 0; k < width_; ++k) {
                    if (val[i][k] == F{}) continue;
                    for (size_t j = 0; j < rhs.width_; ++j) {
                        res[i][j] += val[i][k] * rhs[k][j];
                    }
                }
            }
            return res;
        }

        dynamic_matrix& operator*=(const dynamic_matrix& rhs) {
            require_square();
            if (rhs.height() != height() || rhs.width_ != width_) {
                throw std::invalid_argument("matrix dimensions do not match for multiplication");
            }
            return *this = *this * rhs;
        }

        F det_naive() const {
            require_square();
            const size_t n = height();
            if (n == 0) return F{1};

            std::vector<std::vector<F>> dp(n, std::vector<F>(n, F{}));
            for (size_t i = 0; i < n; ++i) dp[i][i] = F{1};

            for (size_t step = 0; step < n; ++step) {
                std::vector<std::vector<F>> next_dp(n, std::vector<F>(n, F{}));
                for (size_t head = 0; head < n; ++head) {
                    for (size_t curr = head; curr < n; ++curr) {
                        if (dp[head][curr] == F{}) continue;

                        for (size_t nxt = head + 1; nxt < n; ++nxt) {
                            next_dp[head][nxt] = next_dp[head][nxt] + dp[head][curr] * val[curr][nxt];
                        }

                        F closed_val = dp[head][curr] * val[curr][head];
                        if (step == n - 1) {
                            next_dp[n - 1][n - 1] = next_dp[n - 1][n - 1] + closed_val;
                        } else {
                            for (size_t nxt_head = head + 1; nxt_head < n; ++nxt_head) {
                                next_dp[nxt_head][nxt_head] = next_dp[nxt_head][nxt_head] - closed_val;
                            }
                        }
                    }
                }
                dp = std::move(next_dp);
            }

            F ans = dp[n - 1][n - 1];
            return (n % 2 == 0) ? -ans : ans;
        }

        F det_E() const {
            require_square();
            const size_t n = height();
            F res{1};
            bool neg = false;
            auto a = *this;

            for (size_t col = 0; col < n; ++col) {
                for (size_t row = col + 1; row < n; ++row) {
                    while (!(a[row][col] == F{})) {
                        F q = a[col][col] / a[row][col];
                        if (!(q == F{})) {
                            for (size_t k = col; k < n; ++k) {
                                a[col][k] = a[col][k] - q * a[row][k];
                            }
                        }
                        std::swap(a[col], a[row]);
                        neg = !neg;
                    }
                }
                if (a[col][col] == F{}) return F{};
                res = res * a[col][col];
            }
            return neg ? -res : res;
        }

        F det() const {
            require_square();
            const size_t n = height();
            F res{1};
            bool neg = false;
            auto a = *this;

            for (size_t col = 0; col < n; ++col) {
                size_t pivot = n;
                for (size_t row = col; row < n; ++row) {
                    if (!(a[row][col] == F{})) {
                        pivot = row;
                        break;
                    }
                }
                if (pivot == n) return F{};

                if (pivot != col) {
                    std::swap(a[pivot], a[col]);
                    neg = !neg;
                }

                res = res * a[col][col];
                F inv_pivot = a[col][col].inv();

                for (size_t row = col + 1; row < n; ++row) {
                    if (a[row][col] == F{}) continue;
                    F factor = a[row][col] * inv_pivot;
                    for (size_t k = col + 1; k < n; ++k) {
                        a[row][k] = a[row][k] - factor * a[col][k];
                    }
                }
            }
            return neg ? -res : res;
        }

        optional<dynamic_matrix> inv_E() const {
            require_square();
            const size_t n = height();
            dynamic_matrix inverse(n, n, F{});
            auto a = *this;

            for (size_t i = 0; i < n; ++i) inverse[i][i] = F{1};

            for (size_t col = 0; col < n; ++col) {
                for (size_t row = col + 1; row < n; ++row) {
                    while (!(a[row][col] == F{})) {
                        F q = a[col][col] / a[row][col];
                        if (!(q == F{})) {
                            for (size_t k = col; k < n; ++k) {
                                a[col][k] = a[col][k] - q * a[row][k];
                            }
                            for (size_t k = 0; k < n; ++k) {
                                inverse[col][k] = inverse[col][k] - q * inverse[row][k];
                            }
                        }
                        std::swap(a[col], a[row]);
                        std::swap(inverse[col], inverse[row]);
                    }
                }
                if (a[col][col] == F{}) return std::nullopt;
            }

            for (size_t col = n; col > 0; --col) {
                const size_t i = col - 1;
                F d = a[i][i];
                if (!(F{1} % d == F{})) return std::nullopt;
                F u = F{1} / d;

                for (size_t k = 0; k < n; ++k) inverse[i][k] = inverse[i][k] * u;
                a[i][i] = F{1};

                for (size_t row = 0; row < i; ++row) {
                    F factor = a[row][i];
                    if (factor == F{}) continue;
                    for (size_t k = 0; k < n; ++k) {
                        inverse[row][k] = inverse[row][k] - factor * inverse[i][k];
                    }
                    a[row][i] = F{};
                }
            }
            return inverse;
        }

        optional<dynamic_matrix> inv() const {
            require_square();
            const size_t n = height();
            dynamic_matrix inverse(n, n, F{});
            for (size_t i = 0; i < n; ++i) inverse[i][i] = F{1};
            auto a = *this;

            for (size_t col = 0; col < n; ++col) {
                size_t pivot = n;
                for (size_t row = col; row < n; ++row) {
                    if (!(a[row][col] == F{})) {
                        pivot = row;
                        break;
                    }
                }
                if (pivot == n) return std::nullopt;

                if (pivot != col) {
                    std::swap(a[pivot], a[col]);
                    std::swap(inverse[pivot], inverse[col]);
                }

                F inv_pivot = a[col][col].inv();
                for (size_t k = 0; k < n; ++k) {
                    a[col][k] = a[col][k] * inv_pivot;
                    inverse[col][k] = inverse[col][k] * inv_pivot;
                }

                for (size_t row = 0; row < n; ++row) {
                    if (row == col || a[row][col] == F{}) continue;
                    F factor = a[row][col];
                    for (size_t k = 0; k < n; ++k) {
                        a[row][k] = a[row][k] - factor * a[col][k];
                        inverse[row][k] = inverse[row][k] - factor * inverse[col][k];
                    }
                }
            }
            return inverse;
        }

        dynamic_matrix pow(uint64_t n) const {
            require_square();
            dynamic_matrix res = id(height());
            dynamic_matrix base = *this;
            while (n > 0) {
                if (n & 1) res *= base;
                base *= base;
                n >>= 1;
            }
            return res;
        }

        template <typename Func>
        auto map(Func&& f) const {
            using G = std::invoke_result_t<Func, const F&>;
            dynamic_matrix<G> res(height(), width_);
            for (size_t i = 0; i < height(); ++i) {
                for (size_t j = 0; j < width_; ++j) {
                    res[i][j] = f(val[i][j]);
                }
            }
            return res;
        }

    private:
        std::vector<std::vector<F>> val;
        size_t width_ = 0;

        void require_square() const {
            if (height() != width_) {
                throw std::invalid_argument("operation requires a square matrix");
            }
        }

        void require_same_size(const dynamic_matrix& rhs) const {
            if (height() != rhs.height() || width_ != rhs.width_) {
                throw std::invalid_argument("matrix dimensions do not match");
            }
        }
    };
}



/**
 * @brief 行列
 */
