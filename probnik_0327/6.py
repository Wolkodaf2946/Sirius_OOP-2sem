import turtle as t

k = 20
t.tracer(0)
t.left(90)

for i in range(2):
    t.forward(k*25)
    t.left(270)
    t.forward(k*17)
    t.right(90)
t.up()
t.forward(k*12)
t.right(90)
t.forward(k*9)
t.left(90)
t.down()
for i in range(2):
    t.forward(k*19)
    t.right(90)
    t.forward(k*11)
    t.right(90)
t.up()

for x in range(-50,50):
    for y in range(-50,50):
        t.goto(x*k,y*k)
        t.dot(5, "red")
t.done()

print(18*26 + 6*12 + 3*14)