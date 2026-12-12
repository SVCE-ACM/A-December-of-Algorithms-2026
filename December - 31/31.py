from functools import lru_cache

print("COUNT ALL POSSIBLE ROUTES")

MOD = 1000000007

n = int(input("Enter the number of cities: "))

locations = list(map(int, input("Enter the city locations: ").split()))

start, finish, fuel = map(
    int,
    input("Enter start city, finish city and available fuel: ").split()
)

@lru_cache(None)
def count_routes(city, remaining_fuel):

    # Reaching the destination counts as one valid route.
    # We may still leave and return if fuel remains.
    result = 1 if city == finish else 0

    for next_city in range(n):

        if next_city == city:
            continue

        cost = abs(locations[city] - locations[next_city])

        if cost <= remaining_fuel:

            result += count_routes(
                next_city,
                remaining_fuel - cost
            )

            result %= MOD

    return result

print(count_routes(start, fuel))