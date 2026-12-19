d={'I':1,'V':5,'X':10,'L':50,'C':100,'D':500,'M':1000}
n=input("enter roman number:")
s=0
for i in range(len(n)):
    if i<len(n)-1:
        if d[n[i]]<d[n[i+1]]:
            s-=d[n[i]]
        else:
            s+=d[n[i]]
    else:
        s+=d[n[i]]
print(s)
c=str(s)
sum=0
for i in c:
    sum+=int(i)
print(sum)
    
