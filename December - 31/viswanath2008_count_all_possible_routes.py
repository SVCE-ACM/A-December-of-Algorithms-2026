import sys
from functools import lru_cache


MOD = 1_000_000_007


def count_routes(locations, start, finish, fuel):
    @lru_cache(maxsize=None)
    def count_from(city, remaining_fuel):
        routes = int(city == finish)

        for next_city, position in enumerate(locations):
            if next_city == city:
                continue

            fuel_needed = abs(locations[city] - position)
            if fuel_needed <= remaining_fuel:
                routes = (routes + count_from(next_city, remaining_fuel - fuel_needed)) % MOD

        return routes

    return count_from(start, fuel)


def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return

    n = data[0]
    locations = data[1 : n + 1]
    start, finish, fuel = data[n + 1 : n + 4]
    print(count_routes(locations, start, finish, fuel))


if __name__ == "__main__":
    main()
