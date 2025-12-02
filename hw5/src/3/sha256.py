from sys import argv
from hashlib import sha256

def main():
    path = argv[1]
    output = "./"+path[:-4]+"sha256.txt"

    final = {}
    with open(path, "r") as r:
        for line in r:
            line = line[:-1]
            hashed = sha256(line.encode('utf-8')).hexdigest()
            final[line] = hashed
    ks = sorted(final.keys())
    with open(output, "w") as w:
        for i in range(len(ks)):
            key = ks[i]
            w.write(f"{key}: {final[key]}\n")


if __name__ == "__main__":
    argc = len(argv)
    usage = f"\nUsage: {argv[0]} <filename>.txt"
    if argc > 2:
        raise Exception("Too many arguments."+usage)
    elif argc != 2:
        raise Exception("Not enough arguments."+usage)
    elif argv[1][-4:] != ".txt":
        raise Exception("Needs a text file as input."+usage)
    main()