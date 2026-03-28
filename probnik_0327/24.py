with open("24(3).txt", "r") as F:
    s = F.readline()

state = "@"
count = 0
count_second = 0
maxi = 0
for i in s:
    match state:
        case "@":
            if i != "@":
                count += 1
                maxi = max(maxi, count)
            else:
                count += 1
                maxi = max(maxi, count)
                state = "_"
        case "_":
            if i != "_":
                count += 1
                maxi = max(maxi, count)
            else:
                count += 1
                maxi = max(maxi, count)
                state = "end"
        case "end":
            if i != "@" and i != "_":
                count += 1
                count_second += 1
                maxi = max(maxi, count)
            elif i == "@":
                count = count_second + 1
                maxi = max(maxi, count)
                state = "_"
            else:
                count = 0
                count_second = 0
                state = "@"
print(maxi)