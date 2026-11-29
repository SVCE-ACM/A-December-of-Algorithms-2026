const std = @import("std");

const Parsed = struct { readings: []i64, k: usize };

fn parseInput(allocator: std.mem.Allocator, input: []const u8) !Parsed {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const k = try std.fmt.parseInt(usize, it.next().?, 10);
    const readings = try allocator.alloc(i64, n);
    for (readings) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);
    return .{ .readings = readings, .k = k };
}

fn bitAdd(bit: []i64, idx: usize, delta: i64) void {
    var i = idx;
    while (i < bit.len) : (i += i & (~i + 1)) bit[i] += delta;
}

fn kth(bit: []i64, rank: i64) usize {
    const n = bit.len - 1;
    var step: usize = 1;
    while (step <= n / 2) step <<= 1;

    var idx: usize = 0;
    var remaining = rank;
    while (step > 0) : (step >>= 1) {
        const next = idx + step;
        if (next <= n and bit[next] < remaining) {
            idx = next;
            remaining -= bit[next];
        }
    }
    return idx + 1;
}

fn lowerBound(values: []const i64, target: i64) usize {
    var lo: usize = 0;
    var hi: usize = values.len;
    while (lo < hi) {
        const mid = lo + (hi - lo) / 2;
        if (values[mid] < target) lo = mid + 1 else hi = mid;
    }
    return lo;
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.readings);

    const coords = try allocator.dupe(i64, in.readings);
    defer allocator.free(coords);
    std.mem.sort(i64, coords, {}, std.sort.asc(i64));

    var unique: usize = 0;
    for (coords) |v| {
        if (unique == 0 or coords[unique - 1] != v) {
            coords[unique] = v;
            unique += 1;
        }
    }

    const bit = try allocator.alloc(i64, unique + 1);
    defer allocator.free(bit);
    for (bit) |*v| v.* = 0;

    const rank: i64 = @intCast((in.k + 1) / 2); // position floor((K-1)/2) + 1
    var best: i64 = std.math.minInt(i64);
    var best_index: usize = 0;

    for (in.readings, 0..) |value, i| {
        const pos = lowerBound(coords[0..unique], value) + 1;
        bitAdd(bit, pos, 1);

        if (i >= in.k) {
            const old = lowerBound(coords[0..unique], in.readings[i - in.k]) + 1;
            bitAdd(bit, old, -1);
        }
        if (i + 1 < in.k) continue;

        const median = coords[kth(bit, rank) - 1];
        if (median > best) {
            best = median;
            best_index = i + 1 - in.k;
        }
    }

    return std.fmt.allocPrint(allocator, "{d} {d}\n", .{ best, best_index });
}

pub fn main() !void {
    var threaded = std.Io.Threaded.init(std.heap.page_allocator, .{});
    defer threaded.deinit();
    const io = threaded.io();

    var in_buf: [65536]u8 = undefined;
    var in_reader = std.Io.File.stdin().reader(io, &in_buf);
    const input = try in_reader.interface.readAllocShort(std.heap.page_allocator, 16 * 1024 * 1024);
    defer std.heap.page_allocator.free(input);

    const output = try solve(std.heap.page_allocator, input);
    defer std.heap.page_allocator.free(output);

    var out_buf: [65536]u8 = undefined;
    var out_writer = std.Io.File.stdout().writer(io, &out_buf);
    try out_writer.interface.writeAll(output);
    try out_writer.interface.flush();
}
