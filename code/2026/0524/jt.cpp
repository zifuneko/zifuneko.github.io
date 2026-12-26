struct Chtholly_tree
{
    map<int, ???> mp;    
    void set(int m) { mp[1] = ???, mp[m + 1] = ???; }
    void split(int x) { mp[x] = prev(mp.upper_bound(x))->second; }
    void assign(int l, int r, int val) {
        split(l); split(r + 1);
        for(auto it = mp.find(l); it->first <= r; it = mp.erase(it));
        mp[l] = val;
    }
    void perform(int l,int r) {
        split(l); split(r + 1);
        auto it = mp.find(l);
        while(it->first != r + 1) {
            /* ??? */
            it = next(it);
        }
    }
} sk;