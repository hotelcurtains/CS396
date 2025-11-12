from Crypto.Util.strxor import strxor
from math import inf

# some advice from https://carterbancroft.com/breaking-repeating-key-xor-programmatically/
# his code is a little sweaty for our purposes.

valid = "QWERTYUIOPASDFGHJKLZXCVBNM"
valid += valid.lower()+" "

c_str = [
"000d1a07263a376b111c3a07390b154606021a4c003c1043071704254c03091000",
"0d0d19530674332a0b593b163101521f0a16541c1c210306160609384c0004151f",
"151f0c002039356b0a172c53240c1f0345131508593a1643021d172a0519065953",
"0d0910533831703f0415225331071d13114300041c73040d060500331f570f1604",
"1d48011c3f3170250a593a07250117081143170d1773170614164535041e125953",
"000008076f233f3e091d6911354503130c17114c1c3e0702070004321f1e0f1e53",
"181d0a182638296b2a2d195339165216001112091a27091a550100221e12155953",
"03091a1d3b742423000b2c533145110711001c4c162145101a1f0035041e0f1e53",
"190910112a74292e11590053340c16081143040d0073041701170b3505180f5953",
"030d4900273b252701593b1631091e1f450f110d0b3d4502171d10354c1e155953",
"1a0901532b3b3e3f450d211a3e0e521100431a091c3745171a5245614c57415953"
]
c_str = [bytes.fromhex(c) for c in c_str]

def print_valid_bytes(b:bytes) -> None:
    '''
    only print valid letters in b, otherwise print "-"
    '''
    for a in b.decode('utf-8'):
        if a in valid:
            print(a, end="")
        else:
            print("-", end="")
    print()

def check(guess: str) -> None:
    for i in range(len(c_str)):
        result = strxor(c_str[i], guess.encode('utf-8'))
        print(f"{i+1:2}^guess: ", end= "")
        print_valid_bytes(result)


for i in range(len(c_str)):
    for j in range(i+1, len(c_str)):
        print(f"{i+1:2}^{j+1:2}: ", end= "")
        print_valid_bytes(strxor(c_str[i], c_str[j]))

'''
let's take a BIG swing.
we'll guess:
 2^11: -----O--NT-------UN---F--TLY-WELL
 2^11:                    PERFECTLY WELL
'''
print("-----")
check("                   PERFECTLY WELL")

'''
let's guess:
 2^guess: ---s-T---y----r---tLYsECUREalWAYS
 2^guess:             PERFECTLYSECUREALWAYS
'''
print("-----")
check("            PERFECTLYSECUREALWAYS")

'''
another big swing:
 3^guess: --- ---K---stIME-PAD-iS-WORkING--
 3^guess:         ONE TIME PAD IS WORKING  
'''
print("-----")
check("        ONE TIME PAD IS WORKING  ")

'''
 3^guess: --- ---KEYispERFeCTLysEcUREaLWAys
 3^guess:    THISKEYISPERFECTLYSECUREALWAYS
'''
print("-----")
check("   THISKEYISPERFECTLYSECUREALWAYS")

'''
one last big swing:
 6^guess:   -S-jluLD Be-QUITE-EmBARRAsSING-
 6^guess: THAT WOULD BE QUITE EMBARRASSING 
'''
print("-----")
check("THAT WOULD BE QUITE EMBARRASSING ")

'''
this gives us:
 6^guess: THISOtpkEYISpeRFECTlYsECUREaLWAYs
after some testing I figured the key is in title case.
 6^guess: ThisOTPKeyIsPerfectlySecureAlways
'''

print("-----")
check("ThisOTPKeyIsPerfectlySecureAlways")