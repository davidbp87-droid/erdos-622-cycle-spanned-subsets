/* Pattern construction for Erdos #622 (added 2026-12-27): a=n-1 independent
   vertices joined to all of a 2-regular graph (disjoint cycles) on n+1
   vertices; the resulting graph is (n+1)-regular on 2n vertices. Counts
   cycle-spanned subsets by subset DP for a Hamiltonian cycle in each
   induced subgraph. Controls: a=4 (C3+C3) gives 566=m(5); K5 gives 16. */
#include <stdio.h>
#include <string.h>
int N; int adj[20];
int spanned(void){
 int cnt=0; static unsigned char dp[1<<14][14];
 for(int mask=0;mask<(1<<N);mask++){
  if(__builtin_popcount(mask)<3) continue;
  int s=__builtin_ctz(mask);
  memset(dp,0,sizeof(dp)); dp[1<<s][s]=1;
  for(int m=0;m<(1<<N);m++){ if(m&~mask) continue;
   for(int v=0;v<N;v++) if(dp[m][v]){
    int cand=adj[v]&mask&~m;
    while(cand){int w=__builtin_ctz(cand);cand&=cand-1;dp[m|(1<<w)][w]=1;}
   }}
  for(int v=0;v<N;v++) if(dp[mask][v]&&(adj[s]>>v&1)){cnt++;break;}
 }
 return cnt;
}
void add(int x,int y){adj[x]|=1<<y;adj[y]|=1<<x;}
void build(int a,int *cyc,int nc){
 int rest=0; for(int i=0;i<nc;i++)rest+=cyc[i]; N=a+rest;
 memset(adj,0,sizeof(adj));
 for(int i=0;i<a;i++)for(int j=a;j<N;j++)add(i,j);
 int off=a;
 for(int i=0;i<nc;i++){for(int j=0;j<cyc[i];j++)add(off+j,off+(j+1)%cyc[i]);off+=cyc[i];}
 printf("a=%d cycles:",a);for(int i=0;i<nc;i++)printf(" %d",cyc[i]);
 printf(" N=%d degrees:",N);for(int i=0;i<N;i++)printf(" %d",__builtin_popcount(adj[i]));
 printf(" spanned=%d of %d\n",spanned(),1<<N);
}
int main(void){
 int c33[]={3,3},c34[]={3,4},c7[]={7},c35[]={3,5},c44[]={4,4},c8[]={8};
 build(4,c33,2); build(5,c34,2); build(5,c7,1);
 build(6,c35,2); build(6,c44,2); build(6,c8,1);
 N=5;memset(adj,0,sizeof(adj));for(int i=0;i<5;i++)for(int j=0;j<5;j++)if(i!=j)add(i,j);
 printf("K5 control spanned=%d expected 16\n",spanned());
 return 0;
}
