n=int(input())
arr=list(map(int,input().split()))
i=0
while i+1<n and arr[i]<arr[i+1]:
  i+=1
if i==0 or i==n-1:
  print("False")
else:
  peak=i
  while i+1<n and arr[i]>arr[i+1]:
    i+=1
  if i==peak or i==n-1:
    print("False")
  else:
    valley=i
    while i+1<n and arr[i]<arr[i+1]:
      i+=1
    if i==n-1 and i>valley:
      print("True")
    else:
      print("False")
