"""Convert a valid Roman numeral and print value plus decimal digit sum."""
import sys
VALUES={'I':1,'V':5,'X':10,'L':50,'C':100,'D':500,'M':1000}
def convert(s):
    total=0
    for i,ch in enumerate(s):
        v=VALUES[ch]
        total += -v if i+1<len(s) and v<VALUES[s[i+1]] else v
    return total

def main():
    s=sys.stdin.readline().strip().upper()
    if s:
        value=convert(s); print(value,sum(map(int,str(value))))
if __name__=='__main__':main()
