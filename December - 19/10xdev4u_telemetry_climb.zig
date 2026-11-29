const std = @import("std");

const MOD: i64 = 1_000_000_007;

fn parseInput(allocator: std.mem.Allocator, input: []const u8) ![]i64 {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const a = try allocator.alloc(i64, n);
    for (a) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);
    return a;
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const a = try parseInput(allocator, input);
    defer allocator.free(a);

    const lengths = try allocator.alloc(usize, a.len);
    defer allocator.free(lengths);
    const counts = try allocator.alloc(i64, a.len);
    defer allocator.free(counts);

    var best: usize = 0;
    var total: i64 = 0;

    for (a, 0..) |v, i| {
        lengths[i] = 1;
        counts[i] = 1;

        for (a[0..i], 0..) |prev, j| {
            if (prev >= v) continue; // strictly increasing only
            const candidate = lengths[j] + 1;
            if (candidate > lengths[i]) {
                lengths[i] = candidate;
                counts[i] = counts[j];
            } else if (candidate == lengths[i]) {
                counts[i] = @mod(counts[i] + counts[j], MOD);
            }
        }

        if (lengths[i] > best) {
            best = lengths[i];
            total = counts[i];
        } else if (lengths[i] == best) {
            total = @mod(total + counts[i], MOD);
        }
    }

    return std.fmt.allocPrint(allocator, "{d} {d}\n", .{ best, total });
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
