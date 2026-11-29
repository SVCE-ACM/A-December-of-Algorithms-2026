const std = @import("std");

fn parseInput(allocator: std.mem.Allocator, input: []const u8) !struct { a: []i64, b: []i64, k: usize } {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");

    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const m = try std.fmt.parseInt(usize, it.next().?, 10);
    const k = try std.fmt.parseInt(usize, it.next().?, 10);

    const a = try allocator.alloc(i64, n);
    for (a) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);

    const b = try allocator.alloc(i64, m);
    for (b) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);

    return .{ .a = a, .b = b, .k = k };
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.a);
    defer allocator.free(in.b);

    var a = in.a;
    var b = in.b;
    if (a.len > b.len) {
        const tmp = a;
        a = b;
        b = tmp;
    }
    const n = a.len;
    const m = b.len;
    const k = in.k; // 1-based

    var lo: usize = if (k > m) k - m else 0;
    var hi: usize = @min(k, n);

    while (lo <= hi) {
        const i = lo + (hi - lo) / 2;
        const j = k - i;

        // -inf when the left side is empty, +inf when the right side is empty.
        const a_left: i64 = if (i == 0) std.math.minInt(i64) else a[i - 1];
        const a_right: i64 = if (i == n) std.math.maxInt(i64) else a[i];
        const b_left: i64 = if (j == 0) std.math.minInt(i64) else b[j - 1];
        const b_right: i64 = if (j == m) std.math.maxInt(i64) else b[j];

        if (a_left <= b_right and b_left <= a_right) {
            // Valid split: k-th element is the largest on the left side.
            return std.fmt.allocPrint(allocator, "{d}\n", .{@max(a_left, b_left)});
        }
        if (a_left > b_right) {
            if (i == 0) break;
            hi = i - 1;
        } else {
            lo = i + 1;
        }
    }

    return error.InvalidInput;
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
