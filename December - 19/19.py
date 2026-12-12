print("TELEMETRY CLIMB")

MOD = 1000000007

n = int(input("Enter the number of sensor readings: "))
arr = list(map(int, input("Enter the sensor readings: ").split()))

length = [1] * n
count = [1] * n

for i in range(n):
    for j in range(i):

        if arr[j] < arr[i]:

            if length[j] + 1 > length[i]:
                length[i] = length[j] + 1
                count[i] = count[j]

            elif length[j] + 1 == length[i]:
                count[i] = (count[i] + count[j]) % MOD

longest = max(length)

total_count = 0

for i in range(n):
    if length[i] == longest:
        total_count = (total_count + count[i]) % MOD

print(longest, total_count)
