class Solution {
    class UnionFind{
        public:
            UnionFind(int n) : n(n), parent(n), size(n, 1), groupCount(n){
                iota(parent.begin(), parent.end(), 0);
            };
            int root(int x) {
                while(parent[x] != x){
                    x = parent[x];
                }
                return x;
            }

            void unite(int x, int y){
                int px = root(x); int py = root(y);
                if(px == py) return;
                if(size[px] >= size[py]){
                    parent[py] = px;
                    size[px] += size[py];
                }
                else{
                    parent[px] = py;
                    size[py] += size[px];
                } 
                groupCount--;
            }

            int getCount(){
                return groupCount;
            }
        private:
            int n;
            int groupCount;
            vector<int> parent;
            vector<int> size;
    };

public:
    int countComponents(int n, vector<vector<int>>& edges) {
        UnionFind uf(n);
        for(auto edge: edges){
            int u, v;
            u = edge[0]; v = edge[1];
            uf.unite(u, v);
        }
        return uf.getCount();
    }
};