# Number Theory Cheat Sheet

## 1. Euler's Totient Function

$$
\varphi(n)=n\prod_{p\mid n,\ p\text{ prime}}\left(1-\frac1p\right)
$$

Counts integers in $[1,n]$ coprime to $n$.
Derived using inclusion-exclusion over distinct prime factors.

$$
\varphi(p^k)=p^{k-1}(p-1)
$$

$$
\sum_{d\mid n}\varphi(d)=n
$$

## 2. Möbius Function

$$
\mu(n)=
\begin{cases}
1 & n=1\\
0 & \exists p,\ p^2\mid n\\
(-1)^k & \text{otherwise}
\end{cases}
$$

Here $p$ is prime and $k$ is the number of distinct prime factors.
Essentially inclusion-exclusion over square-free divisors.

## 3. Linear Sieve Transitions

For prime $p$:

| Condition | $\varphi(ip)$ | $\mu(ip)$ |
|---|---|---|
| $p\mid i$ | $p\varphi(i)$ | $0$ |
| $p\nmid i$ | $(p-1)\varphi(i)$ | $-\mu(i)$ |

Base cases: $\varphi(1)=\mu(1)=1$.

## 4. Fundamental Möbius Identity

$$
\sum_{d\mid n}\mu(d)=[n=1]
$$

For $n>1$ with $k$ distinct prime factors:

$$
\sum_{j=0}^{k}\binom{k}{j}(-1)^j=(1-1)^k=0
$$

## 5. Coprime Indicator

$$
[\gcd(a,b)=1]
=\sum_{d\mid\gcd(a,b)}\mu(d)
=\sum_{d\mid a,\ d\mid b}\mu(d)
$$

Converts a GCD condition into divisibility conditions.

## 6. Counting Coprime Elements

Define $cnt[d]=\#\{i:d\mid a_i\}$.

$$
\#\{i:\gcd(a_i,x)=1\}
=\sum_{d\mid x}\mu(d)\cdot cnt[d]
$$

Enumerate divisors of $x$. Supports dynamic insertion and deletion
by updating $cnt[d]$ for each divisor $d$.

## 7. Counting Coprime Pairs

$$
\sum_{i<j}[\gcd(a_i,a_j)=1]
=\sum_{d=1}^{M}\mu(d)\binom{cnt[d]}{2}
$$

$M=\max(a_i)$. Interchange the summations and count pairs
sharing each divisor.

## 8. Counting Pairs with Exact GCD

$$
\sum_{i<j}[\gcd(a_i,a_j)=x]
=\sum_{k=1}^{\lfloor M/x\rfloor}
\mu(k)\binom{cnt[kx]}{2}
$$

Divide both elements by $x$, then count coprime pairs.

## 9. Möbius Inversion

### Divisor form

$$
g(n)=\sum_{d\mid n}f(d)
\iff
f(n)=\sum_{d\mid n}\mu(d)g(n/d)
$$

### Multiple form

$$
g(n)=\sum_{k=1}^{\lfloor M/n\rfloor}f(kn)
\iff
f(n)=\sum_{k=1}^{\lfloor M/n\rfloor}\mu(k)g(kn)
$$

Use inversion to recover exact contributions from aggregated counts.

## 10. Reverse Enumeration

If $g(x)=f(x)+f(2x)+f(3x)+\cdots$, then

$$
f(x)=g(x)-\sum_{k=2}^{\lfloor M/x\rfloor}f(kx)
$$

Iterate $x$ from $M$ down to $1$.
Often simpler than Möbius inversion when calculating all answers.

## 11. Useful Identities

$$
\varphi(n)=\sum_{d\mid n}\mu(d)\frac nd
$$

$$
\gcd(a,b)=\sum_{d\mid a,\ d\mid b}\varphi(d)
$$

$$
\sum_{i<j}\gcd(a_i,a_j)
=\sum_{d=1}^{M}\varphi(d)\binom{cnt[d]}{2}
$$

## 12. Complexity

$$
\sum_{d=1}^{n}\left\lfloor\frac nd\right\rfloor
=O(n\log n)
$$

$$
\sum_{d\mid n}|\mu(d)|=2^{\omega(n)}
$$

$\omega(n)$ is the number of distinct prime factors.

| Operation | Complexity |
|---|---|
| Linear sieve | $O(n)$ |
| Factorisation using SPF | $O(\log n)$ |
| Enumerate square-free divisors after factorisation | $O(2^{\omega(n)})$ |
| Enumerate divisors of all integers up to $n$ | $O(n\log n)$ |
| Calculate all exact GCD pair counts from frequencies | $O(M\log M)$ |
