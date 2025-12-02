---
documentclass: article
papersize: letter
geometry:
- margin=24mm
fontfamily: charter
fontsize: 11pt


title: CS 396 Homework 5
author: Daniel Detore, Section D/LH
date: November 24, 2025
---
<!-- 
exported via:
pandoc src/solutions.md -o solutions.pdf -s --highlight-style=tango
-->


# Problem 1
## 1.1
```py
def mac(self, msg: bytes):
    m_arr = [len(msg).to_bytes(16, "little", signed=False).ljust(16,b'\x00')]
    for i in range(0, len(msg), 16):
        m_arr.append(msg[i:i+16].ljust(16,b'\x00'))
    tag = b'\x00'*16
    for m in m_arr:
        tag = self.cipher.encrypt(strxor(tag,m))
    return tag
```

## 1.2
```py
def verify(self, msg: bytes, tag: bytes):
    isvalid = (tag == self.mac(msg))
    return isvalid
```


## 1.3
We can trace how the tag $t$ will change for each $l$-length block $m_i$ of the message:
$$
\begin{aligned}
t_0 &= IV = 0 \\
t_1 &= F_k(t_0 \oplus m_1) = F_k(m_1) \\
t_2 &= F_k(t_1 \oplus m_2) \\
t_3 &= F_k(t_2 \oplus m_3) \\
t_4 &= F_k(t_3 \oplus m_4) \\
\end{aligned}
$$
$$
\texttt{return } t_4
$$

Here's how we can forge $t_4$.

1. Take some plaintext $m = m_1 || m_2$ where $m_1, m_2$ each have length $l$. 
2. Calculate $t_1 = \text{Mac}_k(m_1)$.
3. Calculate $t_2 = \text{Mac}_k(t_1 \oplus m_2)$.
4. Our third block should be $m_3 = t_2 \oplus m_1$. Then we will find that $t_3 = \text{Mac}_k(t_2 \oplus m_3) = \text{Mac}_k(t_2 \oplus t_2 \oplus m_1) = \text{Mac}_k(0 \oplus m_1) = {Mac}_k(m_1) = t_1$.
5. Our fourth block should be $m_4 = m_2$. Then we will find that $t_4 = \text{Mac}_k(t_3 \oplus m_4) = \text{Mac}_k(t_1 \oplus m_2) = t_2$.
6. We return $t_4 = t_2$.

Thus we have:

- A plaintext $P = m_1 || m_2 || t_2 \oplus m_2 || m_2$ with length $4l$.
- A valid tag for that plaintext $t = t_2$.

The receiver will authenticate tag $t$ for $P$ and thus accept $P$ despite $P$'s illegal length.



# Problem 2
See the full implementation in `src/rsa_impl.py`.

## 2.1
I basically crammed all of the relevant functionality of Python's built-in `pow` into my `modexp`. It has three main branches:

- On `exp == 0 or base == 1`, it simply returns 1 to avoid potentially breaking the other algorithms.
- On `exp > 0`, it uses Algorithm B.13 from Katz & Lindel pg. 554.
- On `exp = -1`, it uses an iterative version of the extended Euclidean algorithm to find the multiplicative inverse within the given modulus. My implementation is based on Wikibooks: [https://en.wikibooks.org/wiki/Algorithm_Implementation/Mathematics/Extended_Euclidean_algorithm#Iterative_algorithm_3](https://en.wikibooks.org/wiki/Algorithm_Implementation/Mathematics/Extended_Euclidean_algorithm#Iterative_algorithm_3). I combined the two relevant functions into one to save on computation time.

The entire function is as such (excluding docstrings):
```py
def modexp(base: int, exp: int, mod: int):
    result = 1
    if exp == 0 or base == 1:
        result = 1
    elif exp > 0:
        base = base % mod
        while exp > 0:
            if exp%2 == 1:
                result = result * base % mod
                exp -= 1
            base = base*base % mod
            exp //= 2
    elif exp == -1:
        x0, x1, y0, y1 = 0, 1, 1, 0
        a, b = base, mod
        while a != 0:
            q, a, b = b//a, b%a, a
            y0, y1 = y1, y0 - q * y1
            x0, x1 = x1, x0 - q * x1
        if b != 1:
            raise Exception("...")
        result = x0 % mod

    return result
```

## 2.2
My `enc` is quite simple:
```py
def enc(msg: bytes | bytearray, e: int, N: int):
    msg = int.from_bytes(msg, "little", signed=False)
    ciphertext = to_bytes(modexp(msg, e, N))
    return ciphertext
```
It converts the message `msg` to an integer `m`, calculates $m^e \text{ mod } N$, converts it back to bytes using the provided `to_bytes()`, and returns the result.

## 2.3
My `dec` is even simpler:
```py
def dec(cip: bytes | bytearray, d: int, N: int):
    msg = enc(cip, d, N)
    return msg
```
All `dec` needs to do is calculate $c^d \text{ mod } N$. All `enc` does is calculate $m^e \text{ mod } N$. So we call `enc` with $m = c, e = d, N = N$.

## 2.4
We have to find a $d$ where $ed \equiv 1 \text{ mod } (p-1)(q-1)$, i.e. $d$ is the multiplicative inverse of $e$ in the field $\text{mod } (p-1)(q-1)$. So we can use the functionality of `modexp` to calculate $d$.
```py
d = modexp(e, -1, (p-1)*(q-1))
```

## 2.5
```py
def keygen(p: int, q: int):
    e = 65537
    d, N = gen_private(e,p,q), p*q
    return e, d, N
```
We were told to fix $e=65537$. All `gen_private` does is generate $d$, and we know $N = pq$.

## 2.6
1. 65537 is larger than most $\phi(n)$, so it is valid with most realistic choices for $p$ and $q$.
2. $65537 = 2^{16}+1$, thus calculating $x^{65537}$ can be mostly broken down into squaring: ${(x^2)}^{16} *x$, which is more efficient than calculating $x*x*x* \cdots$. Prime numbers of this form $F_n = {(2^2)}^n+1$ are called Fermat primes. 65537 is the 4th Fermat number: $F_4 = {(2^2)}^4 + 1 = 65537$.
3. The binary representation of 65537 (`0b10000000000000001`) is short with few set bits.


# Problem 3
See the source for all code. I've only included the important functionality of each. E.g., the scripts hve some input checking to ensure that I was running them right in testing.

## 3.1
The main function of `md5.py`:
```py
path = argv[1]
output = "./"+path[:-4]+"md5.txt"

final = {}
with open(path, "r") as r:
    for line in r:
        line = line[:-1]
        hashed = md5(line.encode('utf-8')).hexdigest()
        final[line] = hashed
ks = sorted(final.keys())
with open(output, "w") as w:
    for i in range(len(ks)):
        key = ks[i]
        w.write(f"{key}: {final[key]}\n")
```

## 3.2
The main function of `sha256.py` (may or may not be `md5.py` after find-and-replace-ing "md5" to "sha256"):
```py
path = argv[1]
output = "./"+path[:-4]+"sha256.txt"

final = {}
with open(path, "r") as r:
    for line in r:
        line = line[:-1]
        hashed = sha256(line.encode('utf-8')).hexdigest()
        final[line] = hashed
ks = sorted(final.keys())
with open(output, "w") as w:
    for i in range(len(ks)):
        key = ks[i]
        w.write(f"{key}: {final[key]}\n")
```

## 3.3
The main function of `find_collisions.py`:
```py
users = argv[1]
passes = argv[2]

# can't be dict because users may share passwords.
uhashes = []
unames = []

with open(users, "r") as u:
    for line in u:
        name, hashed = line.replace('\n', '').split(": ")
        unames.append(name)
        uhashes.append(hashed)
assert(len(unames) == len(uhashes))

# key -> value: hash -> raw
passwords = dict() 
with open(passes, "r") as p:
    for line in p:
        raw, hashed = line.replace('\n', '').split(": ")
        passwords[hashed] = raw

# key -> value: name -> raw
output = dict()

for i in range(len(uhashes)):
    hashed = uhashes[i]
    if hashed in passwords.keys():
        output[unames[i]] = passwords[hashed]

ks = sorted(output.keys())

with open("cracked.txt", "w") as w:
    for i in range(len(ks)):
        key = ks[i]
        w.write(f"{key}: {output[key]}\n")
```

## 3.4
1. Force users to pick less common passwords. This would stop us from being able to match the hashes against `rockyou2000.txt`.
2. Don't clearly associate usernames and passwords. For example, use the honeywords system and store the information separately. This would stop up from simply linking usernames to hashes then hashes to cracked passwords.

## 3.5
1. **Brute-force**: Run hashes against a subset of the wordlist. A larger subset of the wordlist means you can crack more passwords
2. **Rule-based attack**: Apply some sort of pre-processing rule to the wordlist to produce more possible passwords. (E.g.: for every possible password, also try that password with all occurrences of `s` replaced with `$`.) More rules means more possible passwords to test, but opens more passwords to being cracked.