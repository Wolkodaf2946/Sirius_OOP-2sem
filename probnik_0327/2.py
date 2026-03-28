print("x y z w f")
for x in range(2):
    for y in range(2):
        for z in range(2):
            for w in range(2):
                f = int(((x and y)<= (not(z))) and (x <= y) or w)
                if int(((x and y)<= (not(z))) and (x <= y) or w)==0:
                    print(x,y,z,w,f)
