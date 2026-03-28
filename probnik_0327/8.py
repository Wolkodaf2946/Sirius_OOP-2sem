from itertools import permutations

count = set()
for i in permutations("ПРОФИМАТИКА"):
    res = "".join(i)
    if res[0] != "П" and "ИИ" not in res:
        count.add(res)
print(len(count))
