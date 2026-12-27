"""Independent python verification of reps, minima, labelled counts."""
import csv, itertools, re, sys
EXPECTED={4:5,6:30,8:137,10:566}
def parse():
    reps={}; totals={}
    for line in open('data/reps.txt'):
        m=re.match(r'N=(\d+) D=(\d+) rep=(\d+) spanned=(\d+) edges:(.*)',line)
        if m:
            N,D,rep,sp,es=int(m[1]),int(m[2]),int(m[3]),int(m[4]),m[5]
            edges=[tuple(map(int,e.split('-'))) for e in es.split()]
            reps.setdefault(N,[]).append((D,sp,edges))
            continue
        m=re.match(r'N=(\d+) D=(\d+) total=(\d+) reps=(\d+) best=(\d+)',line)
        if m: totals[int(m[1])]=(int(m[3]),int(m[4]),int(m[5]))
    return reps,totals
def spanned_comp(N,edges):
    H=[set() for _ in range(N)]
    for a,b in edges: H[a].add(b);H[b].add(a)
    G=[set(range(N))-{v}-H[v] for v in range(N)]
    cnt=0
    for mask in range(1<<N):
        verts=[v for v in range(N) if mask>>v&1]
        if len(verts)<3: continue
        s=verts[0]
        # brute permutations for N<=8, DP otherwise (different code path)
        if N<=8:
            ok=any(all(perm[(i+1)%len(perm)] in G[perm[i]]
                       for i in range(len(perm)))
                   for perm in itertools.permutations(verts[1:]))
            # perm above omits s; rebuild properly:
            ok=False
            for rest in itertools.permutations(verts[1:]):
                perm=(s,)+rest
                if all(perm[(i+1)%len(perm)] in G[perm[i]]
                       for i in range(len(perm))): ok=True;break
        else:
            dp={(1<<s,s)}
            for _ in range(len(verts)-1):
                dp={(m|(1<<w),w) for m,v in dp for w in G[v]
                    if mask>>w&1 and not m>>w&1}
            ok=any(m==mask and s in G[v] for m,v in dp)
        cnt+=ok
    return cnt
def isomorphic(N,e1,e2):
    A=[set() for _ in range(N)];B=[set() for _ in range(N)]
    for a,b in e1:A[a].add(b);A[b].add(a)
    for a,b in e2:B[a].add(b);B[b].add(a)
    mp=[-1]*N; used=[False]*N
    def rec(k):
        if k==N:return True
        v=max((i for i in range(N) if mp[i]<0),
              key=lambda i:sum(mp[j]>=0 and j in A[i] for j in range(N)))
        for w in range(N):
            if used[w]:continue
            if all(mp[j]<0 or (j in A[v])==(mp[j] in B[w]) for j in range(N)):
                mp[v]=w;used[w]=True
                if rec(k+1):return True
                mp[v]=-1;used[w]=False
        return False
    return rec(0)
def labelled_count(N,D):
    deg=[0]*N; cnt=0
    def rec(v):
        nonlocal cnt
        if v==N:
            cnt+=all(d==D for d in deg); return
        need=D-deg[v]; cand=[u for u in range(v+1,N) if deg[u]<D]
        if need<0 or need>len(cand):return
        for comb in itertools.combinations(cand,need):
            for u in comb:deg[u]+=1
            deg[v]+=need; rec(v+1); deg[v]-=need
            for u in comb:deg[u]-=1
    rec(0); return cnt
def check(reps,totals):
    for N,expected in EXPECTED.items():
        lst=reps[N]; total,nrep,best=totals[N]
        assert nrep==len(lst) and best==expected,(N,best,expected)
        vals=[]
        for D,sp,edges in lst:
            deg=[0]*N
            for a,b in edges:deg[a]+=1;deg[b]+=1
            assert all(d==D for d in deg)
            v=spanned_comp(N,edges); assert v==sp,(N,sp,v); vals.append(v)
        assert min(vals)==expected
        for (d1,s1,e1),(d2,s2,e2) in itertools.combinations(lst,2):
            assert not isomorphic(N,e1,e2),(N,'duplicate rep')
        print(f'N={N} reps={len(lst)} min={min(vals)} total_labelled={total}')
    for N,D in [(4,0),(6,1),(8,2)]:
        c=labelled_count(N,D); assert c==totals[N][0],(N,c,totals[N])
        print(f'python labelled recount N={N}: {c}')
    rows=list(csv.DictReader(open('data/upper_bounds.csv')))
    assert [int(r['n']) for r in rows]==[6,7]
    print('upper bounds:',rows)
def main():
    reps,totals=parse(); check(reps,totals)
    bad={k:list(v) for k,v in reps.items()}
    D,sp,es=bad[10][1]; bad[10][1]=(D,sp+1,es)
    try:
        check(bad,totals); print('NEGATIVE CONTROL FAILED'); sys.exit(1)
    except AssertionError:
        print('negative control detected tampering')
    print('PASS')
if __name__=='__main__':main()
