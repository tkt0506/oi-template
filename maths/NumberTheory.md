# Number Theory Cheat Sheet

## 1. Euler's Totient Function

$\varphi(n)$ counts integers from $1$ to $n$ that are coprime to $n$.

$$
\varphi(1)=1
$$

$$
\varphi(p^k)=p^k-p^{k-1}
$$

$$
\varphi(n)=n\prod_{p\mid n}\left(1-\frac{1}{p}\right)
$$

Only distinct prime factors matter.

$$
\sum_{d\mid n}\varphi(d)=n
$$

## 2. Möbius Function

$$
\mu(1)=1
$$

- If $n$ contains a squared prime factor, $\mu(n)=0$.
- Otherwise, $\mu(n)=(-1)^k$, where $k$ is the number of distinct prime factors.

Essentially inclusion-exclusion over distinct prime factors.

## 3. Linear Sieve Transitions

For prime $p$ and integer $i$:

If $p\mid i$:

$$
\varphi(ip)=p\varphi(i)
$$

$$
\mu(ip)=0
$$

Otherwise:

$$
\varphi(ip)=(p-1)\varphi(i)
$$

$$
\mu(ip)=-\mu(i)
$$

## 4. Fundamental Möbius Identity

$$
\sum_{d\mid n}\mu(d)=[n=1]
$$

Proof by binomial theorem, where $k$ is the number of distinct prime factors:

$$
\sum_{j=0}^{k}\binom{k}{j}(-1)^j=(1-1)^k
$$

All non-empty prime factor sets cancel out.

## 5. Coprime Indicator

$$
[\gcd(a,b)=1]=\sum_{d\mid\gcd(a,b)}\mu(d)
$$

Equivalently:

$$
[\gcd(a,b)=1]=\sum_{d\mid a}\mu(d)[d\mid b]
$$

Convert a GCD condition into a divisibility condition.

## 6. Counting Coprime Elements

Define:

$$
cnt[d]=\sum_{i=1}^{n}[d\mid a_i]
$$

Number of elements coprime to $x$:

$$
\sum_{i=1}^{n}[\gcd(a_i,x)=1]
=\sum_{d\mid x}\mu(d)\cdot cnt[d]
$$

Only enumerate square-free divisors since other divisors have zero Möbius value.

Useful for online insertion, deletion and prefix queries.

## 7. Counting Coprime Pairs

Let $M$ be the maximum element.

$$
\sum_{i \lt j}[\gcd(a_i,a_j)=1]
=\sum_{d=1}^{M}\mu(d)\binom{cnt[d]}{2}
$$

Count pairs divisible by each divisor, then apply inclusion-exclusion.

## 8. Counting Pairs with Exact GCD

$$
\sum_{i \lt j}[\gcd(a_i,a_j)=x]
=\sum_{k=1}^{\lfloor M/x\rfloor}
\mu(k)\binom{cnt[kx]}{2}
$$

Divide both elements by $x$, then count coprime pairs.

## 9. Möbius Inversion

### Divisor Form

$$
g(n)=\sum_{d\mid n}f(d)
$$

$$
f(n)=\sum_{d\mid n}\mu(d)g(n/d)
$$

### Multiple Form

$$
g(n)=\sum_{k=1}^{\lfloor M/n\rfloor}f(kn)
$$

$$
f(n)=\sum_{k=1}^{\lfloor M/n\rfloor}\mu(k)g(kn)
$$

Useful when counting multiples is easier than counting exact values.

## 10. Reverse Enumeration

Alternative to Möbius inversion when calculating all exact GCD counts.

$$
g(x)=\binom{cnt[x]}{2}
$$

$$
f(x)=g(x)-\sum_{k=2}^{\lfloor M/x\rfloor}f(kx)
$$

Enumerate $x$ from $M$ down to $1$.

- $g(x)$ counts pairs whose GCD is divisible by $x$.
- $f(x)$ counts pairs whose GCD is exactly $x$.

## 11. Useful Identities

### Relationship Between Phi and Möbius

$$
\varphi(n)=\sum_{d\mid n}\mu(d)\frac{n}{d}
$$

### GCD Decomposition

$$
\gcd(a,b)=\sum_{d\mid\gcd(a,b)}\varphi(d)
$$

### Sum of Pairwise GCD

$$
\sum_{i \lt j}\gcd(a_i,a_j)
=\sum_{d=1}^{M}\varphi(d)\binom{cnt[d]}{2}
$$

### Counting Coprime Integers up to M

$$
\sum_{i=1}^{M}[\gcd(i,x)=1]
=\sum_{d\mid x}\mu(d)\left\lfloor\frac{M}{d}\right\rfloor
$$

### Counting Coprime Pairs in a Rectangle

$$
\sum_{i=1}^{n}\sum_{j=1}^{m}[\gcd(i,j)=1]
=\sum_{d=1}^{\min(n,m)}\mu(d)
\left\lfloor\frac{n}{d}\right\rfloor
\left\lfloor\frac{m}{d}\right\rfloor
$$

## 12. Complexity

Let $\omega(n)$ be the number of distinct prime factors.

| Operation | Complexity |
| --- | --- |
| Linear sieve | $O(n)$ |
| Factorisation using LPF | $O(\log n)$ |
| Enumerate square-free divisors after factorisation | $O(2^{\omega(n)})$ |
| Enumerate divisors of all integers up to $n$ | $O(n\log n)$ |
| Calculate all exact GCD pair counts from frequencies | $O(M\log M)$ |

### Harmonic Series

$$
\sum_{i=1}^{n}\left\lfloor\frac{n}{i}\right\rfloor
=O(n\log n)
$$

### Maximum Number of Distinct Prime Factors

| Upper Bound | Maximum distinct primes | Square-free divisors |
| --- | --- | --- |
| $10^5$ | 6 | 64 |
| $10^6$ | 7 | 128 |
| $10^7$ | 8 | 256 |
| $10^9$ | 9 | 512 |
| $10^{18}$ | 15 | 32768 |

## 13. When to Use

| Problem condition | Technique |
| --- | --- |
| Count integers coprime to $n$ within $1$ to $n$ | Euler's Totient |
| Count elements coprime to $x$ | Möbius + divisor frequency |
| Count coprime pairs | Möbius + combinations |
| Count pairs with exact GCD | Möbius inversion |
| Calculate all exact GCD counts | Reverse enumeration |
| Sum of GCD | Euler's Totient decomposition |
| Dynamic coprime queries | Square-free divisor enumeration |

## 14. Thinking Checklist

- Can I convert GCD into divisibility?
- Can I count multiples instead of exact values?
- Can I exchange the order of summation?
- Can I apply inclusion-exclusion over distinct prime factors?
- Can I ignore divisors with zero Möbius value?
- Do I need a single query or all answers?
- Can I use reverse enumeration instead?
- Can harmonic series bound the complexity?
