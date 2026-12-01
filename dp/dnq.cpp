const int INF = 1e18;
const int N = 1005;
int S[N][N], dp[N][N];

int w(int l, int r){
	return (S[r][r] - S[l-1][r] - S[r][l-1] + S[l-1][l-1])/2;
}

void dnc(int l, int r, int ql, int qr, int i){
	if(l > r)return ;
	int mid = (l+r)/2;
	int best = INF, k;
	for(int j=ql; j<=min(qr,mid-1); j++){
		int cost = dp[i-1][j] + w(j+1,mid);
		if(cost < best)best = cost, k = j;
	}
	dp[i][mid] = best;
	dnc(l,mid-1,ql,k,i);
	dnc(mid+1,r,k,qr,i);
}

void solve(){
	int n, k;
	cin >> n >> k;

	for(int i=0; i<=n; i++)for(int j=0; j<=n; j++)S[i][j] = 0;
 	for(int i=1; i<=n; i++)for(int j=1; j<=n; j++){
		int v;
		cin >> v;
		S[i][j] = v + S[i-1][j] + S[i][j-1] - S[i-1][j-1];
	}

	for(int i=0; i<=n; i++)for(int j=0; j<=n; j++)dp[i][j] = INF;
	dp[0][0] = 0;
	for(int i=1; i<=k; i++)dnc(i,n,0,n-1,i);
	cout << dp[k][n];
}