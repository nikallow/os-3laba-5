import sys

from sympy import primerange

for line in sys.stdin:
    a, b = map(int, line.split())
    print(sum(1 for _ in primerange(a, b + 1)))
