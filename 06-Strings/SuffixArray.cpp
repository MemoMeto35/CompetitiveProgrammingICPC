/*
 * ============================================================================
 *  ALGORITHM: Suffix Array (O(n log n) prefix doubling) + Kasai LCP array
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Sorts all suffixes of a string by sorting cyclic shifts of s + char(0) with
 *  counting sort over doubling lengths, in O(n log n). Then Kasai's algorithm
 *  gives the LCP of neighbouring suffixes in O(n).
 *  Usage: suf_arr sa(s); vector<int> suf = sa.Suf(); vector<int> lcp = sa.Lcp();
 *  (Suf() MUST be called before Lcp()). Everything is 0-indexed:
 *  suf[i] = start of the i-th smallest suffix (the sentinel suffix is removed,
 *  so suf has the original length); lcp[i] = LCP of suf[i - 1] and suf[i] for
 *  i >= 1, and lcp[0] = 0. LCP of two arbitrary suffixes x != y is the minimum
 *  of lcp over (pos[x], pos[y]] where pos[suf[i]] = i (see the top comment:
 *  sparse table query get(a + 1, b)).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Number of distinct substrings: n * (n + 1) / 2 - sum(lcp)
 *    (CSES "Distinct Substrings").
 *  - Longest repeated substring = max lcp (CSES "Repeating Substring").
 *  - Pattern search by binary search on suf (CSES "Finding Patterns",
 *    "Counting Patterns").
 *  - Longest common substring of two strings (concatenate with a separator).
 *  - K-th lexicographic substring (CSES "Substring Order I").
 *  - Codeforces EDU "Suffix Array" section.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Build pos[] yourself (pos[suf[i]] = i) and put a sparse table (RMQ min)
 *    on lcp to compare any two substrings in O(1).
 *  - Several strings: join them with distinct separators smaller than all
 *    letters and tag each suffix with its owner; slide a window over suf.
 *  - Count occurrences of a pattern: two binary searches for the range of
 *    suffixes starting with it; answer is the range length.
 *  - Any byte 1..255 is allowed (characters are bucketed as unsigned char, so
 *    suffixes are ordered by unsigned byte value); the string must not
 *    contain char(0), which is the sentinel.
 *  - After Suf(), the member arrays p and c still INCLUDE the sentinel (p has
 *    n entries with p[0] = sentinel position, c = rank); Lcp() relies on that.
 *
 * ============================================================================
 */

// sort sufixses
// suf[0] = the left of the min suffix in the string
// lcp = longest common prefix between two adjecent positions in the suf array
// common prefixes from 2 suffixes :
//     sp = sparse taple on lcp
//     pos = posisions on suffixes in suf arr
//     x, y = indices of suffixes

//     if(x == y)
//         res = n - x; // n = length of the original string
//     else {
//         int a = pos[x];
//         int b = pos[y];
//         if(a > b)
//             swap(a , b);
//         res = sp.get(a + 1 , b);
//     }
struct suf_arr{
    string s;
    int n , alpha;
    vector<int> p , c , cnt , pn , cn;
    
    suf_arr(string t){
        t.push_back(char(0));
        alpha = 256;
        s = t;
        n = s.size();
        p = c = pn = cn = vector<int> (n);
        cnt.resize(max(alpha , n));
    }
    
    vector<int> Suf(){
        for (int i = 0; i < n; i ++)
            cnt[(unsigned char)s[i]] ++;
        for (int i = 1; i < alpha; i ++)
            cnt[i] += cnt[i - 1];
        for (int i = 0; i < n; i++)
            p[-- cnt[(unsigned char)s[i]]] = i;
        c[p[0]] = 0;
        int classes = 1;
        for (int i = 1; i < n; i++) {
            if (s[p[i]] != s[p[i - 1]])
                classes ++;
            c[p[i]] = classes - 1;
        }
        for (int h = 0; (1 << h) < n; h ++) {
            for (int i = 0; i < n; i ++) {
                pn[i] = p[i] - (1 << h);
                if (pn[i] < 0)
                    pn[i] += n;
            }
            fill(cnt.begin() , cnt.begin() + classes , 0);
            for (int i = 0; i < n; i ++)
                cnt[c[pn[i]]] ++;
            for (int i = 1; i < classes; i ++)
                cnt[i] += cnt[i - 1];
            for (int i = n - 1; i >= 0; i --)
                p[-- cnt[c[pn[i]]]] = pn[i];
            cn[p[0]] = 0;
            classes = 1;
            for (int i = 1; i < n; i ++) {
                pair<int,int> cur = {c[p[i]] , c[(p[i] + (1 << h)) % n]};
                pair<int,int> prev = {c[p[i-1]] , c[(p[i - 1] + (1 << h)) % n]};
                if (cur != prev)
                    classes ++;
                cn[p[i]] = classes - 1;
            }
            c.swap(cn);
        }
        return vector<int> (p.begin() + 1 , p.end());
    }

    vector<int> Lcp(){
        vector<int> ret(n - 1);
        int k = 0;
        for(int i = 0; i < n - 1; i ++){
            int pi = c[i];
            if(! pi) continue;
            int j = p[pi - 1];
            while(s[i + k] == s[j + k]) 
                k ++;
            ret[pi - 1] = k;
            k = max(k - 1 , 0);
        }
        return ret;
    }
};
