"""Explicit upper-bound witnesses for n=6,7: complement circulant graphs."""
import csv
def spanned(adj):
    N=len(adj); cnt=0
    for mask in range(1<<N):
        verts=[v for v in range(N) if mask>>v&1]
        if len(verts)<3: continue
        s=verts[0]; dp={(1<<s,s)}
        for _ in range(len(verts)-1):
            dp={(m|(1<<w),w) for m,v in dp for w in adj[v]
                if mask>>w&1 and not m>>w&1}
            if not dp: break
        if any(m==mask and s in adj[v] for m,v in dp): cnt+=1
    return cnt
rows=[]
for n,jumps in [(6,[1,2]),(7,[1,2,7])]:
    N=2*n
    comp=[set() for _ in range(N)]
    for v in range(N):
        for j in jumps:
            comp[v].add((v+j)%N); comp[v].add((v-j)%N)
    assert all(len(c)==n-2 for c in comp)
    G=[set(range(N))-{v}-comp[v] for v in range(N)]
    assert all(len(g)==n+1 for g in G)
    c=spanned(G); rows.append(dict(n=n,vertices=N,degree=n+1,
        complement_jumps=';'.join(map(str,jumps)),cycle_spanned=c,
        total_subsets=1<<N))
    print(rows[-1])
with open('data/upper_bounds.csv','w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
