P = list(range(19,142+1))
Q = list(range(75,185+1))
A = []

for x in range (0,200):
    if (not((x in Q) <= (((not(x in A)) and (x in P)) <= (not(x in Q))))) == 0:
        A.append(x)
print(A)