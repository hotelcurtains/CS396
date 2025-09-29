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
    - moral statemnts convery information about the speaker of a moral judgement
    - subjectivist
      - private subjectivism: moral statements express the psychologica state of the speaker: 
        - x is right = i like x
      - cultural relativism: moral statements express cultural sentiments
    - objectivist: moral statements are staing facts about the acys of moralty themselves or the objects said to have value
      - ethical naturalism: moral properties can be reduces to or identified with natural properties
      - ethical nonnaturalism: moral properties are junique and irreducible
        - x is right = x has an intrinsic property of mroal rightness


# 9/15
- subjects and objects have a security clearence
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
  - four princliples:
  - be paranoid
    - never assume anything will Just Work
    - other code will break and your code will have problems
    - make it easy to detect and report these problems
  - assume stupidity
    - the users will not read the docs, you will mess up the programming, ...
    - good error messages make your life and interacting with users who have problems easier
    - error codes shoud have good explainations somewhere 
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
  - stack canaries: if buffer overflows, the canary dies (known value at known location is overwritten), then the program will crash before it can be exploted
    - canary is pseudorandom, set in function prologue and checked in epilogue
    - last byte is null, which protects dumping from a `printf()` with too many specifiers (a `%s` reaching `\0` ends printing)
    - LSB of canary is usually null
  - pointer authentication: generalize canary idea to ALL pointers
    - we don't need ALL of the address space on a 64-bit system, so we cna use those top few bits for canaries
    - this canary is a Pointer Authenticaion Code
    - now the hacker needs to guess that PAC to move to their own addresses
      - if they don't have it and they try to jump to an unauthenticated (or incorrectly authenticated) address, the program will crash
    - less common because it requires hardware support, becoming more common as it gets more support
