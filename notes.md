# 9/5
- what does security mean?
  - the CIA triad:
    1. confidentiality: can untrusted people see my resources?
    2. integrity: can untrusted people alter my resources?
    3. availability: can i still use my resources?
  - so security ~= does the system maintain the confidentiality, integrity, and availability of its resources for those who are authorized to access them?
- information states:
  - transmission: moving data from one system to another
  - ???
  - processing: computations involving the data
- security measures:
  - technology: something implemented and used to ensure certain properties maintained through information states. making infrastructure that is inherently impossible to compromise.
  - policy and practice: former is something that says what information can be accessed by whom and how, latter is a procedure to enhance security
  - education, training, awareness: making people understand security at a level appropriate for them
- policy is a statement of what is and is not allowed
  - used as the operational definition of security in a given context
- mechanisms are the means by which policies are enforced
  - methods, tools, or procedures
- 3 goals: 
  - prevention: prevent attackers from violating security policy
  - detection: detect attackers who violate security policy

# 9/8
- ethical challenges: what obligations do we have to the public and why?
- legality != ethicality
- common ethical challenges:
  1. balancing security & other values
  2. threat/incident response
    - you are ethically responsible for having resources and a response to attacks, i.e. ransomware threatening to release your client's sensitive info
  3. security breaches/vulnerability
    - tell your users about a ransomware attack before or after it's solved?
  4. networking monitoring and user privacy
    - should stevens be able to read all our emails? if they should be, should they actually do so?
  5. competing interests and obligations
    - users' wants vs your wants vs shareholders' wants (we <3 the shareholders)
  6. data storage and encryption
    - free apps are not free, they are collecting and selling your information
    - is it ethical? well, there're no laws against it :)
  7. iot, smart grid, product design
    - zucc already knows i like my toast at setting 3
  8. accountability for cybersecurity
    - who is in trouble? one person, the team, the department...?
  9. security research and testing
    - disclose exploits to companies? zero-day it?
  10. broader impacts of cybersecurity practice
    - make sure people understand WHY best practices work and update them when they are no longer best
- we build systems for the public, thus we are obligated to act for the public good
- we build systems with the potential for harm, this we are obligated to minimize that potential
- who is The Public?
  - me bro
  - users
  - anyone whose data is collected for the app, even if they aren't actually a user
  - generally: stakeholders
    - anyone who can be impacted by our actions
    - family, friends, coworkers, neighbors, clubs, community, church, country, and others around the world
    - some stakeholders are more impacted by others
    - this includes you yourself.
- metaethical frameworks
  - ryan has his own, and he tries to be fair with it
  - forget "what Should we do" this is "what is Should"
- metaethical framework = definitions of ethics terms
- major frameworks:
  - non-cognitivist
    - denies that moral statements are indicative (have ontological implication) or propositional (have truth value)
      - ontological implications: "the apple is red" implies that "apple" and "red" exist.
      - the proposition is that the apple *is* actually red.
    - emotivist
        - moral statements are expressions of feeling.
        - "x is right" = "we like x"
    - prescriptivist
        - moral statements are commands.
        - "x is correct" = "you must do x"
  - cognitivist
    - moral statements convey information about the speaker of a moral judgement
    - subjectivist
      - private subjectivism: moral statements express the psychologic state of the speaker: 
        - x is right = i like x
      - cultural relativism: moral statements express cultural sentiments
    - objectivist: moral statements are stating facts about the acts of morality themselves or the objects said to have value
      - ethical naturalism: moral properties can be reduces to or identified with natural properties
      - ethical nonnaturalism: moral properties are unique and irreducible
        - x is right = x has an intrinsic property of moral rightness


# 9/15
- subjects and objects have a security clearance
- levels and categories as a tuple $(L,C)$ can form a lattice under the "dominates" relationship
  - $\text{dom}$ is the opposite of $⪯$
  - $(L',C') \text{ dom } (L,C)$ if $L'\leq L \land C' ⊆ C$
- Simple security condition (SSC): no reads up
  - S can read O iff S dom O
- Star * property: no writes down
  - can't write down, because this gives you the ability to leak higher confidentiality info into lower places
- Discretionary Security Property (DSS):
  - every exercisable right that a subject has over an object must be in the access control matrix, or the DSS is violated
- Basic security theorem: if every state transition preserves SCC, *-property, and DSS, then the system is secure.

# 9/17
- biba lattice module (Strict Integrity Model)
  - biba assumes *you*'ve assigned everyone integrity levels
  - no reads down, no writes up
  - ensure that integrity cannot be lowered through any transfer path
- Program security

# 9/19
- robust programming: handling every edge case inherently
  - four principles:
  - be paranoid
    - never assume anything will Just Work
    - other code will break and your code will have problems
    - make it easy to detect and report these problems
  - assume stupidity
    - the users will not read the docs, you will mess up the programming, ...
    - good error messages make your life and interacting with users who have problems easier
    - error codes should have good explanations somewhere 
  - avoid dangerous implements
    - "dangerous implement" = anything your routine sexpect to remain consistent across calls
    - e.g. leave your phone on a park bench and come back an hour later. no guarantees.
    - most importantly, files are likely to change unless you can enforce access control
  - never say never
    - decide how to deal with impossible cases
    - use assert statements to constrain states and fail fast
- double pointers are evil
- always check:
  - parameters
  - value consistency
  - edge cases

# 9/22
- design decision: tokens
  - prevents user from modifying things without your knowledge
  - static means it cannot leave the source file
  - constant means it cannot change
- we can implement the errno pattern since C doesn't have try-catch/except
  ```c
  // contains a message describing the last error.
  extern char qe_errorbuff[256];
  ```

# 9/24
- in register names, `e__` =  4 bytes, `r__` = 8 bytes
- ebp (base pointer) points to the base of the stack for the current frame
- esp (stack pointer) points to the actual end (bottom) of the stack
- rip (instruction pointer) is the program counter
## gdb
- `info functions` shows the address of functions
  - only available if there is a symbol table, which is in debug builds
- `movabs` assembly might reveal a hardcoded string as hex codes

# 9/26
- printf given more format specifiers than arguments might leak information from the extra registers it will look at
  - e.g. given 2 specifiers but 1 argument, it will print rdx (3rd argument in calling convention; format string is 1st argument)
- use-after-free and double-free have undefined behavior
  - break in different ways depending on implementation of `malloc()` and `free()`

# 9/29
- shellcode: our injected code. called this because we used to want to make the program send us to a shell
  - e.g. trying to inject `execve("/bin/sh", NULL, NULL)` like in class
  - input the assembly to call that `execve(...)` as input, then overwrite the return address with the start of that input buffer
- System/Compiler defenses
  - makes buffer overflows much more difficult
  - memory protection: access control for memory
  - stack canaries: if buffer overflows, the canary dies (known value at known location is overwritten), then the program will crash before it can be exploited
    - canary is pseudorandom, set in function prologue and checked in epilogue
    - last byte is null, which protects dumping from a `printf()` with too many specifiers (a `%s` reaching `\0` ends printing)
    - LSB of canary is usually null
  - pointer authentication: generalize canary idea to ALL pointers
    - we don't need ALL of the address space on a 64-bit system, so we can use those top few bits for canaries
    - this canary is a Pointer authentication Code
    - now the hacker needs to guess that PAC to move to their own addresses
      - if they don't have it and they try to jump to an unauthenticated (or incorrectly authenticated) address, the program will crash
    - less common because it requires hardware support, becoming more common as it gets more support

# 10/1
- the canary only protects the stack
- absolute addresses might be leaked, from there you can recalculate locations of other functions from regular addresses
- if we can't execute any code from stack or heap, we can use what's already there
  - return to libc
    - if you know where libc is, you can find functions (`system()` perhaps) and run what you want
  - return-oriented program
    - finding return instructions, looking at what code comes before it, and construct a program based on those bits
- gadgets: assembly snippets that end in a return

# 10/3
- system design principles:
  - least privilege
    - a subject should only be given privileges needed to complete its task
    - i'm on a need-to-know basis
  - fail-safe defaults
    - unless a subject has explicit access to an object, it should be denies access to it
    - fail-closed vs fail-open
    - security state operations should be atomic
      - atomic = should only ever totally succeed to totally fail
      - if any security tasks fail, changes are reverted to remain secure
      - remember those commands from the textbook? those should be atomic
      - requires a system to recognize when an atomic operation has failed
  - economy of mechanism
    - should be as simple as possible. more complexity gives room for more errors
    - fewer errors, easier review and testing, fewer assumptions necessary (means less faulty assumptions to take advantage of)
  - complete mediation
    - all object access attempts should be checked for permission
    - broken by linux; when you open a file then lose permission to read it, you can still read from it anyway
      - file descriptor is associated to perms from when you originally opened the file
  - open design
    - security should not depend on hiding its implementation
      - because reverse engineering
    - different from hidden keys or passwords; those aren't algorithms, they're just bits of data
      - but they should be minimized
      - it's easier to keep fewer secrets
  - separation of privilege
    - do not grant permission based on a single condition
    - avoids having a single point of failure
  - least common mechanism
    - mechanisms to access resources should not be shared
    - makes sure attackers can't use the same exploit to get multiple resources
      - again, avoiding single point of failure
    - standardization widens the area of effect of an attack
      - if the standard gets exploited, EVERYONE gets effected
      - e.g. ASLR
  - least astonishment
    - people should be able to understand how/why the mechanism works
    - if it's too complicated to use, things go wrong
    - mechanisms add friction
      - no friction = no security
      - too much friction = people avoid mechanism
- identity
  - we need to disambiguate entities (subjects, objects, files, processes...) 
  - principal - a unique entity with associated identity/identities
    - e.g. one user = one guy = a principal
  - files and objects (eg unix):
    - kernel sees a file as an inode
    - processes see it as a file descriptor
    - users and processes see them as filenames or paths
      - and paths are either relative or absolute
  - a really specific URL is an identity
  - users
    - identity tied to a single entity
    - e.g. linux:
      - UID is a 16-bit integer
      - can map multiple login names to the same UID
        - i.e. names are for fun, the important info is UID
      - a process can have a real UID and an effective UID
        - real: the UID of the user who invoked the process
        - effective: expresses the privilege that the process is running with
  - groups and roles
    - groups let you give rights to a set of principles simultaneously
    - roles are groups that tie membership to function
      - ties membership to a particular function
      - e.g., a system with an unprivileged root needs root to join the admin group to do root stuff, then it leaves once it's done. admin is more of a role than a group here.


# 10/6
- access control mechanisms - putting access control theories into practice
- one big table with every user and every file? definitely bad, untenable
  - instead each file gets one column, with which rights each user gets
- with too many users, this gets too long though 
  - use abbreviated ACL
  - unix gets around this by splitting all users into owner, groups, and outsiders
  - this is what those `-rwxrwxrwx` strings are for: file type, then `rwx` for owner, owner's group, and outsiders
  - with this, we can no longer specify rights per one user, only three spots in the list
  - also can't specify "everybody except one guy"
- extended ACL
  - basically abbreviated ACL but allow extensions with more granular detail
  - algorithm + specific list of rules + specific format on the presentation that i'm not typing up rn
- capability lists (c-lists)
  - logical transpose of ACLs
  - instead of storing columns of files with perms for each users, we store rows of users with their perms for each file
  - capabilities are like access tokens
    - if you have the token, you have the rights, and vice-versa
  - e.g. file descriptors
    - when you get an fd, it has the permissions baked into it
  - implementation:
    - we need to stop the subject from altering or forging capabilities
    - to do so we can use
      - tagged architectures (hardware)
      - memory page/segment protection (hardware)
        - put access permissions on actual memory pages
        - store capabilities in a read-only memory segment
      - cryptography
        - encrypt or hash the capability table
- c-lists vs ACLs
  - c-lists: given a subject, what objects can it access?
  - ACLs: given an object, what subjects can access it

# 10/8
- authentication: bind an identity to an external entity
  - external entity needs to provide information ot confirm its identity
    - something the entity knows (password, SSN, ...)
      - has to be something ONLY they know. sarah palin got hacked when her security question answers were public knowledge
    - something they have (passport, badge, keys, ...)
    - something the entity is (fingerprint, face id, ...)
- password cracking
  - dictionary attacks: use common or known passwords
  - anderson's formula: probability of brute forcing a password
    - $$P \geq \frac{TG}{N}$$
      - p = probability of guessing
      - T = time to guess
      - G = guessed per unit time
      - N = number of possible passwords 
        - simple example: size of allowed character set raised to max length allowed
- something you have
  - one-time passwords
    - software: e.g. an app (we <3 okta)
    - hardware: e.g. security key
  - biometrics
    - requires assumptions:
      - proper initialization: assuming the user set it up correctly, and the user is the right person
      - environmental variations
      - measurement variations
        - e.g. taking multiple scans of fingerprints
      - data/software integrity
        - you let the samples get corrupted or leaked
      - secure communications
      - replay-proof
        - replay attack: interloper copies and sends back a signal that happens to be the "access granted" signal

# 10/10
- access ring system
  - objects have access brackets, which is a range of access levels that the ring must be above/below/between for different actions
  - based on bell-lapadula model
  - inspired privileged/unprivileged access mode (just two rings)

# 10/15
- confinement problem: we want to stop confidential information from going out of / going from the server
  - the *server* needs the information to do some process, but use user doesn't want the *service provider* (server/program's owner) to have access to that information
- goal: total isolation
  - processes cannot be observed or communicated with; thus is cannot leak any information
  - pretty difficult
  - process won't leak information to the system, process can't access system info
- virtual memory: every program thinks it gets the entire memory space, but it's just the fraction of it that that OS gives it
- vm hypervisor/virtual monitor virtualizes all of the resources of the physical system
  - when programs try to access hardware, it is all mediated by the hypervisor
  - it abstracts the hardware which lets multiple OSes over 
  - type 1: wsl2 (hyper-v) et al run directly on host's hardware
    - runs faster
  - type 2: virtualbox et al run as a process on the host
  - transitive confinement: if you confine the OS, you confine everything within it as well
  - VM is good but not perfect isolation because ultimately the resources are still shared
- containers (docker)
  - run on top of OS and a container runtime and share a kernel (and can share their own OSes) that is separate from yours
  - pwn.college runs on docker
- sandboxing

# 10/17
- a channel can only be covert if they both know about the communication
  - otherwise it's a side channel
- caches are extra levels of fast memory in between the registers and main memory
  - one load also loads a bunch of stuff into caches. it's assumed that if you load something, you might also want stuff near it
- cache invalidation:
  - p and q can both read/write to memory regions that share a cache line
  - p writes and loads the cache
  - q writes and loads new data into the cache
  - q checks how long it takes to read from its memory
    - cache misses are expensive so it will take longer
  - if the read time wasn't longer, then p did not actually load anything
- side channels
  - active side channel: [prime and probe](https://security.stackexchange.com/questions/213212/cache-side-channels-prime-probe-attack)
  - passive side channel: exclusively observing another process
- e.g. in a simple password checker (in a loop checking each character), a better guess takes longer to guess and a worse guess fails faster

# 10/20 (Midterm Review)
- handwritten double-sided cheat sheet

## access control / models
- $(L_a, C_a) \text{ dominates } (L_B, C_B) \Leftrightarrow L_A \geq L_B \land C_A \supseteq C_B$
- bell-lapadula (confidentiality)
  - no reads up, no writes down
  - writes up allowed, reads down allowed
- biba (integrity)
  - no writes up, no reads down
  - writing down allowed, reading up allowed
- both obey discretionary access control (DAC)
  - just because you have the rights doesn't mean you can actually get the thing
  - if the policy allows it but the owner has disabled something (eg disallowed you from accessing a file) that takes precedent

## C things
- recall [x64.syscall.sh](https://x64.syscall.sh/)

| arch   | syscall NR | return | arg0 | arg1 | arg2 | arg3 | arg4 | arg5 |
| ------ | ---------- | ------ | ---- | ---- | ---- | ---- | ---- | ---- |
| x86_64 | rax        | rax    | rdi  | rsi  | rdx  | r10  | r8   | r9   |

- gets, fgets, read, fread, printf
  - gets, fgets automatically add null terminator
- memcpy, strcpy, strncpy, strlen, sizeof, strcmp, strncmp
- string manipulation
- strings are null-terminated
- x86_64 calling convention
  - addresses are 8 bytes
  - arguments are passed via registers then stack
- x86_64 stack layout

## HW 2 problem 2
- homework solutions are available

# 10/27
- a cryptosystem is a 5-tuple: $E, D, M, K, C$
  - $M$ is the set of plaintexts
  - $K$ is the set of keys
  - $C$ is the set of cipher texts
  - $E: M \times K \rightarrow C$ is the set of enciphering functions
  - $D: C \times K \rightarrow M$ is the set of deciphering functions
- simple ciphers:
  - shift cipher: rotate the letters through the alphabet
    - caesar cipher is rotate by 3
    - rotation cipher is rotate  by 13
    - rotation is modulo so 'Z'+1='A'
  - vigenere cipher
    - the key is a string, turned into integers (index in the alphabet)
    - repeat the key to match the length of the cipher, rotate each character by its respective character in the repeated key
- cryptanalysis - analyzing a cryptosystem to decipher messages
- for kerchoff's principle (security of a system cannot rely on algorithmic secrecy) assume attackers know $K$, $E$, and $D$
- 3 types of attacks:
  - ciphertext only: attacker knows ciphertext, is trying to find plaintexts and maybe the key
  - known plaintext: attacker knows specific pairs of plaintext/ciphertext and is trying to find the key
  - chosen plaintext: can obtain ciphertexts for any plaintext, trying to find the key
- attacker will
  - challenge mathematical assumptions made by cipher designer
    - e.g. there is a quick way to solve a problem the creator thought was hard
  - leverage statistical assumptions about plaintext and ciphertext

# 10/29
- perfect secrecy: knowing the ciphertext does not decrease the uncertainty of the plaintext
- if vigenere ciphers are chosen at random, any plaintext is equally likely to correspond to any given ciphertext
## XOR cipher
recall XOR

| A | B | A XOR B = $A ⊕ B$ |
| - | - | ----------------- |
| 0 | 0 | 0                 |
| 0 | 1 | 1                 |
| 1 | 0 | 1                 |
| 1 | 1 | 0                 |
- XOR is commutative and associative
- swap a, b without using another variable or register (even though it's slower than doing that):
  - a = a^b
  - b = a^b
  - a = a^b

# 10/31
- OTP
  - perfectly secret
  - symmetric cryptosystem where
    - key is at least as long as the message
    - key is chosen at random
    - key is never used more than once
  - every time you send data, you need to send that much OTP as well
    - 4 gb of data + 4 gb of key every time
  - can we do it with a shorter key?
- a function that creates a pad from an existing key cannot be truly random, so we lose perfect secrecy
  - but this trade-off might be worth it
- computational secrecy
  - relaxes perfect secrecy with two concessions/conditions:
    - guarantee security against powerful adversaries with limited computational resources
    - probability of adversary's success is nonzero but small
  - i.e. it's ok to leak some data as long as the attacker has limited computational power
  - this makes brute force or random guess unlikely
- we can now use pseudorandomness
  - lets us generate a long pad from a short key
- our pseudorandom generator (PRG) is a function $G(s)$ that takes an input string of length $n$ and outputs a string of length $l(n)$ where
  - $\forall n, l(n) > n$
    - the output string is strictly longer than the input string
  - $|Pr[D(G(s)) = 1] - Pr(D(r)=1)| \leq negl(n)$
    - nobody with limited resources should be able to distinguish the generated output from a truly random string $r$ using distinguishing function $D$
    - hacker has to invent the distinguishing function
  - designing $G$ is tricky
- stream cypher
  - given PRG $G_l$ for strings of length $l$
  - $M$ is all bit strings of length $l$
  - $C = M$
  - $K$ is all bit strings of length $n$
  - $E$ is $G_l(k) \oplus m$ 
  - $D$ is $G_l(k) \oplus c$
- we must assume the attacker knows your PRG function
  - every message needs a new key
  - it can be a shorter key, so it's nicer but still inconvenient
- what if we only share the key once?
  - instead of generating a key from a secret value using a known function...
  - we should generate a key from an known value with a secret function
- block ciphers
  - use PRFs (pseudorandom functions) instead of PRGs
  - PRF $F(r,k)$ map $r,k$ to a bit string of the same length
  - for the set of all mapping functions, the outputs from our $F_k$ and some other $f$ should be indistinguishable
  - block cipher cryptosystem:
    - given: $F$ is our secret scrambling function/PRF, $r$ is just some random string
    - $M$ is all bit strings of length $l$
    - $C$ is all tuples where $r,s$ are bit strings of length $l$
    - $K$ is all bit strings of length $l$
    - $E$ is $E(m,r,k) = \langle r, F_k(r) \oplus m \rangle$ 
    - $D$ is $D(\langle r,s \rangle, k) = F_k(r) \oplus s$

# 11/3
- how to send an arbitrary-length message using block ciphers?
## block cipher modes
- electronic code book (ECB)
  - ***don't use it***
  - it doesn't use $r$, just scrambles the plaintext. can leak info and distributions.
- cipher block chaining (CBC)
  - XOR plaintext with previous ciphertext
  - selected PRF must be invertible
  - has a public initialization vector IV
  - if you reuse the IV, an attacker can brute force the first plaintext (chosen plaintext attack)
  - dependent on its own output which is unsafe and slow
- output feedback
  - now you can precompute the stream output of the PRG while encrypting
- counter (CTR)
  - can be parallelized: does not depend on its own output
  - IV is a counter
  - don't need to apply $F_k$ many times (unlike previous)
    - good because it can be computationally expensive
- Data Encryption Standard (DES)
  - how to scramble good:
    - confusion: hide original content (switch characters but not their position)
    - diffusion: spread original content (switch characters' position but not the character)
  - DES and most good ciphers use both
  - has scrambling function $\hat{f}$ and repeatedly uses it to scramble
    - does not need to be invertible because its usage can be inverted
  - expansion function does not need to be pseudorandom
  - given a 56-bit key, generates a 46-bit key
  - maps every 6 bits of input to 4 bit of output
  - 56-bit key was alright then, but it's way too short now
    - brute force is VERY possible
  - spawned two new attacks
    - differential analysis: chosen plaintext
      - NSA knew about this, and it influenced the design of the s-boxes
    - linear cryptanalysis: known plaintext
      - NSA didn't know about this
- we now use 3DES
  - it's just running DES 3 times
  - make the key effectively longer by running the encryption multiple times
  - 2 keys is susceptible to meet-in-the-middle attacks
  - 3 keys is secure but expensive
- Advanced Encryption Standard (AES)
  - 1997: NIST held a competition to find a new more secure algorithm to replace DES
  - multiple rounds of confusion
  - plaintext becomes a 4x4 byte array
  - since square matrices can be invertible, we just do invertible operations to it
  - has no theoretical weaknesses, can only fail in practice
  - side channel can break it because some implementations are too predictable
    - side channel attacks
    - machines will have its smaller functions as part of hardware to make it harder to attack

# 11/5
- symmetric key cryptosystems ≡ private-key cryptosystems
- issues
  - how do we get the key in the first place? 
    - needs a secure channel
  - key storage scaling
    - lots of recipients means lots of keys
  - open systems
    - what if there is no private channel for key sharing?
- problems that are hard to solve but easy to check are asymmetric
- a public key cryptosystem $\Pi =$ (Gen, Enc, Dec)
  - gen is the generator function that creates (pk,sk) (private key, secret key)
  - encryption function using pk (or sk)
  - decryption function using sk (or pk)
- discrete logarithm
  - $e = g^d \text{ mod } p$
  - where $p$ is a large prime number
  - solving for d is hard but computing e is easy
  - d is the private key, p is the public key
  - we can't just take $\text{log } e$ because it's $\text{mod } p$
  - the protocol is in the notes for lecture 26 and i don't feel like copying it
  - both parties end with a shared symmetric session key
  - does not protect against man-in-the-middle attacks because the public key is expensive to reverse-engineer

# 11/7
- diffie-hellman uses asymmetric calculations to find a symmetric key
## Rivest-Shamir-Adleman (RSA) 
- exponentiation cipher similar to discrete log except the hard part is finding the exponent, not the base
- based on the difficulty of 2 problems:
  - large integer factorization
    - no good proof of exactly how hard it is but we know it is
  - solving for ith root of some number mod n
    - i.e. finding $x$ in $a = x^i \text{ mod } n$
    - the mod jumbles the entire calculation
    - difficult to brute-force for very large n
- key generation: 
  - pick 2 large prime numbers $p,q$
  - compute $n=pq$
  - compute totient $\phi(n) = (p-1)(q-1)$
    - euler's totient is the amount of numbers less than $n$ that share no factors with $n$, including 1
  - pick an $e<n$ coprime to $\phi(n)$
  - pick a $d$ such that
    - $1=ed \text{ mod } \phi(n)$
    - use the Extended Euclid Algorithm
      - $ax+by=gcd(a,b)$
    - $e$ and $d$ have to be different or else you defeat the purpose of having an asymmetric system
  - public key: $(e,n)$
  - private key: d
- encryption: $c = m^e \text{ mod } n$
- decryption: $m = c^d \text{ mod } n$
- you can break messages into block and encrypt one at a time
- computing modulo exponentiation is fast
  - recall: $ab \text{ mod } n = (a \text{ mod } n)(b \text{ mod } n) \text{ mod } n$
  - $a^2 \text{ mod } n = (a \text{ mod } n) (a \text{ mod } n) \text{ mod } n$
- right-to-left binary method
- you must pad the input or plain RSA is susceptible to chosen plaintext attacks
- reusing exponents is also unsafe
- n must be hard to factor

# 11/10
## RSA Signatures
- key is now signature
- since it's symmetric, it is defined with 
  - $\text{Gen}(1^k)$
    -  generate public and private keys $pk, sk$
  - $\text{Sign}_{sk}(m) → \sigma$ 
    - create a signature from a message and private  key
  - $\text{Vrfy}_{pk}(m, \sigma) \rightarrow b \in {0,1}$
    - check if signature is valid
## RSA signature forgery
- forger wants their message $m$ signed
- they ask oracle to sign a different message
- forger constructs $m_1, m_2$ where $m= m_1m_2 \text{ mod } N$
- forger finds $\sigma_1, \sigma_2$ where $\sigma_k = m^d_k \text{ mod } N$ and constructs $\sigma = \sigma_1 \sigma_2 \text{ mod } N$
- given $\sigma_1, \sigma_2$, check if they are valid by `pow(sigma_1 * sigma_2, e, n)` $\equiv \sigma_1 \sigma_2^e \text{ mod } N =? m$
- we prevent this with hashing
## hashing
- for hashing function $h$:
  - given x in $h(x) = y$, y is easy to compute
  - given y in $h(x) = y$, x is infeasible to calculate
  - it is infeasible to find $x, x' | (x \neq x') \land h(x) = h(x')$
    - it should be infeasible to find *collisions*
- add to rsa:
  - H is hard to invert
  - H cannot have multiplicative relations
    - hard to find $m_1, m_2$ where $H(m) = H(m_1)H(m_2) \text{ mod } N$
  - H must be collision resistant
    - hard to find $m_1, m_2$ where $H(m_1) = H(m_2)$

# 11/12
## hashing
- hash collision; two inputs give the same output
  - should be infeasible to find any two inputs that map to the same output
- given Gen and H:
  - $Gen(1^n) \rightarrow s$; Gen generates a seed
  - $H^s: {0,1}^* \mapsto {0,1}^{l(n)}$ takes a seed $s$ and an input $x \in {0,1}^*$ and outputs $H^s(x) \in {0,1}^{l(n)}$
  - $H^s(x)$ takes a longer input and compresses it to a shorter length
  - $H^s(x)$ is the digest which is the checksum
- hash functions can be keyed or unkeyed
  - the one above is unkeyed
  - key is usually secret
## collision resistance
- why collision-resistant and not collision-free?
- our input space is larger than our output space: pigeonhole principle
- birthday paradox:
  - for n people with d days in a year, what are the chances 2 people share a birthday? $\frac{n^2}{2d}$
  - for a 50% possibility, you only need 23 people
  - interesting, since any given birthday is 1/365
  - because we consider *every possible pair* of people which grows very fast
  - $P(shared\ birthday) = 1 - P(no\ shared)$
  - $P (no\ shared) = (365/365)(364/365)(363/365) \cdots = (d/d)(d-1/d)(d-2/d-1)\cdots (\frac{d-(n-1)}{d}) = (1- \frac{1}{d})(1-\frac{2}{d}) \cdots (1 -\frac{n-1}{d})$
  - recall $e^x \approx 1+x$
  - $= e^{-\frac{1}{d}}e^{-\frac{2}{d}}\cdots e^{-\frac{1}{d}(1+2+\cdots+n-1)}$
  - recall $S_n = \frac{1}{2}n(n+1) ⇒ S_{n-1} = \frac{1}{2}n(n-1)$
  - $= e^{-\frac{1}{2d}n(n-1)} \Rightarrow 1 - \frac{n(n-1)}{2d}$
  - $\Rightarrow \frac{n(n-1)}{2d} \sim \frac{n^2}{2d}$
- if the output digest is 256 bits, how many inputs do we need for a 50% chance of collision?
  - $.5=\frac{x^2}{2(2^{256})} \implies x = \sqrt{2^{256}}= 2^{128}$
- security bits: always half the number of state bits
- carefully constructed inputs can find meaningful collisions
  - you only need two carefully-selected people for a collision
- deprecated hash functions:
  - MD5
    - weaknesses in algorithm, collisions found in under a minute
    - 64 security bits
  - SHA-1
    - known weaknesses
    - 80 security bits
  - shattered.io
- sha-2 has no known collisions
  - family based on block ciphers with long blck lengths and fixed 512-bit keys
- sha-3 also has no known collisions
  - look completely different to sha-2
  - different structure called sponge construction
  - can be implemented in hardware and be generated faster
  - it can be targeted in different ways to sha-2 but no collisions found yet
### message authentication codes (MACs)
- looks like RSA but with Mac instead of Sign
- uniform keygen function Gen
- Mac creates a tag from a message and a key'
- Vrfy checks if the tag is valid against the key
- a MAC should be resistant to forgery
  - you should not be able to generate a tag for a message without an oracle
- macs can be constructured similarly to block ciphers
  - fixed-length mac is just applying a PRG on a string, gives an output the same length
- to handle arbitrary length input, we implement Domain Extension (not expansion)
  - split the message into blocks
  - prepend some random string, the entire message's length, the index of this block, and the content of the block
  - valid iff that information matches the blocks given
- CBC-MAC
  - for fixed-length messages
  - for arbitrary-length messages, we start with the length of the message
    - or we could just use another key

# 11/14
- CBC-MAC domain extension
  - lets you have variable length messages
  - prepend message length
  - use an additional key
    - extra effort
## Hash and MAC
- hash the message to a fixed-length string then use fixed-length MAC on that
- probably quicker and more efficient than en-/deciphering a block cipher
- key is used for both hash and mac fns
- process
  - feed message into hash fn
    - hash fn H must be collision-resistant
  - feed the digest into fixed-length MAC
    - fixed-length MAC algorithm must be secure
- mac tags are a bit like hash digests but with a key
  - arbitrary length input, fixed-length output
  - require a secret key to avoid forgery
- can we construct a keyed hash fn from a keyless one?
## HMAC
- algorithm for creating a keyed fn from a keyless fn
- depends on the internals of the hash fn
  - makes SHA-2 worse, other better
- requires at least weak collision resistance of the hash function
### HMAC on SHA-256
  - custom python:
  ```py
  from Crypto.Util.strxor import strxor
  def hmac_sha256(k:bytes, msg:bytes):
      b = SHA256.block_size # = 64
      ipad = b'\x36'*b
      opad = b'\x5c'*b
      if len(k) > b:
          k = SHA256.new(k).digest()
      if len(k) < b:
          k = k.ljust(b, b'\0')
      k_i = strxor(k, ipad)
      k_o = strxor(k, opad)
      m_i = k_i + msg
      m_o = k_o + SHA256.new(m_i).digest()
      return SHA256.new(m_o).hexdigest()

  >>> hmac_sha256(b'secret', b'helloworld')
  '7a7c2bf41973489be3b318ad2f16c75fc875c340deecb12a3f79b28bb7135c97'
  ```
  - or, alternatively, pycryptodome's implementation:
  ```py
  >>> from Crypto.Hash import HMAC
  >>> from Crypto.Hash import SHA256
  >>> HMAC.new(b'secret', b'helloworld', SHA256).hexdigest()
  '7a7c2bf41973489be3b318ad2f16c75fc875c340deecb12a3f79b28bb7135c97'
  ```
### HMAC on MD5:
- custom python:
  ```py
  from Crypto.Util.strxor import strxor
  from Crypto.Hash import HMAC
  from Crypto.Hash import MD5
  def hmac_MD5(k:bytes, msg:bytes):
      b = MD5.block_size # = 64
      ipad = b'\x36'*b
      opad = b'\x5c'*b
      if len(k) > b:
          k = MD5.new(k).digest()
      if len(k) < b:
          k = k.ljust(b, b'\0')
      k_i = strxor(k, ipad)
      k_o = strxor(k, opad)
      m_i = k_i + msg
      m_o = k_o + MD5.new(m_i).digest()
      return MD5.new(m_o).hexdigest()

  hmac_MD5(b'supersecret', b'definitelynotfake')
  'c1b37f6cc5c0d911218150476327d707'
  ```
- built-in:
  ```py
  >>> from Crypto.Hash import HMAC
  >>> from Crypto.Hash import MD5
  >>> HMAC.new(b'supersecret', b'definitelynotfake', MD5).hexdigest()
  'c1b37f6cc5c0d911218150476327d707'
  ```

## public key infrastructure
- to make sure that $k_b$ is bob's key, a trusted authority must vouch for him
  - alice has her friend cathy's key
  - cathy can make a certificate (signature) that bob's key is $k_b$
    - $cer_{C\rightarrow B} := Sign_{sk_c}(pk_b || \text{"Bob's Identity"})$
    - $\equiv Cathy \langle \langle Bob \rangle \rangle$
  - **ca**thy is the certificate authority who issues certificates
  - bob asks cathy to create a certificate for him
  - she shares the certificate to alice
  - alice knows she can safely send bob her key
- what if alice and bob don't both know cathy?
  - alice knows cathy, and bob knows dan
  - all we need is $Dan \langle \langle Alice \rangle \rangle$ and $Cathy \langle \langle Bob \rangle \rangle$
- what if: bob knows cathy, cathy knows dan. dan doesn't know bob.
  - Dan gets $Cathy<<Dan>>$, sends it to bob
  - now bob can trust dan
  - alice gets $Dan<<Alice>>$, sends it to bob
  - bob can now trust alice as well
- called a certificate signature chain
- two CAs vouching for each other is cross-certifying


# 11/17
- open systems interconnection (OSI) model
  - the application making a request doesn't need to know stuff the api is doing to the data, so we can abstract it away from it
- internet protocol
  - inner envelope has the final address and contains the data
  - each server checks if they are the final destination, if not send it on
  - fewer layers of abstraction
  - two versions, 4 and 6
    - 4 is older, used on LAN, 32 bits
    - 6 is for public internet, 128 bits; larger address space
    - they're similar and v4 is easier so we'll learn that
- important protocols
  - internet protocol
  - transmission control protocol
- ihl = header length, goes until the end of options
- total length: full packet size, includes all data
- less subnet mask = more devices on network
- addressing methods
  - unicast: one receiving node
  - broadcast: packet sent to everybody
  - multicast: broadcast only to a subset of nodes
  - anycast: router picks one receiver at random
- user datagram protocol (UDP)
  - connectionless
    - no synchronization
    - no correspondence
  - only checks for data integrity
    - no guarantee of delivery, order, or duplication
    - user/application has to figure that stuff out
- transmission control protocol (TCP)
  - 3 steps
    - client sends SYN to server with random sequence number A
    - server replies SYN+ACK with ACK = A+1 and random sequence number B
    - client sends back ACK = B+1

# 11/19
## packet sniffing
- a packet sniffer = network analyzer = protocol analyzer = packet analyzer
- theoretically anyone with an antenna can extract/infer sensitive info from packets
  - especially if the packets are unencrypted
- use `tshark` to only look at packets from `10.0.0.1` on port `31337` and write the details to `traffic.pcap`:
  - `tshark -f "host 10.0.0.1 and tcp port 31337" -w traffic.pcap`
- read just bytes with ascii translation from that pcap file:
  - `tshark -r traffic.pcap -x`
- get details about packets in that pcap file (but not the actual data):
  - `tshark -r traffic.pcap -V`
## packet encryption
- link encryption: you don't trust the physical channel
  - encryption/decryption happens between one node and its immediate neighbor, at link level
  - stops eavesdropping on the physical channel
- end-to-end encryption: you don't trust the servers
  - you need to encrypt at a higher level
  - usually happens at application level
  - any/everything above the internet layer should be encrypted
## TLS 
- standard protocol for secure E2E encryption
- TLS protocol:
  - TCP handshake
  - client gives its highest TLS version, a random number, and cipher suites
  - server returns its TLS version, a random number, and its chosen cipher suite
    - also its CA-signed public key and diffie-hellman info
  - client sends public key, lets server know the next message will be encrypted, and an encrypted summary of the communication

# hw 5 notes
## 1 (cbcmac)
> CONSTRUCTION 4.11
> Let F be a pseudorandom function, and fix a length function $l > 0$. The basic CBC-MAC construction is as follows:
> 
> - Mac: on input a key $k \in \{0, 1\}^n$ and a message m of length $l(n) * n$, do the following (we set l = l(n) in what follows):
>   1. Parse m as $m = m_1, . . . , m_l$ where each $m_i$ is of length n.
>   2. Set $t_0 := 0^n$. Then, for i = 1 to l: Set $t_i := F_k (t_{i−1} \oplus m_i)$.
>   - Output $t_l$ as the tag.
> - Vrfy: on input a key $k \in {0, 1}^n$, a message m, and a tag t, do: If m is not of length $l(n) * n$ then output 0. Otherwise, output 1 if and only if $t = Mac_k (m)$.

- for arbitrary-length messages, $m_1$ should be the length of the message, the rest are blocks of the message.

## 2 (rsa)
from wikibooks
```py
def xgcd(a: int, b: int) -> Tuple[int, int, int]:
    """return (g, x, y) such that a*x + b*y = g = gcd(a, b)"""
    x0, x1, y0, y1 = 0, 1, 1, 0
    while a != 0:
        (q, a), b = divmod(b, a), a
        y0, y1 = y1, y0 - q * y1
        x0, x1 = x1, x0 - q * x1
    return b, x0, y0

def modinv(base: int, mod: int) -> int:
    """return x such that (x * base) % mod == 1"""
    g, x, _ = egcd(base, mod)
    if g != 1:
        raise Exception('gcd(base, mod) != 1')
    return x % mod
```

# 12/1
- the Internet is the protocol, the Web is still that use the internet
- web: servers, browsers, applications
## URL
1. scheme: data retrieval protocol
   1. http, https, ftp, etc
2. domain: specific server to contact
3. port (optional): specifies server application
   1. usually: http goes to 80, https goes to 443
   2. those defaults assumed unless specified otherwise
4. path: specify file or service to fetch
   1. if not a file, it will craft a reponse based on the input
5. query (optional): extra arguments for server
6. anchor (optional): extra arguments for browser

## URL escaping
- aka url encoding
- `%nn` with ascii value
- e.g.
```py
>>> from urllib.parse import quote
>>> quote("#!/hello!", safe='')
'%23%21%2Fhello%21'
```

## HTTP message format
- http request has
  - header: ascii text, `\r\n`-terminated
    - start line: differentiates request/response
      - `<method> <path/url> <version>`
    - fields: key-value pairs
    - empty line: marks end of header
  - body: optional data in any format specified by `Content-Type` header
- request methods
  - GET: request for resource
    - should not affect server state
    - e.g. get page source
  - POST: request to process resource
    - should affect server state
    - e.g. post on a forum
- http response has
  - header:
    - start line: `<method> <version> <status code/phrase>`
    - fields: key-value pairs
    - empty line: marks end of header
  - body: optional data in any format specified by `Content-Type` header
## curl
- `curl --help`
- `curl -v <url>` to read important info
- `curl -o <url>` save info
- `curl -d <url>` is needed to POST

## websites & flask
- websites are web server applications
- flask is a framework for writing web app programs
- [flask docs](https://flask.palletsprojects.com/en/stable/)
- binds functions to pathnames
- can accept different types of requests and act accordingly
- local server can conveniently access files it shouldn't be able to, e.g. `/flag`

## cookie
- key-value pair
- holds stateful information
- used for
  - authentication
  - tracking activity
  - caching user input
- any cookie can be sent to any website
- set a cookie in a response with `Set-Cookie` header
- `curl -b` sends a cookie
- `-c` saves received cookies


# 12/3
- what does the browser receive?
  - html css javascript
  - the web server puts them in the HTTP responses and the browser renders it
- javascript 
  - runs on the browser, not the server
  - all browsers support javascript
  - fast from just-in-time compilation
  - a bad vulnerability could lead to shellcode injection
  - heavy sandboxing/auditing done to prevent and mitigate vulnerabilities
    - making sure JS cannot access your files, other tabs, etc
- attackers can also exploit http requests themselves
- injection attack: attacker input causes malicious behavior
- command injection: attacker input changes a bash command the server runs
- SQL syntax
  - `SELECT <cols> FROM <table> WHERE <conditions>`
  - `SELECT` gets columns
  - `WHERE` to specify which rows we want 
  - commands separated by semicolons
  - comments start with `--`
- you can abuse the `WHERE` condition
  - `SELECT * FROM users WHERE type="stanadard" OR 1=1`
    - make the `WHERE` always be true to give the user something they shouldn't be allowed to see
- SQL injection modifies the server's query to cause data leakage or corruption
  - happends due to incorrect input sanitation
- blind sql injection happens when the attackers doesn't know the outcome of their attack
  - difficult but possible
- input sanitation is difficult manually but now most SQL versions have prepared statements
  - kinda like format strings
  - they treat it like data instead of possibly a command

# 12/5
- previous attacks were exploiting the vulnerable server
- these attacks exploit a *client* through a vulnerable server
## same-origin policy (SOP)
- http requests made by JS on a page must be to URLs with the same origin
- the origin is the URL scheme, domain and port
  - e.g. `http://www.example.com:80/` = `(http, www.example.com, 80)`
- prevents javascript from swwing the response so a harmful website can't interact with your other tabs
  - note it doesn't stop the *request*, it just doesn't let the harmful website see it
- `img`, `video`, `iframe` do not obey the SOP
  - ok bc javascript can't see the actual data or interact with it
- websites can agree to limited sharing via cross-origin resource sharing (CORS)
## cross-site scripting attack (XSS)
- injecting malicious JS intoa  vulnerable website
### stored XSS
- malicious JS is on the vulnerable server
- already has the same source as the website so no SOP problem
- attacker injects evil code to the server
  - e.g. code sends cookies, form input, etc to attacker's website
### reflected xss
- attacker makes the victim put evil JS in the request
- e.g. click a link that includes an evil request
  - you didn't form the request on purpose but now you're making it
- attacker never actually needs to send a request, avoiding SOP
## XSS defenses
- sanitize your html
  - use trusted libraries instead of doing it yourself
- or try a templating engine
- content secuity policy
  - disallow inline scripts
  - disallow csripts from untrusted domains
  - disallow iframe/image/video tags
## cross-site request forgery (CSRF/XSRF)
- attacker forced user to do something malicious with their good cookies
- GET request:
  - make them click a link
  - put html on a website the victim visits
    - put evil request in the `img src` tag
    - request is made anyways, even if browser doesn't get to see response
- POST request:
  - redirect to attacker's website with automatically submitted form
  - when you can insert JS
    - make a POST in a malicious advertisement
    - again: SOP doesn't stop you from making the request
- defenses
  - CSRF tokens: server only accepts requests with some secret value, assigned per-user
  - samesite cookie attribute: cookie attribute that is only included when sent from the same domain

# 12/8
- XSS - client runs attacker-controlled javascript
- CSRF - application cannot determine if a request was intentionally sent
- they are not mutually exclusive
- taint tracking - send special data and track its path through the program

