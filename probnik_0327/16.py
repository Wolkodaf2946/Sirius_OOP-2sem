from sys import setrecursionlimit

setrecursionlimit(100000)


def f(n):
    if n >= 25:
        return f(n-6)+4137
    if n < 25:
        return 7*(g(n-9)-40)

def g(n):
    if n >= 250000:
        return n//20+45
    if n < 250000:
        return g(n+9)-2

print(f(680))