---
documentclass: article
papersize: letter
geometry:
- margin=24mm
fontfamily: charter
fontsize: 12pt


title: CS 396 Homework 3
author: Daniel Detore, Section D/LH
date: October 21, 2025
---
<!-- 
exported via:
pandoc src/solutions.md -o solutions.pdf -s --highlight-style=tango
-->


# Problem 1
## 1.1
This program is spyware because it is collecting information about the user and their system without the user's knowledge. 

## 1.2
This program is a trojan, a logic bomb and ransomware. It is a trojan because it has an overt purpose (listing files like `ls`) and a covert one (encrypting directories under certain conditions). It is a logic bomb because the encryption payload only activates in a certain circumstance (if the directory examined has over 50 files). It is ransomware because that payload denies the user access to their files until the creator receives the stated ransom.

## 1.3
This program is a worm. It remotely copies itself to many other computers. Though it sounds similar to the program in 1.1, it does not actually collect the addresses, only sends itself to them, so it cannot be considered spyware.

## 1.4
This program is a virus because it inserts itself into other programs. Its insertion phase is literally inserting itself into the files and its execution phase is inserting itself into *more* files. It also can't be a self-replicating trojan because there is no mention of it having both overt and covert purposes.


# Problem 2
## 2.1
Capabilities offer less protection than an access control list. When the trojan is run, the user might give it many permissions for its overt purpose. This lets the trojan do something malicious (e.g., install a rootkit or backdoor) every time the user runs it.

Even though ACLs and c-lists are theoretically equivalent, they differ in the way a real system would check when a file has permission to perform an action. A c-list-based system would not question the file's rights (e.g., ask the user to confirm its privileges) as often as an ACL-based system would, thus giving highly-privileged malicious files a better ability to carry out their malicious actions. If the trojan only needs to be run with privileges once, though, c-lists and ACLs become roughly equivalent.

## 2.2
First, the system should check with the user *every time* time the file is run that the user wants to give it special privileges. This might make the user realize they are giving it too many privileges and raise their suspicion. The program should not automatically be given any special permissions, e.g. inheriting all privileges from the user who ran it. The user should also be able to remove a program's capabilities as easily (if not more easily) than they can give them.

Second, the system should be constructed in such a way that a program cannot give itself any rights without the user's knowledge or permission. This might require keeping capabilities stored in special memory locations that only the kernel can access, as was discussed in the textbook. 


# Problem 3
## 3.1
SSO violates the principle of least common mechanism. The principle states that mechanisms to access resources should not be shared -- but that's the entire point of SSO: one mechanism gives access to many resources.

SSO adheres to the principle of economy of mechanism. This principle states that the system should be as simple as possible, because more complexity leads to more errors. E.g., if there is a problem with authentication on the SSO, only one platform must be repaired; if there is a problem in the connected services, it'll likely be harder to fix each disjoint platform. (Or, more likely, one SSO company will fix an authentication problem quicker and better than many different companys will fix their respective platform's authentication problems).


## 3.2
Tinker's system was not allowed to perform a remote login. So, even when he had valid usernames and passwords, he could not log into their machines without very noticeably walking over to their workstation and logging in. He can only gather small bits of information while he has users' credentials but not their laptop.

This is both least privilege and separation of privilege. The principle of least privilege keeps these users from doing remote logins because they would have no reason to; keeping them from doing so causes few-to-no problems for the employee but cuts off attackers like Tinker. It's also separation of privilege because two conditions must be met before login is completed: the user needs their login info *and* they must be at their physical workspace.


## 3.3
1. Tinker tried to just steal his co-workers' laptops after they went home, but couldn't read anything because their hard drives were encrypted.
2. MFA stopped Tinker from using employees' login info to access all of their SSO-enabled platforms -- he also needed codes which he could only legally obtain from social engineering.


# Problem 4

## 4.1
Split architecture makes it much harder to compromise the entire system by forcing the attacker to attack many smaller systems. That increases the time and resource costs of an attack, and likely makes them less frequent. Split architecture might also make a compromised system easier to repair, since it is easier to tell which part of it was compromised.

If the attacker only compromises the blue server, the only information they get is a list of usernames with integers they may or may not understand the meaning of. If they cannot access the red server, this number is useless.

If the attacker only compromises the red server, they get a list of usernames and a list of strings that may or may not be their password. If there is a strict limit on password attempts (and punishments for entering the wrong sweetwords), this information alone is more sensitive than that on blue server but not quite catastrophic.

## 4.2
Password cracking is revealed because the system has saved a number of passwords that look like an attempt at cracking a password. The red server stores a number of passwords that look similar to the correct one but aren't. Thus if an attacker knows, e.g. the user's birthday and dog's name, but not which order they appear in or how they turn it into `1337-sp34k`, they might derive one of the sweetwords before they find the correct one. Or a brute-force attack might send a random password the server has predicted before finding the correct one. This lets the system know that someone is attempting to crack a password and it is not the user.

## 4.3
For password `Bo$tonRedSox76`, we might change word order, replace numbers, "`1337`" characters, "un-`1337`" characters, or add numbers.

- `1337` some characters: `B0stonR3dS0x!1976`
- Change the `1337`ing and the year: `b0$70nr3ds0x85`
- Change the order of its elements: `76Bo$tonRedSox`
- Try the years before and after to stop brute-force attempts at the number: `Bo$tonRedSox75` and `Bo$tonRedSox77`
- Since we're making these manually, we might mention a specific Red Sox player: `WadeB0ggz1985`

These are all possible sweetwords to trip up attackers who only have limited information about this password and/or its associated user.

## 4.4
I would try `2001ASpaceOdyssey`. The second is possibly generated by a password manager. It would be reasonable for a Stevens employee to use one, but the presence of just a plain movie title, especially one that conveniently includes numbers for password requirements, seems much more likely as a remembered password. The first is completely unreasonable: no secure password generator would offer a bunch of 0s seriously, and nobody would remember a password that looks like that. The third seems reasonable, but the fact that it's similar to the last but uses (seemingly) random numbers instead of the ones in the actual movie title makes it seem unlikely. Not to mention that *2001: A Space Odyssey* is a likely reference for someone who's old and nerdy enough to work in Stevens administration.