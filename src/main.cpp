#include <algorithm>
#include <atomic>
#include <chrono>
#include <iostream>
#include <mutex>
#include <numeric>
#include <random>
#include <stdexcept>
#include <thread>
#include <vector>
using Edge=std::pair<int,int>;
// Link larger root to smaller root: parent pointers always decrease.
class Sequential {
    std::vector<int> p;
public:
    explicit Sequential(int n):p(n){std::iota(p.begin(),p.end(),0);}
    int root(int x){while(p[x]!=x){p[x]=p[p[x]];x=p[x];}return x;}
    void join(int a,int b){a=root(a);b=root(b);if(a!=b)p[std::max(a,b)]=std::min(a,b);}
};
class Locked {
    Sequential d; std::mutex m;
public:
    explicit Locked(int n):d(n){}
    int root(int x){std::lock_guard<std::mutex> l(m);return d.root(x);}
    void join(int a,int b){std::lock_guard<std::mutex> l(m);d.join(a,b);}
};
class Atomic {
    std::vector<std::atomic<int>> p;
public:
    explicit Atomic(int n):p(n){for(int i=0;i<n;++i)p[i].store(i);}
    int root(int x){for(;;){int y=p[x].load();if(y==x)return x;int z=p[y].load();p[x].compare_exchange_strong(y,z);x=z;}}
    void join(int a,int b){for(;;){a=root(a);b=root(b);if(a==b)return;int hi=std::max(a,b),lo=std::min(a,b),expected=hi;if(p[hi].compare_exchange_strong(expected,lo))return;}}
};
// Root locks protect union updates; atomic parents permit concurrent traversal.
class FineLocked {
    std::vector<std::atomic<int>> p;
    std::vector<std::mutex> locks;
public:
    explicit FineLocked(int n):p(n),locks(n){for(int i=0;i<n;++i)p[i].store(i);}
    int root(int x){for(;;){int y=p[x].load();if(y==x)return x;int z=p[y].load();p[x].compare_exchange_strong(y,z);x=z;}}
    void join(int a,int b){
        for(;;){
            int x=root(a),y=root(b);
            if(x==y)return;
            int lo=std::min(x,y),hi=std::max(x,y);
            std::scoped_lock guard(locks[lo],locks[hi]);
            if(p[lo].load()!=lo || p[hi].load()!=hi)continue;
            p[hi].store(lo);return;
        }
    }
};
template<class D> double run(D& d,const std::vector<Edge>& edges,int threads){
    auto start=std::chrono::steady_clock::now();
    std::vector<std::thread> workers;
    for(int t=0;t<threads;++t)workers.emplace_back([&,t]{for(size_t i=edges.size()*t/threads;i<edges.size()*(t+1)/threads;++i)d.join(edges[i].first,edges[i].second);});
    for(auto& w:workers)w.join();
    return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();
}
template<class D> void verify(D& d,const std::vector<int>& expected){for(size_t i=0;i<expected.size();++i)if(d.root(static_cast<int>(i))!=expected[i])throw std::runtime_error("partition mismatch");}
void experiment(int n,int m,bool clustered,bool bench){
    std::mt19937 rng(42);std::vector<Edge> edges;edges.reserve(m);
    // Keep separate components so an all-connected result cannot hide errors.
    int block=clustered?100:1000;
    for(int i=0;i<m;++i){int a=rng()%n;int base=a/block*block;int b=base+rng()%std::min(block,n-base);edges.emplace_back(a,b);}
    Sequential s(n);double baseline=run(s,edges,1);std::vector<int> expected(n);for(int i=0;i<n;++i)expected[i]=s.root(i);
    if(bench)std::cout<<(clustered?"clustered":"partitioned")<<",sequential,1,"<<baseline<<'\n';
    for(int t:{1,2,4,8}){Locked l(n);Atomic a(n);FineLocked f(n);double lt=run(l,edges,t),at=run(a,edges,t);double ft=run(f,edges,t);verify(l,expected);verify(a,expected);verify(f,expected);if(bench){std::cout<<(clustered?"clustered":"partitioned")<<",mutex,"<<t<<','<<lt<<'\n';std::cout<<(clustered?"clustered":"partitioned")<<",atomic,"<<t<<','<<at<<'\n';std::cout<<(clustered?"clustered":"partitioned")<<",fine_locked,"<<t<<','<<ft<<'\n';}}
}
int main(int argc,char** argv){try{bool bench=argc>1&&std::string(argv[1])=="--bench";if(bench)std::cout<<"workload,implementation,threads,elapsed_ms\n";for(int rep=0;rep<(bench?5:3);++rep){experiment(bench?100000:1003,bench?500000:10000,false,bench);experiment(bench?100000:1003,bench?500000:10000,true,bench);}std::cerr<<"Partition checks passed\n";return 0;}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
