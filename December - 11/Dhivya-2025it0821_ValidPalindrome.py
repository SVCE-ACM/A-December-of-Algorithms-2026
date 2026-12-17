import sys
s=''.join(c.lower() for c in sys.stdin.readline() if c.isalnum());print('true' if s==s[::-1] else 'false')
