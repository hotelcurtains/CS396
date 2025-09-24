---
documentclass: article
papersize: letter
geometry:
- margin=24mm
fontfamily: fouriernc
fontsize: 11pt


title: CS 396 Homework 1
author: Daniel Detore, Section D/LH
date: September 24, 2025
---
<!-- 
exported via:
pandoc src/solutions.md -o solutions.pdf -s 
-->

# Problem 1

## 2.1
Most clearly, Equifax's response failed part of point 1: "Do our actions reflect consistency, sincerity, and transparency in our value commitments, or upon inspection will they reveal arbitrary, inconsistent, insincere, or deceptive professions of value?" (16). While the reading shows no claim that Equifax particularly cared for privacy, the idea of creating a website to check if your data had been leaked that also leaks your data feels insincere at best and deceptive at worst. The reading also uses the word "inconsistent" to describe the information provided by the website (21).

"Do we have an ethically sound plan for when and how to notify network/software users and other stakeholders of security incidents, including breaches and vulnerabilities?" (17). Definitely not. The company was offered a patch two months in advance and did not roll it out, then waited several months to disclose that the leak had even happened. They did, however, make sure to sell $2 billion of stock before notifying the public, so some unethical private disclosures must have been made.

Similarly: "Have we identified the ethically appropriate balance between overreaction to breaches and vulnerabilities and underreaction?" (17). No; in fact, the company's reaction made the system actively worse. They underreacted in areas where they should have overreacted, and vice-versa. They underreacted by putting up a poorly-made and deceptive website for users. They overreacted by bringing in investigators to reveal just how abysmal their security really was.


## 2.2
The most obvious ethical harm, both long-term and short-term, is that the information leaked can be used to impersonate any of 143 million Americans. Credit card numbers can be used to ruin somebody's credit and put them in debt, addresses can be used for real material harm, and records of credit disputes can be used to make somebody look bad. People susceptible to these types of harm would be likely to use Equifax's website to check if their information had been leaked, but in doing so they lost their right to sue. So if these people were put into debt by malicious use of their leaked information, they lost the ability to be restituted for it.

Harm also could have come to employees if malicious actors had gotten into the almost unprotected system that contained their unencrypted information. Use of an employee's details could get that employee in hot water, but successful use of high-ranking credentials could have compromised the privacy of even more employees and users.

## 2.3

Based on the slapshod response, it's possible there was a general lack of competence at Equifax. We know, however, that they made sure to leave time to sell off stock before disclosing the leak, so it's more likely the poor response was a deception to obscure responsibility as much as possible and avoid losing any money, at the cost of everyone's reputation. 

The lack of attention required to not roll out a vital patch (that was provided to them -- Equifax did not need to patch anything themselves!) shows a culture of indifference to the privacy of its users. The reveal of their poor internal security proves even more indifference to the security of the data they were collecting. 

In short: the company collects tons of sensitive data, stores it poorly out of indifference (or possibly a lack of focus on privacy and security), and thus leaves a gaping hole through which hundreds of millions of people's sensitive data can leak. When it does, they have their PR people put out a broken site to make sure nobody can sue them about it. Not to mention that they grabbed all the money they could before the public found out about any of it.


# Problem 2
Bring `src/lvl19.py` into your pwn.college home directory and run `python lvl19.py`. The same script works for levels 17, 18, and 19.

1. Import pwntools and start running the challenge binary.
```py
from pwn import *
p = process('/challenge/run')
```

2. This code skips to the first number, which is always the amount of questions. We to need to receive more than one digit for that number, though, so we read the rest of the line and cut out everything after the first space.
```py
n = p.recvuntilS((b'1',b'2',b'3',b'4',b'5',b'6',b'7',b'8',b'9'))[-1]
n += p.recvlineS().split()[0]
n = int(n)
```

3. The level names are randomized, so we first read the amount of levels, then loop that many times to gather all of their names. We reverse `LEVELS` so that higher security levels are later and thus have higher indices. (We can read the number of levels in one statement because it's the first thing in its line, which is easier to digest than the question count being in the middle of one.)
```py
LEVELS = []
level_count = \
int(p.recvline_startswithS((b'1',b'2',b'3',b'4',b'5',b'6',b'7',b'8',b'9')).split()[0])
for i in range(level_count):
	LEVELS += [p.recvlineS()[:-1]]
LEVELS = LEVELS[::-1]
```

4. We must run the main loop exactly once per question, otherwise we risk stopping prematurely or skipping over the flag. 
```py
for i in range(0,n):
```

5. All questions start with "Q #.", but you can only choose one delimiter here. "." is the only character that doesn't risk getting caught elsewhere.
```py
p.recvuntilS(b'.')
```

6. Find and parse both provided category lists. Without `*_groups.remove('')` the set operations later wouldn't work, and what should be an empty set would contain the empty string and break everything.
```py
q = str(p.readline())
subject_groups = set(q[ q.index('{')+1 : q.index('}') ].split(", ") ) 
object_groups  = set(q[ q.rfind('{')+1 : q.rfind('}') ].split(", ") )	
while '' in subject_groups: subject_groups.remove('')
while '' in object_groups:  object_groups.remove('')
```

7. Set one variable to check if we are looking for read or write permission. We know that the request is either read or write, so if list contains "write" it's a write request, otherwise it's a read request; thus `rw` $\Rightarrow$ write attempt and `not rw` $\Rightarrow$ read attempt. Since the questions follow strict formats, we know the word "write" will not appear in any other context. This would be strange and confusing if this code needed to be expanded upon, but thankfully it doesn't.
```py
list = q.split()
rw = "write" in list
```

8. Find what comes after both instances of the word "level," and find their index. We can't compare the raw strings, but since we set up `LEVELS`, we can compare indices instead. Thus, for example, with `LEVELS = ["low", "high"]` we know that $high \operatorname{dom} low \Rightarrow$ `LEVELS.index("low") < LEVELS.index("high")`, but we shouldn't check `"low"` $\stackrel{?}{==}$ `"high"` because its result is irrelevant.
```py
subject_level = LEVELS.index( list[list.index("level")+1] )
object_level  = LEVELS.index( list[-list[::-1].index("level")] )
```

9. Recall that `rw` $\Rightarrow$ write attempt and `not rw` $\Rightarrow$ read attempt. As stated, we can compare `*_level` since they are ints that map to actual levels. Since `*_groups` are sets, we can use `issubset()` to decide if one is "up" or "down" from another (`issubset()` includes proper subsets). Of course, we are making sure subjects can only read objects with lower levels and groups which are a proper subset of the subjects', and that subjects can only write to objects on the same or greater level and groups when the subject's group set is a proper subset of the object's. We send bytes as input to the challenge binary because pwntools says to and it works.
```py
if (not rw and subject_level >= object_level and object_groups.issubset(subject_groups)) or \
(rw and subject_level <= object_level and subject_groups.issubset(object_groups)):
	p.sendline(b'yes')
else:
	p.sendline(b'no')
```

10. Now that we're done with the loop, and thus the questions are finished, we can simply read everything the program has to say and close it. Since this is the only print statement, all we see during execution of this script is the congratulations message and the flag.
```py
print(p.readallS())
p.close()
```


# Problem 3

## 1
```
command copy.read.perm(p, f, q)
    if c in A[p, f] and r in A[p, f]
    then
        enter r into A[q, f]
end
```

## 2
```
command copy.read.and.flag(p, f, q)
    if r(c) in A[p, f]
    then
        enter r(c) into A[q, f]
end
```

## 3
```
command copy.read.without.copy(p, f, q)
    if r(c) in A[p, f]
    then
        enter r into A[q, f]
end
```

Bob would only be able to read *book*, not write to it or copy rights to or from it.