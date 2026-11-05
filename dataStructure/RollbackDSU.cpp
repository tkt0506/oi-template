typedef array<int,4>ar;
typedef pair<int,int> pii;
const int N = 2e5+5;

struct DSU{
	vector<int>par;
	vector<ar>sk;

	DSU(int n): par(n,-1) {}

	int find(int v){
		while(par[v] >= 0)v = par[v];
		return v;
	}

	void merge(int x, int y){
		x = find(x), y = find(y);
		if(x == y)return;
		if(-par[x] < -par[y])swap(x,y);
		sk.push_back({x,y,par[x],par[y]});
		par[x] += par[y];
		par[y] = x;
	}

	void rollback(int p){
		while(sk.size() > p){
			auto [x,y, fx, fy] = sk.back();
			sk.pop_back();
			par[x] = fx;
			par[y] = fy;
		}
	}

	int rank(){
		return sk.size();
	}
};

struct T1{ 
    struct Node{
        vector<pii>a;
    }seg[4*N];

	void clear(int n){
		for(int i=0; i<4*n; i++)seg[i].a.clear();
	}

    void upd(int v, int l, int r, int ql, int qr, pii val){
        if(ql > r || qr < l)return ;
        if(ql <= l && r <= qr){
            seg[v].a.push_back(val);
            return ;
        }
        int m = (l+r)/2;
        upd(v*2,l,m,ql,qr,val);
        upd(v*2+1,m+1,r,ql,qr,val);
    }
}segT;

void solve(){
	int n, m, q;
	cin >> n >> m >> q;

	vector<pii>cur(m);
	for(auto &[l,r] : cur)cin >> l >> r, r++;

	// build graph
	vector<ar>upd;
	vector<int>lst(m);
	for(int t=1; t<=q; t++){
		int p, l, r;
		cin >> p >> l >> r;
		p--, r++;
		upd.push_back({lst[p],t-1,cur[p].first,cur[p].second});
		cur[p] = {l,r};
		lst[p] = t;
	}
	for(int i=0; i<m; i++)upd.push_back({lst[i],q,cur[i].first,cur[i].second});

	segT.clear(q+2);
	for(auto [x,y,l,r] : upd)segT.upd(1,0,q,x,y,{l,r});

	// query
	DSU dsu(n+2);
	vector<int>ans(q+1);

	auto dfs = [&](auto&&self, int v, int l, int r)->void{
		int p = dsu.rank();
		for(auto [x,y] : segT.seg[v].a)dsu.merge(x,y);
		if(l == r){
			ans[l] = dsu.rank();
		}else{
			int m = (l+r)/2;
			self(self, v*2, l, m);
			self(self, v*2+1, m+1, r);
		}
		dsu.rollback(p);
	};

	dfs(dfs,1,0,q);
	for(auto e : ans)cout << e << "\n";
}
