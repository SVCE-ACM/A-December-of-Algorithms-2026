const std = @import("std");

const MOD: i64 = 1_000_000_007;

fn parseInput(input: []const u8) !struct { s: []const u8, limit: usize } {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const s = it.next().?;
    const limit = try std.fmt.parseInt(usize, it.next().?, 10);
    return .{ .s = s, .limit = limit };
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(input);
    const n = in.s.len;

    const pal = try allocator.alloc(bool, n * n);
    defer allocator.free(pal);
    for (pal) |*v| v.* = false;

    var length: usize = 1;
    while (length <= n) : (length += 1) {
        var i: usize = 0;
        while (i + length <= n) : (i += 1) {
            const j = i + length - 1;
            pal[i * n + j] = in.s[i] == in.s[j] and (length <= 2 or pal[(i + 1) * n + (j - 1)]);
        }
    }

    const dp = try allocator.alloc(i32, n + 1);
    defer allocator.free(dp);
    const ways = try allocator.alloc(i64, n + 1);
    defer allocator.free(ways);
    for (dp) |*v| v.* = std.math.maxInt(i32);
    for (ways) |*v| v.* = 0;
    dp[n] = 0;
    ways[n] = 1;

    var i: usize = n;
    while (i > 0) {
        i -= 1;
        const last = @min(n, i + in.limit);
        var j = i + 1;
        while (j <= last) : (j += 1) {
            if (!pal[i * n + (j - 1)]) continue;
            const candidate = dp[j] + 1;
            if (candidate < dp[i]) {
                dp[i] = candidate;
                ways[i] = ways[j];
            } else if (candidate == dp[i]) {
                ways[i] = @mod(ways[i] + ways[j], MOD);
            }
        }
    }

    return std.fmt.allocPrint(allocator, "{d} {d}\n", .{ dp[0], ways[0] });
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
