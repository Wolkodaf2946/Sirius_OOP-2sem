def prime(n):
    for i in range(2, int(n**0.5)+1):
        if n % i == 0:
            return False
    return True


def delit(n):
    d = set()
    for i in range(2, int(n**0.5)+1):
        if n % i == 0:
            d.add(i)
            d.add(n//i)
    return sorted(d)

count = 0
for i in range(1326234, 10000000):
    if len(delit(i)) == 2:
        first = delit(i)[0]
        second = delit(i)[1]
        if prime(first) and prime(second):
            if str(first).count("7")==1 and str(second).count("7")==1:
                print(i, max(first, second))
                count += 1
                if count == 5:
                    break