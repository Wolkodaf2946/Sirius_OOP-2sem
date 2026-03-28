a = [int(i) for i in open("17.txt")]
maxi = max([i for i in a if i%100==42])
k=[]

for i in range(len(a)-2):
    q,w,e = a[i],a[i+1],a[i+2]
    summ = q+w+e

    count=0
    for n in [q,w,e]:
        if 99 < n < 1000 and abs(n)%10==9:
            count+=1

    if count==1 and summ > maxi:
        k.append(summ)

print(len(k),max(k))