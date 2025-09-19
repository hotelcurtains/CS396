#!/usr/bin/env python3
from pwn import *

BINARY = '/challenge/run'
p = process(BINARY)

# find how many questions there are
n = p.recvuntilS((b'1',b'2',b'3',b'4',b'5',b'6',b'7',b'8',b'9'))[-1]
n += p.recvlineS().split()[0]
n = int(n)

LEVELS = []
# skip to the amount of levels.
level_count = int(p.recvline_startswithS((b'1',b'2',b'3',b'4',b'5',b'6',b'7',b'8',b'9')).split()[0])
for i in range(level_count):
	LEVELS += [p.recvlineS()[:-1]]
LEVELS = LEVELS[::-1]

for i in range(0,n):
	p.recvuntilS(b'.')

	q = str(p.readline())

	subject_groups = set(q[ q.index('{')+1 : q.index('}') ].split(", ") ) 
	object_groups  = set(q[ q.rfind('{')+1 : q.rfind('}') ].split(", ") )	
	while '' in subject_groups: subject_groups.remove('')
	while '' in object_groups:  object_groups.remove('')

	list = q.split()

	# read = 0, write = 1
	rw = "write" in list

	subject_level = LEVELS.index( list[list.index("level")+1] )
	object_level  = LEVELS.index( list[-list[::-1].index("level")] )

	if (not rw and subject_level >= object_level and object_groups.issubset(subject_groups)) or \
               (rw and subject_level <= object_level and subject_groups.issubset(object_groups)):
		p.sendline(b'yes')
	else:
		p.sendline(b'no')


print(p.readallS())
p.close()
