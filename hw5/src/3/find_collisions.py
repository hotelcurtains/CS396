from sys import argv

def main():
    users = argv[1]
    passes = argv[2]

    # can't be dict because users may share passwords.
    uhashes = []
    unames = []
    
    with open(users, "r") as u:
        for line in u:
            name, hashed = line.replace('\n', '').split(": ")
            unames.append(name)
            uhashes.append(hashed)
    assert(len(unames) == len(uhashes))

    # key -> value: hash -> raw
    passwords = dict() 
    with open(passes, "r") as p:
        for line in p:
            raw, hashed = line.replace('\n', '').split(": ")
            passwords[hashed] = raw

    # key -> value: name -> raw
    output = dict()

    for i in range(len(uhashes)):
        hashed = uhashes[i]
        if hashed in passwords.keys():
            output[unames[i]] = passwords[hashed]

    ks = sorted(output.keys())

    with open("cracked.txt", "w") as w:
        for i in range(len(ks)):
            key = ks[i]
            w.write(f"{key}: {output[key]}\n")



if __name__ == "__main__":
    argc = len(argv)
    usage = f"\nUsage: {argv[0]} <user-hash-pairs>.txt <pass-hash-pairs>.txt"
    if argc > 3:
        raise Exception("Too many arguments."+usage)
    elif argc != 3:
        raise Exception("Not enough arguments."+usage)
    main()