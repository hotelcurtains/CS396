---
documentclass: article
papersize: letter
geometry:
- margin=24mm
fontfamily: charter
fontsize: 11pt


title: CS 396 Homework 5
author: Daniel Detore, Section D/LH
date: December 12, 2025
---
<!-- 
exported via:
pandoc src/solutions.md -o solutions.pdf -s --highlight-style=tango
-->

# Problem 1

## 1.2.i

- **Apple**: Their reputation and the public's trust in their products are both at stake. However, so is their time, money, and possibly their ability to operate in the UK depending on how vindictive the UK government would be.  
- **UK Home Office**: Their reputation is also at stake; asking a major tech player to let you look at confidential information at any time with no checks is a really bad look. The trust from UK citizens that the government is working for its people and not its own ends is also at risk here. Even still, they must have had a good reason to make this kind of request; if Apple complied, it would make investigations, surveillance, and information gathering much easier.  
- **Apple users worldwide**: A backdoor like this would open *all* users' data to snooping, plus make anything that uses ADP insecure by association.

## 1.2.ii

The main technology in this issue is Apple's advanced data protection (ADP), which end-to-end encrypts users' cloud data so that not even Apple can access it. The UK government wants access to this class of data for reasons they will not specify. Of course by its definition any data encrypted with ADP is considered private information.

- **Apple**: They create the technology and its security reflects directly on the company. This backdoor would put Apple's entire (massive) userbase at risk of privacy invasion, and they have a track record of refusing to do so (even when provided a reason).  
- **UK Home Office**: The encryption stands between the government and information they may want. They have kept pretty quiet about what they wanted to use the backdoor for, but having the ability to access sensitive information might make  investigations, surveillance, and information gathering easier.  
- **Apple users worldwide**: Users encrypting their data with ADP might be criminals or they might be regular people. Either way, they decided to protect their data for a good reason and probably would not like the government having a backdoor to look directly into it at any time for any reason.

## 1.2.iii

The interests of Apple and its users are, as far as we are concerned in this section, the same: to maintain the security of data protected with ADP. The UK government's interests are, as far as we can tell, to snoop on and possibly gather sensitive information from Apple users. As previously mentioned, Apple has users worldwide. This includes employees of foreign governments, who might store sensitive data in their iCloud. Vallor specifically mentions harm in the form "of corporate or government espionage and misconduct" (8). This would be wonderful for the UK government, though, as there would likely be no legal channel through which they could access that information. Another possible harm: "the task of identifying a justifiable balance between well-resourced cybersecurity and other kinds of functionality" (11). What if they spend so much time sifting through decrypted pictures of genitals that they miss something much more important that wasn't even encrypted? Another harm to users: "obligations of transparency in practices that affect the well-being of other people" (11). The government probably won't be sending out letters to let users know their data was snooped on.

In short: Apple and its users both want the privacy of their information. The possible harms from the UK government are possible espionage and misconduct, misallocation of time on reading encrypted data, and a lack of transparency. The UK government wants access to that information. The main harm of not having it is that they could lose out on valuable information in investigation and intelligence gathering/maintenance, which could cause harm to the government, its citizens, and the UK itself.

## 1.2.iv

If it's not obvious yet, I side with Apple and its users. Here is my reasoning:

- We must assume that data encrypted with ADP is sensitive, otherwise there is no reason to bother using ADP.   
  - *Why* it's sensitive is not important – we must assume that it is. If anyone sides with the UK Home Office, I assume it's because they differ on this point.  
- Apple appreciates that fact since they supposedly have never included a backdoor and have previously refused to break the screen locks of their products. Plus, their end-to-end encryption keeps the data secure even from Apple itself.  
- The UK government wants access to that information. It is also likely that they would gain access to information from users outside of the UK.  
  - They offer no explanation as to why or what they will do with it. In fact, their request for the backdoor is a shady, private, backroom dealing in and of itself.   
  - With no proof to the contrary, we must assume they would use this information in ways that Apple users would not approve of.  
- Therefore the UK government is in the wrong and the existence of a backdoor would be harmful.


# 2
## 2.1