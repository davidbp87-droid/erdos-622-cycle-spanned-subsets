/* Enumerate labelled D-regular graphs H on N vertices (complements of the
   (N/2+1)-regular graphs in Erdos #622), classify up to isomorphism, and
   count cycle-spanned subsets of the complement G. Usage: enum N D */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXN 12
int N, D;
int adj[MAXN][MAXN], deg[MAXN];
long long total = 0; int best = 1000000;
int spanned_count(void) {
  int g[MAXN][MAXN];
  for (int i=0;i<N;i++) for (int j=0;j<N;j++) g[i][j] = (i!=j && !adj[i][j]);
  int cnt = 0; static unsigned char dp[1<<MAXN][MAXN];
  for (int mask=0; mask<(1<<N); mask++) {
    if (__builtin_popcount(mask) < 3) continue;
    int s = __builtin_ctz(mask);
    memset(dp,0,sizeof(dp)); dp[1<<s][s]=1;
    for (int m=0;m<(1<<N);m++) { if (m & ~mask) continue;
      for (int v=0;v<N;v++) if (dp[m][v])
        for (int w=0;w<N;w++)
          if (g[v][w] && (mask>>w&1) && !(m>>w&1)) dp[m|(1<<w)][w]=1;
    }
    for (int v=0;v<N;v++) if (dp[mask][v] && g[v][s]) { cnt++; break; }
  }
  return cnt;
}
#define MAXR 64
int reps[MAXR][MAXN][MAXN]; long long repcount[MAXR];
int repinv[MAXR][6]; int nrep = 0;
void invariant(int inv[6]) {
  int mask[MAXN];
  for (int i=0;i<N;i++){mask[i]=0;for(int j=0;j<N;j++) if(adj[i][j])mask[i]|=1<<j;}
  int tri=0,sq=0,cn2=0;
  for (int i=0;i<N;i++) for (int j=i+1;j<N;j++) {
    int c=__builtin_popcount(mask[i]&mask[j]); cn2+=c*c; sq+=c*(c-1)/2;
    if (adj[i][j]) tri+=c;
  }
  inv[0]=tri/3; inv[1]=sq; inv[2]=cn2;
  int seen=0,code=0;
  for (int i=0;i<N;i++) if(!(seen>>i&1)){int fr=1<<i,comp=0;
    while(fr){comp|=fr;int nf=0;
      for(int v=0;v<N;v++) if(fr>>v&1) nf|=mask[v];
      fr=nf&~comp;}
    seen|=comp; code+=1<<(__builtin_popcount(comp)*2);}
  inv[3]=code;
  int c5=0;
  for(int i=0;i<N;i++)for(int j=0;j<N;j++) if(adj[i][j])
    for(int k=0;k<N;k++) if(adj[j][k]&&k!=i)
      c5+=__builtin_popcount(mask[k]&mask[i]&~(1<<j));
  inv[4]=c5; inv[5]=0;
}
int mapv[MAXN], used[MAXN];
int iso_rec(int idx, int R[][MAXN]) {
  if (idx==N) return 1;
  int v=-1,bs=-1;
  for (int i=0;i<N;i++) if(mapv[i]<0){int sc=0;
    for(int j=0;j<N;j++) if(mapv[j]>=0&&adj[i][j])sc++;
    if(sc>bs){bs=sc;v=i;}}
  for (int w=0;w<N;w++) if(!used[w]){int ok=1;
    for(int j=0;j<N;j++) if(mapv[j]>=0&&adj[v][j]!=R[w][mapv[j]]){ok=0;break;}
    if(!ok) continue; mapv[v]=w; used[w]=1;
    if(iso_rec(idx+1,R)) return 1; mapv[v]=-1; used[w]=0;}
  return 0;
}
void handle(void) {
  total++; int inv[6]; invariant(inv);
  for (int r=0;r<nrep;r++) {
    if (memcmp(inv,repinv[r],sizeof(inv))) continue;
    for(int i=0;i<N;i++){mapv[i]=-1;used[i]=0;}
    if (iso_rec(0,reps[r])) { repcount[r]++; return; }
  }
  memcpy(reps[nrep],adj,sizeof(adj)); memcpy(repinv[nrep],inv,sizeof(inv));
  repcount[nrep]=1;
  int c=spanned_count(); if(c<best)best=c;
  printf("N=%d D=%d rep=%d spanned=%d edges:",N,D,nrep+1,c);
  for(int i=0;i<N;i++)for(int j=i+1;j<N;j++) if(adj[i][j]) printf(" %d-%d",i,j);
  printf("\n"); fflush(stdout); nrep++;
}
void rec(int v) {
  if (v==N){for(int i=0;i<N;i++) if(deg[i]!=D)return; handle(); return;}
  int need=D-deg[v]; if(need<0)return;
  int cand[MAXN],nc=0;
  for(int u=v+1;u<N;u++) if(deg[u]<D)cand[nc++]=u;
  if(need>nc)return;
  for(int mask=0;mask<(1<<nc);mask++){ if(__builtin_popcount(mask)!=need)continue;
    for(int i=0;i<nc;i++) if(mask>>i&1){int u=cand[i];adj[v][u]=adj[u][v]=1;deg[u]++;}
    deg[v]+=need; rec(v+1); deg[v]-=need;
    for(int i=0;i<nc;i++) if(mask>>i&1){int u=cand[i];adj[v][u]=adj[u][v]=0;deg[u]--;}
  }
}
int main(int argc,char**argv){
  N=atoi(argv[1]); D=atoi(argv[2]); rec(0);
  printf("N=%d D=%d total=%lld reps=%d best=%d\n",N,D,total,nrep,best);
  for(int r=0;r<nrep;r++) printf("N=%d rep=%d labelled=%lld\n",N,r+1,repcount[r]);
  return 0;
}
