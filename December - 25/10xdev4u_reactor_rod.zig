const std = @import("std");

fn parseInput(allocator: std.mem.Allocator, input: []const u8) !struct { length: i64, cuts: []i64 } {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const length = try std.fmt.parseInt(i64, it.next().?, 10);
    const m = try std.fmt.parseInt(usize, it.next().?, 10);
    const cuts = try allocator.alloc(i64, m);
    for (cuts) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);
    return .{ .length = length, .cuts = cuts };
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.cuts);

    const n = in.cuts.len + 2;
    const points = try allocator.alloc(i64, n);
    defer allocator.free(points);
    points[0] = 0;
    for (in.cuts, 0..) |c, i| points[i + 1] = c;
    points[n - 1] = in.length;

    std.mem.sort(i64, points, {}, std.sort.asc(i64));

    const dp = try allocator.alloc(i64, n * n);
    defer allocator.free(dp);
    for (dp) |*v| v.* = 0;

    var span: usize = 2;
    while (span < n) : (span += 1) {
        var i: usize = 0;
        while (i + span < n) : (i += 1) {
            const j = i + span;
            const width = points[j] - points[i];
            var best: i64 = std.math.maxInt(i64);
            var k = i + 1;
            while (k < j) : (k += 1) {
                const cost = dp[i * n + k] + dp[k * n + j] + width * width;
                if (cost < best) best = cost;
            }
            dp[i * n + j] = best;
        }
    }

    return std.fmt.allocPrint(allocator, "{d}\n", .{dp[n - 1]});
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
