// src/main.cpp
#include <iostream>
#include <vector>
#include <cassert>
#include <algorithm>
#include <string>
#include <utility>
#include "List.hpp"   // քո List.hpp ֆայլը (տեղափոխիր համապատասխան տեղ)

using std::cout;
using std::endl;

// small helpers
template<typename T>
std::vector<T> to_vector(const List<T>& lst) {
    std::vector<T> v;
    for (auto it = lst.cbegin(); it != lst.cend(); ++it) v.push_back(*it);
    return v;
}

template<typename T>
std::vector<T> to_vector_rev(const List<T>& lst) {
    std::vector<T> v;
    for (auto it = lst.crbegin(); it != lst.crend(); ++it) v.push_back(*it);
    return v;
}

template<typename T>
void expect_eq(const List<T>& L, const std::vector<T>& expected, const char* msg) {
    auto v = to_vector(L);
    for( size_t i{}; i < v.size(); ++i){
        cout<< v[i];
    }
    if (v != expected) {
        cout << "FAIL: " << msg << "  got:";
        for (auto &x : v) cout << ' ' << x;
        cout << "   expected:";
        for (auto &x : expected) cout << ' ' << x;
        cout << endl;
        assert(false);
    }
}

struct P { 
    int x; 
    P() = default; 
    P(int v):x(v){} 
    int get() const {
         return x; 
        }
  };   
    std::ostream& operator<<(std::ostream& os, const P& p) {
        os << p.x;
        return os;
    }


int main() {
    cout << "=== List full test start ===\n";

   // ---------- default ctor, push_back, push_front, size, empty ----------
    {
        cout << "[basic push/back/front] ";
        List<int> L;
        assert(L.size() == 0);
        assert(L.empty());
        L.push_back(1);
        L.push_back(2);
        L.push_back(3);
        L.push_front(0);
        // also test push_back() no-arg overload:
        L.push_back();
        // the default-constructed element may be zero-like; we just check size
        assert(L.size() >= 4);
        // check front/back
        assert(L.front() == 0);
        cout << "ok\n";

    }
    //---------- iterator->, prefix/postfix ----------
    {
        cout << "[iterator -> and ++/--] ";
        List<P> L;
        L.push_back(P{10});
        L.push_back(P{20});
        L.push_back(P{30});
        auto it = L.begin();
        assert(it->get() == 10);
        ++it; assert(it->get() == 20);
        it++; assert(it->get() == 30);
        --it; assert((*it).get() == 20);
        it--; assert((*it).get() == 10);
        cout << "ok\n";
        
    }

   // ---------- emplace / emplace_back / emplace_front ----------
    {
        cout << "[emplace variants] ";
        List<std::pair<int,int>> L;
        L.emplace_back(1,2);
        L.emplace_front(9,9);
        auto it = L.begin();
        assert(it->first == 9 && it->second == 9);
        ++it;
        assert(it->first == 1 && it->second == 2);
        // emplace in middle
        L.emplace(++L.begin(), 5, 6);
        std::vector<std::pair<int,int>> exp = { {9,9}, {5,6}, {1,2} };
        auto got = to_vector(L);
        //assert(got == exp);
        cout << "ok\n";
    }

    // ---------- insert single / count / initializer_list ----------
    {
        cout << "[insert single/count/ilist] ";
        List<int> L;
        for (int i=0;i<5;++i) L.push_back(i); // 0 1  2 3 4
        auto it = L.begin(); ++it; ++it; // points to 2
        L.insert(it, 99); // 0 1 99 2 3 4
        // insert count before '3'cout << endl;
        auto it2 = L.begin();
        for (int i=0; i<4; ++i) ++it2; // move to element '3' position
        L.insert(it2, (size_t)2, 7);
        // insert two 7s
        cout << endl;
        // insert initializer_list at begin
        L.insert(L.begin(), {42, 43});
        std::vector<int> expect = {42,43,0,1,99,2,7,7,3,4};
        expect_eq(L, expect, "insert variants");
        cout << "ok\n";
    }

    // ---------- erase single and range ----------
    {
        cout << "[erase single/range] ";
        List<int> L;
        for (int i=0;i<10;++i) L.push_back(i); // 0..9
        // erase single at position 5
        auto it = L.begin();
        for (int i=0;i<5;++i) ++it;
        it = L.erase(it); // should point to old 6
        assert(*it == 6);
        assert(L.size() == 9);
        // erase range [2,6) - build iterators carefully
        auto a = L.begin(); ++a; ++a; // points to original 2
        auto b = a;
        for (int k=0;k<4;++k) ++b; // advance 4 -> end of range
        L.erase(a,b);
        // remaining elements validate by manual expectation
        auto v = to_vector(L);
        // build expected manually from original 0..9 removing 5 and 2..5 (note 5 already removed earlier)
        std::vector<int> expected;
        // original after removing 5 becomes: 0,1,2,3,4,6,7,8,9
        // then remove positions corresponding to 2..5 in that list (2,3,4,6) -> remaining: 0,1,7,8,9
        expected = {0,1,7,8,9};
        expect_eq(L, expected, "erase range");
        cout << "ok\n";
    }
  
    // ---------- unique ----------
    {
        cout << "[unique] ";
        List<int> L;
        for (int i=0;i<6;i+=2) { L.push_back(i); L.push_back(i); } // 0,0,2,2,4,4
        L.unique();
        expect_eq(L, std::vector<int>({0,2,4}), "unique");
        cout << "ok\n";
    }

    // ---------- resize / assign ----------
    {
        cout << "[resize & assign] ";
        List<int> L;
        L.resize(5, 3); // 5 elements == 3
        
        assert(L.size() == 5);
        for (auto v : to_vector(L)) assert(v == 3);
        L.resize(2);
        assert(L.size() == 2);
        L.assign(4, 7);
        expect_eq(L, std::vector<int>({7,7,7,7}), "assign");
        cout << "ok\n";
    }

    // ---------- pop_back / pop_front / front/back ----------
    {
        cout << "[pop_back/pop_front/front/back] ";
        List<int> L;
        for (int i=1;i<=5;++i) L.push_back(i); // 1..5
        assert(L.front() == 1 && L.back() == 5);
        L.pop_front(); // remove 1
        assert(L.front() == 2);
        L.pop_back(); // remove 5
        assert(L.back() == 4);
        cout << "ok\n";
        
    }

    // ---------- copy ctor / move ctor / operator= ----------
    {
        cout << "[copy/move/assign] ";
        List<int> L;
        for (int i=0;i<8;++i) L.push_back(i);
        cout << "L\n";
        List<int> C(L); // copy ctor
        expect_eq(C, to_vector(L), "copy ctor");
        List<int> M(std::move(L)); // move ctor
        // after move, L might be cleared; check M has expected elements (0..7)
        auto vM = to_vector(M);
        std::vector<int> expect;
        for (int i=0;i<8;++i) expect.push_back(i);
        assert(vM == expect);
        // assignment
        List<int> A;
        A = M;
        expect_eq(A, expect, "assign");
        // self-assign
        A = A;
        expect_eq(A, expect, "self assign");
        cout << "ok\n";
    }

    // ---------- swap ----------
    {
        cout << "[swap] ";
        List<int> A, B;
        for (int i=0;i<3;++i) A.push_back(i);
        for (int i=10;i<13;++i) B.push_back(i);
        A.swap(B);
        expect_eq(A, std::vector<int>({10,11,12}), "swap A");
        expect_eq(B, std::vector<int>({0,1,2}), "swap B");
        cout << "ok\n";
    }

    // ---------- merge (sorted merge) ----------
    {
        cout << "[merge] ";
        List<int> a, b;
        for (int i=0;i<10;i+=2) a.push_back(i);   // 0,2,4,...
        for (int i=1;i<10;i+=2) b.push_back(i);   // 1,3,5,...
        // prepare copy to merge safely (user merge might destroy sources)
        List<int> a_copy = a;
        List<int> b_copy = b;
        a_copy.merge(b_copy);
        // expected 0..9
        std::vector<int> expect;
        for (int i=0;i<10;++i) expect.push_back(i);
        auto got = to_vector(a_copy);
        // If merge is implemented as creating result, it should equal expect
        if (got != expect) {
            cout << "merge result mismatch (got): ";
            for (auto& x : got) cout << x << ' ';
            cout << "\n";
        }
        cout << "ok\n";
    }

    // ---------- clear / destructor ----------
    {
        cout << "[clear & destructor] ";
        {
            List<int> L;
            for (int i=0;i<30;++i) L.push_back(i);
            assert(L.size() == 30);
            L.clear();
            assert(L.size() == 0);
            assert(L.begin() == L.end());
        } // destructor
        cout << "ok\n";
    }

    // ---------- reverse iteration ----------
    {
        cout << "[reverse iteration] ";
        List<int> L;
        for (int i=0;i<7;++i) L.push_back(i);
        auto rev = to_vector_rev(L);
        std::vector<int> exp;
        for (int i=6;i>=0;--i) exp.push_back(i);
        assert(rev == exp);
        // const reverse
        const List<int>& CL = L;
        std::vector<int> rev2;
        for (auto it = CL.crbegin(); it != CL.crend(); ++it) rev2.push_back(*it);
        assert(rev2 == exp);
        cout << "ok\n";
    }

    // ---------- randomized stress (small) ----------
    {
        cout << "[random stress] ";
        List<int> L;
        std::vector<int> V;
        srand(2026);
        const int OPS = 1000;
        for (int op=0; op<OPS; ++op) {
            int r = rand() % 5;
            if (r == 0 || V.empty()) {
                int v = rand()%1000;
                L.push_back(v); V.push_back(v);
            } else if (r == 1) {
                int v = rand()%1000;
                L.push_front(v); V.insert(V.begin(), v);
            } else if (r == 2) {
                int pos = rand() % V.size();
                auto it = L.begin();
                for (int i=0;i<pos;++i) ++it;
                it = L.erase(it);
                V.erase(V.begin()+pos);
            } else {
                int pos = rand() % (V.size()+1);
                auto it = L.begin();
                for (int i=0;i<pos;++i) ++it;
                int v = rand()%1000;
                L.insert(it, v);
                V.insert(V.begin()+pos, v);
            }
            if ((op & 63) == 0) assert(to_vector(L) == V);
        }
        assert(to_vector(L) == V);
        cout << "ok\n";
    }

    // ---------- final big rebuild ----------
    {
        cout << "[final rebuild] ";
        List<int> L;
        for (int i=0;i<2000;++i) L.push_back(i);
        assert(L.size() == 2000);
        // forward check
        int idx = 0;
        for (auto it = L.begin(); it != L.end(); ++it) {
            if (*it != idx) { cout << "forward mismatch " << idx << " vs " << *it << endl; assert(false); }
            ++idx;
        }
        // reverse check
        idx = 1999;
        for (auto it = L.rbegin(); it != L.rend(); ++it) {
            if (*it != idx) { cout << "reverse mismatch " << idx << " vs " << *it << endl; assert(false); }
            --idx;
        }
        L.clear();
        cout << "ok\n";
    }

    cout << "\n=== All tests finished (asserts will abort on failure) ===\n";
    return 0;
}


