# CIA Triad
1. confidentiality: can untrusted people see my resources?
   1. confidentiality policy: which subjects can access which objects; military security policy
2. integrity: can untrusted people alter my resources?
   1. how often can data be altered and by whom?; commercial security policy
3. availability: can i still use my resources?
   1. what service must be provided and at what quality?
Security: "does the system maintain the confidentiality, integrity, and availability of its resources for those who are authorized to access them?"

# Protection States
the system can be in many protection states. secure states are ones that uphold the rules we've set up.
- $P$ = all states
- $Q$ = secure states; $Q \subseteq P$
- $X$ = current state 
- $X \in Q \Rightarrow$ system is secure
- $X \in (P - Q) \Rightarrow$ system is not secure


# Access Control Matrix


# Protection State Transitions
basic security theorem: f every state transition preserves SSC, *-property, and ds-property then it can never reach an invalid state.
- simple security property: $S$ can read $O \Rightarrow S \text{ dom } O$; no reads up
- star-property*: $S$ can write $O \Rightarrow O \text{ dom } S$; no writes down
- discresionary security property: $s$ can right $r$ over $o \Rightarrow r \in A[s,o]$; keep the access control matrix updated


6 primitive commands (given some right $r$ and access control matrix $A$):

- create subject $s$
- create object $o$
- enter $r$ into $A[s,o]$
- delete $r$ from $A[s,o]$
- destroy subject $s$
- destroy object $o$

example program:
```
command grant_read_file(p, f, q)
    if own in A[p, f]
    then
        enter r into A[q, f]
end
```

# Lattice Security Policies
- levels and categories as a tuple $(L,C)$ can form a lattice under the "dominates" relationship
- $(L_a, C_a) \text{ dominates } (L_B, C_B) \Leftrightarrow L_A \geq L_B \land C_A \supseteq C_B$
- bell-labadula (confidentiality)
  - no reads up, no writes down
  - writes up allowed, reads down allowed
- biba (integrity)
  - no writes up, no reads down
  - writing down allowed, reading up allowed
- both obey discressionary access control (DAC)
  - just because you haev the rights doesn't mean you can actually get the thing
  - if the policy allows it but the owner has disabled something (eg disallowed you from accessing a file) that takes precedent

# Program Vulnerability Classes
- Improper protection domain initialization and enforcement
  - Improper choice of initial protection domain
    - e.g. leaving files world-writeable
  - Improper isolation of implementation detail
    - bypassing abstraction without letting the handler know
  - Improper change
    - changing a file while a program is running
  - Improper naming
    - e.g. giving two files the same name
  - Improper deallocation or deletion
    - use-after-free, not clearing memory before reallocating, forgetting `free()`
- improper validation
  - not sanitizing inputs
- Improper synchronization
  - Improper indivisibility
    - e.g. not making signal checkign atomic
  - Improper sequencing
    - letting a user change a file while you're reading it, combining `fread` and `read`
- Improper choice of operand or operation
  - calling the wrong function or with bad arguments


# Robust Programming
a programming style that emphasizes prevention of abnormal termination or unexpected actions
- robust programming: handling every edge case inherently
  - four principles:
  - be paranoid
    - never assume anything will Just Work
    - other code will break and your code will have problems
    - make it easy to detect and report these problems
  - assume stupidity
    - the users will not read the docs, you will mess up the programming, ...
    - good error messages make your life and interacting with users who have problems easier
    - error codes shoud have good explanations somewhere 
  - avoid dangerous implements
    - "dangerous implement" = anything your routines expect to remain consistent across calls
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

# Memory Vulnerabilities
- buffer overflow
  - overwrite return address, shellcode
- format string vulns
  - leaks arbitrary program info, ambiguous danger
- integer conversion vulns
  - write far past buffer and overwrite return address, shellcode
- off-by-one vulns
  - write one past buffer into return address, shellcode
- use-after-free & double free vulns
  - undefined behavior

# Memory Safety Features + Subversion
- make the input part of the stack nonexecutable
  - we can mess with returns to piecewise execute code that exists in executable sections: return-oriented programming 
- stack canaries: of sip/sfp are overwritten, so is the stack canary. pushed in fn prologue, checked in epilogue when the program notices it segfaults.
  - can be guessed by attacker or leaked by `printf`
  - only stops stack-based overflows
  - only protects SFP, RIP
  - can be ignored if user can write nonconsecutively
- you can add canaries to ALL pointers to make sure nothing the program uses ever gets overwritten
- ASLR shuffles memory regions and stops attackers from using the same code every time
  - new memory address can be guessed
- don't use C
- test and audit thoroughly
- use static analysis tools (clang, ikos, codechecker, angr/klee)
- or dynamic analysis tools (valgrind, fuzz testing)

# System Design Principles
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


# ACLs and C-Lists
c-lists vs ACLs:
- c-lists: given a subject, what objects can it access?
- ACLs: given an object, what subjects can access it
- 
## ACL:
![alt text](image.png)
- unix uses ACLs but sorts all users into owner, group, and others. this loses some granularity but saves time and space in storign permissions. 
- default perms are none.

Extended ACL:
1. If subject is owner, use owner entry
2. If subject has a named user entry, use that entry masked by the mask entry
3. If subject is in group owner, use group owner entry masked by mask entry
4. If subject in 1+ named groups, use union of all named group entries masked by mask entry
5. Use other entry

## C-Lists
![alt text](image-1.png)
capabilities are like an access token; think C file descriptors.
implementation: we need to stop the subject from altering or forging capabilities
to do so we can use
- tagged architectures (hardware)
- memory page/segment protection (hardware)
  - put access permissions on actual memory pages
  - store capabilities in a read-only memory segment
- cryptography
  - encrypt or hash the capability table

# Basic Authentication
proving that a subject is the user the machine is assuming. i.e., bind an identity to an external entity.

external entity needs to provide information ot confirm its identity
- something only the entity knows (password, SSN, ...)
- something they have (passport, badge, keys, ...)
- something the entity is (fingerprint, face id, ...)

anderson's formula (probability of brute forcing a password): $P \geq \frac{TG}{N}$
- p = grobability of guessing
- T = time to guess
- G = guessed per unit time
- N = number of possible passwords 
  - simple example: size of allowed character set raised to max length allowed

# Race Conditions
when system/program's behavior is dependent on unpredictable sequence or timing of events. fixed by a shared log file.
- Read-Modify-Update
  - value is changed to an unknown value in between when its value is checked and updated, causing unwanted behavior. that shared value needs to be a pointer.
- Time-of-Check Time-of-Use
  - two concurrent functions have an if block. they both check the condition. if they ran atomically, the first would happen and make the second one not run. however, they both conditionals are run and both of their contents are run and cause unwanted behavior. part of the conditional must be a pointer.

# Malware Classes
- Trojans: program withan overt purpose and a covert purpose
  - rootkit: trojan/s that change the system to avoid detection
  - Propagating/Replicating Trojans: trojan that creates a copy of itself
- Viruses: program that inserts itself into one ormore files *and* performs an action.
- Worms: program that copies itselfautonomously from one computer to another
- Bots/Botnets: carries out action incoordination with other bots
- Rabbits/Bacteria: programs that exhaust system resources (DoS)
- Logic Bombs: perform malicious action when aparticular condition is met.
- Adware: gathers information for marketingpurposes and/or displays advertisements
- Spyware: covert trojan that records information about computerusage and transmits it to a third party
- Ransomware: causes DoS until a ransom is paid
- Phishing: impersonating a legitimate entity to steal sensitive information

# Confinement + Sandboxing
Confinement Problem: the problem of preventing a server from leaking information that the user of the service considers confidential

two methods of isolation:
- controlled environment
  - VMs
    - type-1 hypervisor: hardware
      - wsl2, xen, vmware ESXi
    - type-2 hypervisor: software
      - virtualbox
  - containers
    - docker
    - does not virtualize hardware (thus not VMs)
    - containers share a kernel, but are otherwise their own operating system
  - sandboxes
    - kernel-level
    - actions are resticted by security policy
    - bad: chroot (absolute paths get around it)
    - good: seccomp (syscall filtering)
- process modification
  - modify the process's execution directly
  - uncommon

# Covert + Side Channels
- covert channels use resources as means of communication between cooperating programs.
- a channel can only be covert if they both know about the communication, otherwise it's a side channel
- necessary conditions:
  - tx and rx have access to a shared object
  - tx can modify the shared object
  - rx can reference the shared object
  - access to the object must be sequenced
- in cache invalidation, rx can check how long it takes to read memory to see if its cache has been invalidated by tx or not (longer access time = cache overwritten).
- active side channel causes a disruption (e.g. filling the cache)
- passive side channel exclusively observes tx

# C
x86_64 calling convention:
| syscall # | return | arg0 | arg1 | arg2 | arg3 | arg4 | arg5 |
| --------- | ------ | ---- | ---- | ---- | ---- | ---- | ---- |
| rax       | rax    | rdi  | rsi  | rdx  | r10  | r8   | r9   |
if there are more arguments, they go on the stack in order

addresses are 8 bytes

gets(3)
```
SYNOPSIS
       #include <stdio.h>

       [[deprecated]] char *gets(char *s);

DESCRIPTION
       Never use this function.

       gets()  reads  a  line  from  stdin into the buffer pointed to by s until either a terminating newline or EOF, which it replaces with a null byte ('\0').  No check for buffer overrun is performed (see BUGS below).

RETURN VALUE
       gets() returns s on success, and NULL on error or when end of file occurs while no characters have been read. However, given the lack of buffer overrun checking, there can be no guarantees that the function will even return.
```

```
SYNOPSIS
       #include <stdio.h>

       int fgetc(FILE *stream);
       int getc(FILE *stream);
       int getchar(void);

       char *fgets(char s[restrict .size], int size, FILE *restrict stream);

DESCRIPTION
       fgetc() reads the next character from stream and returns it as an unsigned char cast to an int, or EOF on end of file or error.

       getc() is equivalent to fgetc() except that it may be implemented as a macro which evaluates stream more than once.

       getchar() is equivalent to getc(stdin).

       fgets() reads in at most one less than size characters from stream and stores them into the buffer pointed to by s.  Reading stops after an EOF or a newline.  If a newline is read,
       it is stored into the buffer.  A terminating null byte ('\0') is stored after the last character in the buffer.

       Calls to the functions described here can be mixed with each other and with calls to other input functions from the stdio library for the same input stream.

RETURN VALUE
       fgetc(), getc(), and getchar() return the character read as an unsigned char cast to an int or EOF on end of file or error.

       fgets() returns s on success, and NULL on error or when end of file occurs while no characters have been read.

       ungetc() returns c on success, or EOF on error.
```

```
SYNOPSIS
       #include <unistd.h>

       ssize_t read(int fd, void buf[.count], size_t count);

DESCRIPTION
       read() attempts to read up to count bytes from file descriptor fd into the buffer starting at buf.

       On files that support seeking, the read operation commences at the file offset, and the file offset is incremented by the number of bytes read.  If the file offset is at or past the
       end of file, no bytes are read, and read() returns zero.

       If count is zero, read() may detect the errors described below.  In the absence of any errors, or if read() does not check for errors, a read() with a count of 0 returns zero and
       has no other effects.

       According to POSIX.1, if count is greater than SSIZE_MAX, the result is implementation-defined; see NOTES for the upper limit on Linux.

RETURN VALUE
       On success, the number of bytes read is returned (zero indicates end of file), and the file position is advanced by this number.  It is not an error if this number is smaller than
       the number of bytes requested; this may happen for example because fewer bytes are actually available right now (maybe because we were close to end-of-file, or because we are
       reading from a pipe, or from a terminal), or because read() was interrupted by a signal.  See also NOTES.

       On error, -1 is returned, and errno is set to indicate the error.  In this case, it is left unspecified whether the file position (if any) changes.
```

```
SYNOPSIS
       #include <stdio.h>

       size_t fread(void ptr[restrict .size * .nmemb],
                    size_t size, size_t nmemb,
                    FILE *restrict stream);
       size_t fwrite(const void ptr[restrict .size * .nmemb],
                    size_t size, size_t nmemb,
                    FILE *restrict stream);

DESCRIPTION
       The function fread() reads nmemb items of data, each size bytes long, from the stream pointed to by stream, storing them at the location given by ptr.

       The function fwrite() writes nmemb items of data, each size bytes long, to the stream pointed to by stream, obtaining them from the location given by ptr.

       For nonlocking counterparts, see unlocked_stdio(3).

RETURN VALUE
       On success, fread() and fwrite() return the number of items read or written.  This number equals the number of bytes transferred only when size is 1.  If an error occurs, or the end
       of the file is reached, the return value is a short item count (or zero).

       The file position indicator for the stream is advanced by the number of bytes successfully read or written.

       fread() does not distinguish between end-of-file and error, and callers must use feof(3) and ferror(3) to determine which occurred.
```
 
```
int printf(const char *restrict format, ...);

The functions in the printf() family produce output according to a format as described below. The functions printf() and vprintf() write output to stdout, the standard output stream...

Code such as printf(foo); often indicates a bug, since foo may contain a % character.  If foo comes from untrusted user input, it may contain %n, causing the printf() call to write to memory and creating a security hole.
```

```
SYNOPSIS
       #include <string.h>

       void *memcpy(void dest[restrict .n], const void src[restrict .n],
                    size_t n);

DESCRIPTION
       The memcpy() function copies n bytes from memory area src to memory area dest.  The memory areas must not overlap.  Use memmove(3) if the memory areas do overlap.

RETURN VALUE
       The memcpy() function returns a pointer to dest.
```

```
SYNOPSIS
       #include <string.h>

       char *stpcpy(char *restrict dst, const char *restrict src);
       char *strcpy(char *restrict dst, const char *restrict src);

DESCRIPTION
       stpcpy()
       strcpy()
              These functions copy the string pointed to by src, into a string at the buffer pointed to by dst.  The programmer is responsible for allocating a destination buffer large
              enough, that is, strlen(src) + 1.  For the difference between the two functions, see RETURN VALUE.
RETURN VALUE
       stpcpy()
              This function returns a pointer to the terminating null byte of the copied string.

       strcpy()
       strcat()
              These functions return dst.

CAVEATS
       The strings src and dst may not overlap.

       If the destination buffer is not large enough, the behavior is undefined.  See _FORTIFY_SOURCE in feature_test_macros(7).
```

```
SYNOPSIS
       #include <string.h>

       char *strncpy(char dst[restrict .dsize], const char *restrict src,
                     size_t dsize);

DESCRIPTION
       These functions copy non-null bytes from the string pointed to by src into the array pointed to by dst.  If the source has too few non-null bytes to fill the destination, the
       functions pad the destination with trailing null bytes.  If the destination buffer, limited by its size, isn't large enough to hold the copy, the resulting character sequence is
       truncated.  For the difference between the two functions, see RETURN VALUE.
CAVEATS
       The name of these functions is confusing.  These functions produce a null-padded character sequence, not a string (see string_copying(7)).  For example:

           strncpy(buf, "1", 5);       // { '1',   0,   0,   0,   0 }
           strncpy(buf, "1234", 5);    // { '1', '2', '3', '4',   0 }
           strncpy(buf, "12345", 5);   // { '1', '2', '3', '4', '5' }
           strncpy(buf, "123456", 5);  // { '1', '2', '3', '4', '5' }

       It's impossible to distinguish truncation by the result of the call, from a character sequence that just fits the destination buffer; truncation should be detected by comparing the
       length of the input string with the size of the destination buffer.

       If you're going to use this function in chained calls, it would be useful to develop a similar function that accepts a pointer to the end (one after the last element) of the
       destination buffer instead of its size.
```

```
SYNOPSIS
       #include <string.h>

       size_t strlen(const char *s);

DESCRIPTION
       The strlen() function calculates the length of the string pointed to by s, excluding the terminating null byte ('\0').

RETURN VALUE
       The strlen() function returns the number of bytes in the string pointed to by s.
```

```
SYNOPSIS
       #include <string.h>

       int strcmp(const char *s1, const char *s2);
       int strncmp(const char s1[.n], const char s2[.n], size_t n);

DESCRIPTION
       The strcmp() function compares the two strings s1 and s2.  The locale is not taken into account (for a locale-aware comparison, see strcoll(3)).  The comparison is done using unsigned characters.

       strcmp() returns an integer indicating the result of the comparison, as follows:

       •  0, if the s1 and s2 are equal;

       •  a negative value if s1 is less than s2;

       •  a positive value if s1 is greater than s2.

       The strncmp() function is similar, except it compares only the first (at most) n bytes of s1 and s2.

RETURN VALUE
       The strcmp() and strncmp() functions return an integer less than, equal to, or greater than zero if s1 (or the first n bytes thereof) is found, respectively, to be less than, to
       match, or be greater than s2.
```

sizeof(`type`):
- Returns the size, in bytes, of the given `type`
- sizeof cannot be used with function types or incomplete types (including void)
- sizeof(`struct`) or sizeof(`union`) give the size of `struct` or `union` including padding. i.e., sizeof(`T`) returns the size of an element of a `T[]` array.

# Stack Diagram:
```c
void foo(void) {
  char foobuf[256];
  // stack shown here
  fgets(foobuf, 257, stdin);
}

void bar(void) {
  foo();
}

void main(void) {
  char * buf = (char *) malloc(128);
  fgets(buf, 128, stdin);
  printf("%p", buf);
  bar();
 }
```
Stack right before `fgets` is called:
| **Stack**     |
| ------------- |
| RIP of `main` |
| SFP of `main` |
| `buf`         |
| RIP of `bar`  |
| SFP of `bar`  |
| RIP of `foo`  |
| SFP of `foo`  |
| `foobuf`      |