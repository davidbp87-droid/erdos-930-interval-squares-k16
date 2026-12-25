import sys, itertools
def primes_upto(n):
    sieve=[True]*(n+1); ps=[]
    for i in range(2,n+1):
        if sieve[i]:
            ps.append(i)
            for j in range(i*i,n+1,i): sieve[j]=False
    return ps
MAXN=20000
ps=primes_upto(MAXN); pidx={p:i for i,p in enumerate(ps)}
def kvec(n):
    v=0; x=n
    for p in ps:
        if p*p>x: break
        c=0
        while x%p==0: x//=p; c^=1
        if c: v|=1<<pidx[p]
    if x>1: v|=1<<pidx[x]
    return v
KV=[0]*(MAXN+1)
for n in range(2,MAXN+1): KV[n]=kvec(n)
PREF=[0]*(MAXN+1)
for n in range(1,MAXN+1): PREF[n]=PREF[n-1]^KV[n]
def ik(s,L): return PREF[s+L-1]^PREF[s-1]
def finish(intervals,d,M):
    V=0
    for s,e in intervals: V^=ik(s,e-s+1)
    print("popcount",bin(V).count('1'))
    if V==0: print("ALREADY ZERO"); return
    # all candidate intervals
    cands=[]
    for s in range(1,M+1):
        for L in range(d,2*d+1):
            if s+L-1<=MAXN: cands.append((s,L,ik(s,L)))
    occ=[(s,e) for s,e in intervals]
    def disjoint(s,L,skip):
        for j,(a,b) in enumerate(occ):
            if j in skip: continue
            if s<=b and a<=s+L-1: return False
        return True
    # single replacement
    for i,(s,e) in enumerate(intervals):
        need=V^ik(s,e-s+1)
        for cs,cl,ck in cands:
            if ck==need and disjoint(cs,cl,{i}):
                print("single replace",i,(s,e),"->",(cs,cs+cl-1)); return
    print("no single")
    # two replacements: hash candidates by kernel
    from collections import defaultdict
    byk=defaultdict(list)
    for cs,cl,ck in cands: byk[ck].append((cs,cl))
    for i,j in itertools.combinations(range(len(intervals)),2):
        si,ei=intervals[i]; sj,ej=intervals[j]
        need=V^ik(si,ei-si+1)^ik(sj,ej-sj+1)
        for cs,cl,ck in cands:
            want=need^ck
            if want in byk:
                for ds,dl in byk[want]:
                    if disjoint(cs,cl,{i,j}) and disjoint(ds,dl,{i,j}) and (cs+cl-1<ds or ds+dl-1<cs):
                        print("double replace",i,(si,ei),j,(sj,ej),"->",(cs,cs+cl-1),(ds,ds+dl-1)); return
    print("no double")
if __name__=="__main__":
    d=int(sys.argv[1]); M=int(sys.argv[2])
    iv=[]
    for tok in sys.argv[3:]:
        a,b=tok.split('-'); iv.append((int(a),int(b)))
    finish(iv,d,M)
