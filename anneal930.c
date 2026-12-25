#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdint.h>
static int R,D,M,W; // W words
static uint64_t *prefix; // (M+2D+2) x W
static unsigned long long rngstate;
static double rnd(){ rngstate^=rngstate<<13; rngstate^=rngstate>>7; rngstate^=rngstate<<17; return (rngstate>>11)*(1.0/9007199254740992.0); }
static int rndint(int n){ return (int)(rnd()*n); }
int main(int argc,char**argv){
    R=atoi(argv[1]); D=atoi(argv[2]); M=atoi(argv[3]); long iters=atol(argv[4]); int restarts=atoi(argv[5]);
    unsigned long long seed=argc>6?strtoull(argv[6],0,10):1;
    rngstate=88172645463325252ULL^seed*1000003ULL;
    int LIM=M+2*D+2;
    // sieve primes
    char *comp=calloc(LIM+1,1); int primes[100000]; int np=0;
    for(int i=2;i<=LIM;i++){ if(!comp[i]){primes[np++]=i; if((long)i*i<=LIM) for(int j=i*i;j<=LIM;j+=i) comp[j]=1;} }
    W=(np+63)/64;
    prefix=calloc((size_t)LIM*W,sizeof(uint64_t));
    for(int n=2;n<LIM;n++){
        memcpy(&prefix[(size_t)n*W],&prefix[(size_t)(n-1)*W],W*sizeof(uint64_t));
        int x=n;
        for(int i=0;i<np && primes[i]*primes[i]<=x;i++){
            int p=primes[i],c=0;
            while(x%p==0){x/=p;c^=1;}
            if(c) prefix[(size_t)n*W+i/64]^=1ULL<<(i%64);
        }
        if(x>1){
            // find index of x
            int lo=0,hi=np-1;
            while(lo<hi){int mid=(lo+hi)/2; if(primes[mid]<x) lo=mid+1; else hi=mid;}
            prefix[(size_t)n*W+lo/64]^=1ULL<<(lo%64);
        }
    }
    // prefix[n] currently xor kvec(2..n); need prefix0: shift semantics: ik(s,L)=pref[s+L-1]^pref[s-1] with pref[0]=pref[1]=0 OK since loop starts n=2 copying pref[1]=0
    int *starts=malloc(R*sizeof(int)), *lens=malloc(R*sizeof(int));
    int *bst=malloc(R*sizeof(int)), *bln=malloc(R*sizeof(int));
    uint64_t *V=malloc(W*sizeof(uint64_t)), *V2=malloc(W*sizeof(uint64_t));
    int best=1000000;
    struct timespec t0,t1; clock_gettime(CLOCK_MONOTONIC,&t0);
    for(int restart=0;restart<restarts;restart++){
        for(int i=0;i<R;i++){starts[i]=1+rndint(M-D); lens[i]=D;}
        memset(V,0,W*sizeof(uint64_t));
        for(int i=0;i<R;i++) for(int w=0;w<W;w++) V[w]^=prefix[(size_t)(starts[i]+lens[i]-1)*W+w]^prefix[(size_t)(starts[i]-1)*W+w];
        // objective function inline via lambda-like recompute penalty
        for(long it=0;it<iters;it++){
            double frac=(double)it/iters;
            double T=1.2*(1-frac)+0.02;
            int i=rndint(R);
            int os=starts[i], ol=lens[i];
            int ns=os, nl=ol;
            double u=rnd();
            if(u<0.25) nl=D+rndint(D+1);
            else if(u<0.55) ns=1+rndint(M-D);
            else { ns=os+rndint(161)-80; if(ns<1)ns=1; if(ns>M-D)ns=M-D; }
            for(int w=0;w<W;w++) V2[w]=V[w]^prefix[(size_t)(os+ol-1)*W+w]^prefix[(size_t)(os-1)*W+w]^prefix[(size_t)(ns+nl-1)*W+w]^prefix[(size_t)(ns-1)*W+w];
            int pc=0; for(int w=0;w<W;w++) pc+=__builtin_popcountll(V2[w]);
            // penalty with new interval
            starts[i]=ns; lens[i]=nl;
            int pen=0;
            for(int a=0;a<R;a++) for(int b=a+1;b<R;b++){
                int lo=starts[a]>starts[b]?starts[a]:starts[b];
                int hi=(starts[a]+lens[a])<(starts[b]+lens[b])?(starts[a]+lens[a]):(starts[b]+lens[b]);
                if(hi>lo) pen+=10*(hi-lo);
            }
            int obj=pc+pen;
            // current objective: need cur; maintain
            static int cur; if(it==0&&restart>=0){ /* compute below first time via flag */ }
            // We'll maintain cur in outer variable via static hack: use best-tracking separate
            // Instead: accept based on delta vs curObj stored in array element? Simplify: keep curObj variable outside loop not possible here; use static
            if(it==0){
                int pc0=0; for(int w=0;w<W;w++) pc0+=__builtin_popcountll(V[w]);
                // penalty before move approx recompute with old
                starts[i]=os; lens[i]=ol; int pen0=0;
                for(int a=0;a<R;a++) for(int b=a+1;b<R;b++){
                    int lo=starts[a]>starts[b]?starts[a]:starts[b];
                    int hi=(starts[a]+lens[a])<(starts[b]+lens[b])?(starts[a]+lens[a]):(starts[b]+lens[b]);
                    if(hi>lo) pen0+=10*(hi-lo);
                }
                cur=pc0+pen0; starts[i]=ns; lens[i]=nl;
            }
            if(obj<=cur || rnd()<exp((cur-obj)/T)){
                cur=obj; memcpy(V,V2,W*sizeof(uint64_t));
                if(obj<best){best=obj; memcpy(bst,starts,R*sizeof(int)); memcpy(bln,lens,R*sizeof(int));
                    clock_gettime(CLOCK_MONOTONIC,&t1);
                    printf("r=%d d=%d best=%d restart=%d iter=%ld t=%.1f\n",R,D,best,restart,it,(t1.tv_sec-t0.tv_sec)+1e-9*(t1.tv_nsec-t0.tv_nsec)); fflush(stdout);
                    if(best==0) goto done;
                }
            }else{ starts[i]=os; lens[i]=ol; }
        }
    }
done:
    printf("FINAL r=%d d=%d M=%d best=%d intervals:",R,D,M,best);
    // sort bst by start
    for(int i=0;i<R;i++) for(int j=i+1;j<R;j++) if(bst[j]<bst[i]){int t=bst[i];bst[i]=bst[j];bst[j]=t;t=bln[i];bln[i]=bln[j];bln[j]=t;}
    for(int i=0;i<R;i++) printf(" [%d,%d]",bst[i],bst[i]+bln[i]-1);
    printf("\n");
    return 0;
}
