#!/usr/bin/env python3
"""Independent verifier: 16 disjoint intervals, each length>=15, product a square."""
import math
from collections import Counter
INTERVALS=[(85,105),(149,166),(181,201),(206,222),(264,279),(322,336),
(338,356),(573,589),(663,678),(771,785),(879,906),(1154,1168),(1342,1357),
(1384,1398),(1760,1774),(2313,2329)]
def check(iv):
    assert len(iv)==16
    assert all(b-a+1>=15 for a,b in iv), [b-a+1 for a,b in iv]
    s=sorted(iv)
    assert all(s[i][1]<s[i+1][0] for i in range(len(s)-1)), "not disjoint"
    P=1
    for a,b in iv:
        for m in range(a,b+1): P*=m
    r=math.isqrt(P)
    # independent parity check by trial division
    c=Counter()
    for a,b in iv:
        for m in range(a,b+1):
            x=m; p=2
            while p*p<=x:
                while x%p==0: c[p]+=1; x//=p
                p+=1 if p==2 else 2
            if x>1: c[x]+=1
    odd=[p for p,e in c.items() if e%2]
    return P,r,odd
def main():
    P,r,odd=check(INTERVALS)
    print("intervals",INTERVALS)
    print("lengths",[b-a+1 for a,b in INTERVALS])
    print(f"product digits={len(str(P))} isqrt^2==P: {r*r==P} odd-exponent primes={odd}")
    assert r*r==P and not odd
    # negative controls
    bad=[(85,106)]+INTERVALS[1:]
    P2,r2,odd2=check(bad)
    print(f"negative extend-first: square={r2*r2==P2} odd={odd2[:5]}...")
    assert r2*r2!=P2
    bad2=INTERVALS[:-1]+[(2313,2328)]
    P3,r3,odd3=check(bad2)
    print(f"negative shrink-last: square={r3*r3==P3}")
    assert r3*r3!=P3
    print("ALL CHECKS PASS")
if __name__=="__main__": main()
