s=input("enter a string:")
w=s.split()
l=len(w[0])
for i in range(len(w)):
    for j in range(i+1,len(w)):
        if len(w[i])>len(w[j]):
            w[i],w[j]=w[j],w[i] 
print(' '.join(w))
