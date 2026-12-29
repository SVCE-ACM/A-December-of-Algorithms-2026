n=input()
m=input()
k=input()
order=[int(i) for i in m.split()]
friends=[int(i) for i in k.split()]
dic={}
for i in friends:
    for j in range(len(order)):
        if(order[j]==i):
            dic[j]=order[j]
            break
for key,val in sorted(dic.items()):
    print(val,end=" ")