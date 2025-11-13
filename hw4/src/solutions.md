---
documentclass: article
papersize: letter
geometry:
- margin=24mm
fontfamily: charter
fontsize: 11pt


title: CS 396 Homework 3
author: Daniel Detore, Section D/LH
date: November 12, 2025
---
<!-- 
exported via:
pandoc src/solutions.md -o solutions.pdf -s --highlight-style=tango
-->


# Problem 1
## 1.1
The relevant basic security properties are confidentiality and availability. Confidentiality is necessary because Alice and Bob are using an insecure channel, so they need to find a roundabout way to make their communications confidential. Availability is necessary because the easiest way to make the communication confidential is to scramble it beyond reversibility -- but then the communication is meaningless. Integrity is off the table because Alice and Bob have no control over the channel itself.

## 1.2
This protocol supports availability, since the operations that make the messages confidential are reversible. Alice and Bob can assume:

- $x = k_a \oplus r$
- $y = k_b \oplus x$

Alice wants to check if $k_a = k_b$, so she can assume $r=y$ and construct:
$$x = k_a \oplus (k_b \oplus x) = (k_a \oplus k_b) \oplus x$$
Then if $k_a = k_b$ then $k_a \oplus k_b = 0$, thus: $x = 0 \oplus x = x$.
So $r=y \Leftrightarrow k_a = k_b$.
This algorithm consists of simple calculations for Alice and Bob to encrypt and then decrypt the information.

This algorithm does not support confidentiality, however. Assume there is an interloper Mallory who can eavesdrop on Alice and Bob's conversation. If Mallory receives both $x$ and $y$, she can find $k_b = x \oplus y$. If $k_a = k_b$, she will have both Alice and Bob's keys, and they have no way of knowing that she does. If $k_a \neq k_b$, Alice and Bob will probably generate a new key; then Mallory will be able to decrypt old messages (if she even has access to them), but not necessarily new ones.


# Problem 2
## 2.1
For the sake of theory, let's ignore brute-force tactics.

### When $t=1$
This attack is possible.
$t=1$ reduces the Vigenere cipher to the shift cipher. We can simply rotate all of $c$ until first character is `a`. If the entire password is not `abcd`, rotate it forward once and check if it's `bedg`.

### When $t=2$
This attack is not possible without more information.
`a` and `c` are two rotations apart, and so are `b` and `d`. Since these two characters would be affected by the same letter of the key, we cannot simply rotate to find which is the correct location to rotate to. The same goes for `b` and `d` in $p_1$, and `e` and `g` in $p_2$. Since no letter of the password can be confirmed, we cannot decide between $p_1$ and $p_2$.

### When $t=3$
This attack is possible.
We can rotate $c$ until the first character is `a`; if its last character is `d`, then the password is `abcd`. If not, rotate them and check if the first character is `b` and the last character is `g`; if it is, then the password is `bedg`. 

Unlike when $t=2$, `a` and `d` are 3 rotations apart while `b` and `g` are 5 rotations apart. Since the first and last character are affected by the same letter of the key, the fact that these pairs have different rotational distances allows this attack to happen.

### When $t=4$
This attack is not possible.
We must assume that the key has 4 unique characters and thus each space of $c$ has been rotated by an effectively random amount. There is no way to reduce this problem without knowing more information.


## 2.2
I will assume that we, the attacker, know that the cipher is a mono-alphabetic substitution cipher.

### 2.2.i
26 characters. Ideally, we would send `abcdefghijklmnopqrstuvwxyz` and simply get back the substitution alphabet.

### 2.2.ii
Assuming case insensitivity and allowing common abbreviations, we can use the perfect pangram `"Mr Jock TV quiz PhD bags few lynx"` (26 characters). Using only full words, there is the 27-character pangram `"Quick nymph bugs vex fjord waltz"`. Source: [Wikipedia, "Pangram" \(https://en.wikipedia.org/wiki/Pangram\)](https://en.wikipedia.org/wiki/Pangram).

### 2.2.iii
The mono-alphabetic substitution cipher is perfectly secure if the plaintexts are only one character long and each ciphertext uses a different key. When the attacker only has one character, that character could be mapped to any other character, but they cannot know which without more information. If plaintexts can be multiple characters then we open the door to frequency analysis attacks, since the mono-alphabetic substitution cipher does not mask the frequency of characters. Carefully constructed plaintexts can foil frequency analysis, but the *construction* of the cipher will still be insecure.

# Problem 3
See the full process in `src/decypher.py`.
Our goal is to get the key, but using bits of the key to decode other messages also gets us closer to it.

1. First, we XOR all the messages together to try to uncover any piece of the key. `print_valid_bytes` prints only letters and spaces, replacing all other bytes with a hyphen.
    
    ```py
    for i in range(len(c_str)):
        for j in range(i+1, len(c_str)):
            print(f"{i+1:2}^{j+1:2}: ", end= "")
            print_valid_bytes(strxor(c_str[i], c_str[j]))
    ```
2. The easiest string to fill in is message 2 XORed with message 11. We'll guess what bit of it we can, and fill the rest with spaces:
    
    ```
    2^11: -----O--NT-------UN---F--TLY-WELL
    2^11:                    PERFECTLY WELL
    ```
    
    It's somewhat of a big swing, but it worked.
3. Then we will XOR that guess with all of the messages to uncover a bit of the key. Using this function:

    ```py
    def check(guess: str) -> None:
        for i in range(len(c_str)):
            result = strxor(c_str[i], guess.encode('utf-8'))
            print(f"{i+1:2}^guess: ", end= "")
            print_valid_bytes(result)
    ```

    the closest we can get is:
    
    ```
    2^guess: ---s-T---y----r---tLYsECUREalWAYS
    2^guess:             PERFECTLYSECUREALWAYS
    ```

4. We'll use that key to uncover another message:
    
    ```
    3^guess: --- ---K---stIME-PAD-iS-WORkING--
    3^guess:         ONE TIME PAD IS WORKING  
    ```

    This is another big swing -- but, since we know these messages are from CS 396 TAs, we can safely assume they'd be talking about OTP.
5. From this we uncover another bit of the key:
    
    ```
    3^guess: --- ---KEYispERFeCTLysEcUREaLWAys
    3^guess:    THISKEYISPERFECTLYSECUREALWAYS
    ```

6. That guess ended up being wrong, but we can take yet another big swing to fill in all 33 characters:
    
    ```
    6^guess:   -S-jluLD Be-QUITE-EmBARRAsSING-
    6^guess: THAT WOULD BE QUITE EMBARRASSING 
    ```

7. Then use that message to search for the key again:
    
    ```
    6^guess: THISOtpkEYISpeRFECTlYsECUREaLWAYs
    ```

    After a few trials we will find that the key is in title case:
    
    ```
    6^guess: ThisOTPKeyIsPerfectlySecureAlways
    ```

    (The messages are mostly readable with the all-caps key, but this is the *true* key.)

Using this key, here are all of the messages:
```
 1^guess: Testing testing can you read this
 2^guess: Yep I can read you perfectly well
 3^guess: Awesome one time pad is working
 4^guess: Yay we talk about the answers now
 5^guess: I hope no student can read this
 6^guess: That would be quite embarrassing
 7^guess: Luckily OTP is perfectly secret
 8^guess: Wasnt there a catch or something
 9^guess: Maybe yet I didnt pay attention
10^guess: We should really learn about it
11^guess: Nah dont think we need to
```

Of course, Alice and Bob spaced out when we learned that *one-time-pad* encryption is only perfectly secure if the pad is only used *once*.

# Problem 4
## 4.1
- By the early 2000s, cryptographers have noted the limited amount of approved PRGs. Many of the extant PRGs have well-known weaknesses and a new standard would do wonders to protect sensitive information at the federal level. 
- The NSA wants at least one of the new encryption methods to be breakable, but only by them. They (allegedly) pay a hefty sum to include DUAL_EC_DRGB in ANSI X9.82. It (allegedly) has a backdoor that they and only they could possibly know about and exploit. It is published with very little documentation as to mask that fact, allegedly.
  - Some authors of the standard notice the possibility of a backdoor and offer a way for implementers to choose their own initialization points -- however that method breaks the standard, so the backdoor would be available on all *important* implementations.
- In 2004, the NSA (allegedly) pays $10 million to make Dual_EC_DRBG the default CSPRNG in BSAFE -- (allegedly) allowing the NSA to read anything encrypted with the default encryption methods in Java and C.
- In January 2005, two cryptographers describe a backdoor in Dual_EC_DRBG, which happens to be the one that (allegedly) exists.
- By December 2005, the ISO, NIST, and ANSI standards all include Dual_EC_DRBG. ISO was likely following the lead of NIST and ANSI. NIST was just happy to see a new PRG and copied it over without a second thought, according to Matt Green. And ANSI, who published it first, had (allegedly) been paid to. A combination of over-eagerness and corruption allowed this backdoor to become and international standard.
- By 2012, Dual_EC_DRBG has been updated by NIST and proven beyond insecure by cryptographers many times over.
- The NSA's interloping is confirmed and made public in 2013. NIST denies it, but RSA Security advises against the use of Dual_EC_DRBG. Two days later, NIST also advises against it.
- In 2015, the NSA's director of research admits that the entire fiasco should have been avoided and they should have dropped Dual_EC_DRBG after its backdoor was proven in 2005 -- before it was made standard. NIST *finally* completely disavows Dual_EC_DRBG in June.


## 4.2
I'll base this answer on Part II of "An Introduction to Cybersecurity Ethics" by Vallor and Rewak from `cybersecurity-ethics-vallor-2018.pdf`.

First, we should note that the standard version of Dual_EC_DRBG has been proven insecure by:

1. NIST authors Kelsey and Barker before ANSI or NIST published it.
2. Goh, Boneh, Pinkas and Golle in October 2003, before ANSI or NIST published it.
3. The two Certicom members of the ANSI X9.82 standardization committee after ANSI had published it.
4. Gjosteen in March 2006, in a draft written the same month the algorithm was made public.
5. Brown, also in March 2006.
6. Schoenmakers and Sidorenko in May 2006.
7. Young and Yung in June 2007.
8. Shumow and Ferguson in August 2007, who mimicked the exact attack the NSA could pull off.
9. The Showden leaks in January 2013, which confirmed the existence of a backdoor.
10. Checkoway et al. in 2014.

The NSA, knowing that Dual_EC_DRBG is unsafe, slow, and fragile, may have paid ANSI to include it in ANSI X9.82 and most likely paid RSA $10 million to make it the default algorithm in BSAFE. The existence of the backdoor was proven (at least) 10 times over before NIST, ANSI, or ISO deigned to mark it unsafe.

Vallor and Rewak ask:

> If there is a serious breach of our system or other security violation leading to significant harm, will we be able to justify our security resource allocations to affected stakeholders (system users, clients, customers, investors, the Board, the media, members of the general public)? Or will we be rightly judged as having been unprepared and negligent in our provisions for cybersecurity? (p. 16)

Let's just assume that the NSA's actions count as "a serious breach" of cybersecurity, and since the algorithm is used at a federal level, that breach will definitely lead "to significant harm." We can find an answer to this question in spades from the NSA's then-director of research, Michael Wertheimer. He published "Encryption and the NSA Role in International Standards" in 2015, soon after NIST began admitting that Dual_EC_DRBG was insecure. 
(Source: [http://dx.doi.org/10.1090/noti1213](http://dx.doi.org/10.1090/noti1213))

> With hindsight, NSA should have ceased supporting the dual EC_DRBG algorithm immediately after security researchers discovered the potential for a trapdoor.

I.e.: the NSA has been "rightly judged" by academia and the public as unprepared, ill-conceived, and bad-intentioned. Their reasons for continuing should not have outweighed the hit to their reputation.

> The costs to the Defense Department to deploy a new algorithm were not an adequate reason to sustain our support for a questionable algorithm.

I.e.: the NSA was "negligent in \[their\] provisions for cybersecurity" and decided to continue using the algorithm for ten years because they couldn't afford to make a new one. They spent $10 million to make it the default, but couldn't afford to simply develop a new algorithm that didn't suck but also had a backdoor.

> In addition, we will publish algorithms before they are considered for standardization to allow more time for public scrutiny... 
> 
> With these measures in place, even those not disposed to trust NSA’s motives can determine for themselves the appropriateness of our submissions ...
>
> We hope this open affirmation and our adherence to it will chart a course that all mathematicians will agree is appropriate and correct. ...
> 
> It is my sincerest hope that the AMS will always see NSA mathematicians as an important part of its membership.

I.e., they have taken notice of the reception to their interloping and hope that this press release is a satisfactory apology for making true security and privacy more difficult for every programmer and US citizen (or everyone on the planet, since ISO is international). Please let them do it again.


## 4.3
Let's look at the codes of ethics for each of the organizations involved.


### ANSI
ANSI were the first group to publish Dual_EC_DRBG. Their code of conduct is available at [https://www.ansi.org/resource-center/code-conduct](https://www.ansi.org/resource-center/code-conduct). The only section that attempts to lay out a code of ethics is this passage:

> **Adherence to Ethical Values**
> 
> You are expected to act with the highest level of integrity, good faith and honesty and comply with all ethical standards and policies prescribed by ANSI...

There is no other mention of ethical standards or policies so we'll assume this is all they have to say. Most importantly, all ANSI participants are expected to act in "good faith." This was clearly violated when they decided to publish an algorithm that should certainly not have been published. ANSI authors Kelsey and Barker did, however, give the benefit of the doubt, and establish ways for implementers to create their own initialization values and make the algorithm truly safe; so, they at least partially followed the code. If there was pressure from the NSA to publish the algorithm, they made a reasonable compromise in publishing it with the caveat that it might be unsafe. Another problem came from NIST: if implementers chose their own initialization points, they could not get certified.

### NIST
NIST's does not have a public organization-wide code of conduct. They are, however, a division of the U.S. Department of Commerce, which does have one. Source: [https://www.commerce.gov/sites/default/files/2023-08/commerce-summary_of_ethics_rules-2022_1.pdf](https://www.commerce.gov/sites/default/files/2023-08/commerce-summary_of_ethics_rules-2022_1.pdf).

It includes the following:

> 8. Employees shall act impartially and not give preferential treatment to any private organization or individual.

Which... actually allows the backdoor, since the NSA is a public organization. Maybe the backdoor was actually explicitly allowed by this code of conduct? Not really. Another line reads:

> 11. Employees shall disclose waste, fraud, abuse, and corruption to appropriate authorities.

- We previously saw Wertheimer admit that the project was somewhat of a waste of time and funds.
- It would be fraud to propose the algorithm as cryptographically secure, which they did.
- The backdoor is definitely an abuse of NIST standardization and of implementers for forcing them to use the insecure version of the algorithm.
- It might not count as corruption, but it's definitely fishy that the NSA wants to be able to simply read vitally important and incredibly sensitive material from the American public. They also paid $10 million to make it happen, which is not a good look.

Note, however, that point 11 does not specify that "waste, fraud, abuse, and corruption" cannot *happen* -- just that they must be *reported*. It would make much more sense to say, perhaps:

> 11. Employees shall disclose waste, fraud, abuse, and corruption to appropriate authorities **and avoid taking part in any activity that could be classified as such**.

### ISO

[ISO's Code of Ethics (https://www.iso.org/publication/PUB100011.html)](https://www.iso.org/publication/PUB100011.html) was actually published in 2023, long after the Dual_EC_DRBG situation, but it's still worth taking a look at.

They have a similar line to ANSI: "2. Perform and act in good faith." They have another similar line with a somewhat basic definition of ethics:

> 3. Behave ethically.
> 
> We act with honesty, integrity, respect, openness and transparency in all our dealings.

Since ANSI published Dual_EC_DRBG with very little documentation or explanation, ISO perhaps should have tried to get more clarification about its inner workings before publishing it. That course of action would have upheld their transparency. Publishing an algorithm with a proven backdoor as if it were secure is also dishonest, and shows a lack of integrity. Another important point:

> 7. Protect confidential information
> 
> We protect the integrity of discussions and debates and do not disclose information which is confidential by its very nature.

Of course, any information that is being encrypted is confidential by its very nature. By publishing Dual_EC_DRBG, they damaged the integrity of any information encrypted with it.

> 9. Avoid and prevent any form of bribery or corruption
> 
> We shall not, directly or through intermediaries, offer or promise any personal or improper financial or other advantage in order to obtain or retain an advantage from a third party; nor shall we accept any such advantage in return for any preferential treatment.

Even though there was no certainty that the NSA had any monetary dealings with the creation and spread of Dual_EC_DRBG in 2007 when ISO published it, they took a while to rescind it after it was confirmed and made public in 2013.

And, finally, one that needs no explanation:

> 6. Declare actual and potential conflicts of interest and manage them appropriately.


### NSA
The NSA's ["Core Values" page (https://www.nsa.gov/Culture/Core-Values/)](https://www.nsa.gov/Culture/Core-Values/) is blank, which would mean nothing.

