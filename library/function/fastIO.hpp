#pragma once
#include <sys/mman.h>
#include <sys/stat.h>
#include <stdio.h>
#include <array>
#include <string.h>


namespace nosulib{
    using ll = long long;
    using lll = __int128;
    // 参考 https://trap.jp/post/2887/
    struct fastIn{
        char* buf;
        char* pos = buf;
        fastIn() {
            struct stat st;
            fstat(0, &st);
            buf = (char*)mmap(nullptr, st.st_size, PROT_READ, MAP_PRIVATE, 0, 0);
            pos = buf;
        }
        ll nextNum(){
            ll ret = 0; bool m = false;
            while (*pos != '-' && (*pos < '0' || *pos > '9') ) pos++;
            if(*pos == '-'){ m = true; pos++; } 
            while ('0' <= *pos && *pos <= '9'){
                ret = ret*10+(*pos - '0');
                pos++;
            }
            return ret * (m?-1:1);
        }
        lll nextNum128(){
            ll ret = 0; bool m = false;
            while (*pos != '-' && (*pos < '0' || *pos > '9') ) pos++;
            if(*pos == '-'){ m = true; pos++; } 
            while ('0' <= *pos && *pos <= '9'){
                ret = ret*10+(*pos - '0');
                pos++;
            }
            return ret * (m?-1:1);
        }
        
    } fIn;

    static constexpr auto makeLUT () {
        std::array<char, 40000> res{};
        char *p = res.data();
        char a = '0', b = '0', c = '0', d = '0';
        do {
            *p++ = a, *p++ = b, *p++ = c, *p++ = d;
        } while (
            d++ < '9' || (d = '0',
                c++ < '9' || (c = '0',
                    b++ < '9' || (b = '0', a++ < '9')
                )
            )
        );
        return res;
    };
    static constexpr auto LUT = makeLUT();

    struct fastOut{
        char buf[1<<26];
        char* pos = buf;
        ~fastOut(){
            fwrite(buf, 1, pos-buf, stdout);
        }

        static constexpr lll p10(int n){
            lll res = 1;
            for(int i = 0; i < n; i++) res *= 10;
            return res;
        }

        int getlen(lll x){
            lll r = 10; int i;
            for(i=1;i<39;i++){
                if(x < r) break;
                r*=10;
            }
            return i;
        }


        void printNum(lll x){
            if(x==0) {*pos++ = '0'; return;}
            if(x<0) {*pos++ = '-'; printNum(-x); return;}
            int len = getlen(x);
            char* p = pos + len;
            pos = p;
            while(x>10000){
                int rem = x%10000;
                x /= 10000;
                p -= 4;
                memcpy(p, &LUT[rem*4], 4);
            }
            while(x>=10){
                *--p = (x%10) + '0';
                x /= 10;
            }
            *--p = x + '0';
        }

        void printChar(char c){
            *pos++ = c;
        }
    } fOut;
}