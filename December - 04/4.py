print("TRIONIC ARRAY CHECK")

n = int(input("Enter the number of checkpoints: "))
arr = list(map(int, input("Enter the vehicle speeds: ").split()))

i = 0

# Phase 1: Strictly increasing
while i + 1 < n and arr[i] < arr[i + 1]:
    i += 1

first_phase = i > 0

# Phase 2: Strictly decreasing
start = i

while i + 1 < n and arr[i] > arr[i + 1]:
    i += 1

second_phase = i > start

# Phase 3: Strictly increasing
start = i

while i + 1 < n and arr[i] < arr[i + 1]:
    i += 1

third_phase = i > start

if first_phase and second_phase and third_phase and i == n - 1:
    print("true")
else:
    print("false")
    