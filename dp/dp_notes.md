# Optimization 

## 1. Matrix Exponentation 

#### When to use? 
- Same linear transition is applied many times (k)
- Usually appear as $dp_{i+1} = A * dp_{i}$

#### Core Idea 
- Use fast exponenetation 
- $dp_k = A^k * dp_0$
- `O(k * n^3)` => `O(logk * n^3)`

#### Problems
1. [Codeforces 1970E2 - Trails (Medium Version)](https://codeforces.com/contest/1970/problem/E2)
    - k = 1e9 and linear transition => just martix exponentation 
2. [Codeforces 1970E2 - Trails (Hard Version)](https://codeforces.com/contest/1970/problem/E2)
    - When n = 1e5, normal matrix exponentation is not enough
    - Try to split matrix to smaller size (or use some M2 way to break down formula)

---

## 2. Bitset Optimziation   

#### When to use?
- DP states is boolean (E.g. reachability in graph)
- Transition involves OR/AND 

#### Core idea
- n = 2000 can still pass 
- `O(n^3)` => `O(n^3/64)`

#### Problems
1. [Atcoder abc287Ex - Directed Graph and Query](https://atcoder.jp/contests/abc287/tasks/abc287_h)
    - Floyd-warshall, but only store if u can reach v 
    - Do from small to large for finding the minimum path  

--- 

## 3. Prefix Sum Optimization 

#### WHen to use?
- Transition require a contiguous range of previous states 
- $dp_{i} = dp_{l} + dp_{l+1} + ... + dp_{r}$

#### Core Idea
- Use prefix sum/ two pointer 
- Reduce transition from `O(n)` to `O(1)`

#### Problems 
1. [Atcoder arc160C - Power Up](https://atcoder.jp/contests/arc160/tasks/arc160_c)
    - Do from small to large as small can form large (E.g 1 1 => 2)
    - If we want to form k extra group, then we need atleast 2*k element for previous
    - $dp_{k} = dp_{k/2} + dp_{k/2+1} + ...$

---

## 4. Submask Enumeration 

#### When to use?
- Bitmask DP transition from subset 

#### Core idea
- $dp_{s\oplus t} = dp_{s} + cost[t]$ 
- We have transition cost, so can't apply SOS DP 
- Eumerate all submask in `O(n^3)`

#### Problems
1. [Codeforces 2229F - Load Unbalancing](https://codeforces.com/contest/2229/problem/F)
    - Do mask from large to small to show we know who is the minimum element (aka last one)
    - $dp_{s\oplus t} = max(dp_{s\oplus t}, dp_{s}+1)$ where $s\& t = 0$
    ```c++
    // s|t = s2 
    for(int s2=0; s2<(1<<n); s2++){
      for(int t=s2; t>=0; t = (t-1)&s2){
        int s = s2^t;
        dp[s2] = max(dp[s2], dp[s]+1);
      }
    }
    ```

--- 

## 5. Monotonic State Compression 

#### When to use?
- 2D boolean DP has monotonicity 
- If `dp[i][j] = 1`, then `dp[i][j+1] = 1`

#### Core idea
- Instead of storing every j, store the boundary (minimum/ maximum)
- `f[i] = min j such that dp[i][j] is true`
- `O(n^2)` => `O(n)`

#### Problems
1. [Codeforces 1579G - Minimal Coverage](https://codeforces.com/contest/1579/problem/G)
    - Setup simple(TLE) DP: `dp[left segment][right segment][current position] = 0/1`
    - If `dp[l][r][c] = 1` then `dp[l][r+1][c] = 1` 
    - Simplify DP into `dp[left segment][current position] = smallest right position`
    - Futher simplify into `dp[offset from left segment] = smallest right position`
