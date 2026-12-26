
with open('noSpace.txt', 'r', encoding="ANSI") as file:
    f2 = open('noOtherEnter.txt', 'w')
    s = file.read()
    l = s.split(' ')
    for i in l:
        try:
            f2.write(i[1:])
            f2.write('\n')
        except:
            print()