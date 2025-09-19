# Proof

Let $Σ$ be a finite alphabet and $ \operatorname{SHIFT}(\sigma)$ be defined for nonempty $\sigma$ by $\sigma = a w$ ($a\in Σ,\; w\in Σ^*$) and $\operatorname{SHIFT}(\sigma)=w a$. For a language $L\subseteq Σ^*$ define

$$
\operatorname{SHIFT}(L)=\{\operatorname{SHIFT}(\sigma)\;:\;\sigma\in L\}.
$$

Fix a regular language $L$. For each symbol $a\in Σ$ define the left quotient

$$
a^{-1}L := \{\,w\in Σ^* \;|\; a w \in L\,\}.
$$

It is standard that if $L$ is regular then $a^{-1}L$ is regular (one way to see this: if $M=(Q,Σ,\delta,q_0,F)$ is a DFA for $L$, then $a^{-1}L$ is recognized by the same DFA but with start state $\delta(q_0,a)$).

Observe that every string in $\operatorname{SHIFT}(L)$ has the form $w a$ for some $a\in Σ$ and some $w$ with $a w\in L$; hence

$$
\operatorname{SHIFT}(L)\;=\;\bigcup_{a\in Σ} \; \{\,w a \;|\; w\in a^{-1}L\,\} \;=\; \bigcup_{a\in Σ} \; (a^{-1}L)\cdot\{a\}.
$$

Each $a^{-1}L$ is regular, concatenation with the singleton language $\{a\}$ preserves regularity, and a finite union of regular languages is regular. Therefore $\operatorname{SHIFT}(L)$ is regular.

(If $L$ contains the empty string $\varepsilon$ it does not affect the argument because $\varepsilon$ cannot be written as $a w$ with $a\in Σ$, so no special case is needed.)

Thus $ \operatorname{SHIFT}(L)$ is regular whenever $L$ is regular. ∎
