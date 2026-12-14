n=int(input())
arr=input().split()

groups={}

for word in arr:
    key=''.join(sorted(word))

    if key not in groups:
        groups[key]=1
    else:
        groups[key]+=1

print(len(groups),max(groups.values()))        