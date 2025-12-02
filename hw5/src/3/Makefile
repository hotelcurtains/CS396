all:
	del rockyou2000md5.txt
	del rockyou2000sha256.txt
	del cracked.txt
	python .\md5.py .\rockyou2000.txt
	python .\sha256.py .\rockyou2000.txt 
	python .\find_collisions.py .\userssha256.txt .\rockyou2000sha256.txt

clean:
	del cracked.txt
	del rockyou2000md5.txt
	del rockyou2000sha256.txt