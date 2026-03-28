def f(n, q=10):
    result = ""
    while n > 0:
        result = str(n%q) + result
        n = n//q
    return result

def f2(ch):
    sum=0
    for i in ch:
        sum += int(i)
    sum = f(sum*4,q=4)
    return ch+str(sum)

def r(N):
    ch = f(N, q=4)
    if N%4==0:
        ch = ch + ch[-2:]
    else:
        ch=f2(ch)
    return int(ch,4)

print(min([r(i) for i in range(1,3000) if r(i)>211 and r(i)%3==0 and r(i)%2==0]))


