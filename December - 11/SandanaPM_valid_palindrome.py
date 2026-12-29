"""Check alphanumeric palindrome, ignoring case and punctuation. O(n)."""
import sys

def main():
    s=sys.stdin.read().rstrip('\n')
    i,j=0,len(s)-1
    while i<j:
        while i<j and not s[i].isalnum():i+=1
        while i<j and not s[j].isalnum():j-=1
        if s[i].casefold()!=s[j].casefold():print('false');return
        i+=1;j-=1
    print('true')
if __name__=='__main__':main()
