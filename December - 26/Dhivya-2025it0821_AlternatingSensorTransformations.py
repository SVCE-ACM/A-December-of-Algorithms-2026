import sys,collections
MOD=1000000007
z=sys.stdin.buffer.read().decode().split();start,target=z[:2];N=int(z[2]);words=z[3:3+N];S=set(words)
if target not in S:print('-1 0');raise SystemExit
L=len(start);q=collections.deque([(start,-1)]);dist={(start,-1):0};ways={(start,-1):1};ansd=answ=None
while q:
 w,last=q.popleft();dd=dist[(w,last)]
 if ansd is not None and dd>=ansd:continue
 if w==target:
  ansd,answ=dd,0
  for (ww,ll),cnt in ways.items():
   if ww==target and dist[(ww,ll)]==dd:answ=(answ+cnt)%MOD
  continue
 for p in range(L):
  if p==last:continue
  for ch in 'abcdefghijklmnopqrstuvwxyz':
   if ch==w[p]:continue
   nw=w[:p]+ch+w[p+1:]
   if nw in S and (nw,p) not in dist:
    dist[(nw,p)]=dd+1;ways[(nw,p)]=ways[(w,last)];q.append((nw,p))
   elif nw in S and dist[(nw,p)]==dd+1:ways[(nw,p)]=(ways[(nw,p)]+ways[(w,last)])%MOD
print(f'{ansd} {answ}' if ansd is not None else '-1 0')
