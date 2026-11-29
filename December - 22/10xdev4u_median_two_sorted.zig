const std = @import("std");

fn parseInput(allocator: std.mem.Allocator, input: []const u8) !struct { a: []i64, b: []i64 } {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const m = try std.fmt.parseInt(usize, it.next().?, 10);
    const n = try std.fmt.parseInt(usize, it.next().?, 10);

    const a = try allocator.alloc(i64, m);
    for (a) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);
    const b = try allocator.alloc(i64, n);
    for (b) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);
    return .{ .a = a, .b = b };
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.a);
    defer allocator.free(in.b);

    var small = in.a;
    var large = in.b;
    if (small.len > large.len) {
        const t = small;
        small = large;
        large = t;
    }

    const total = small.len + large.len;
    const left_count = (total + 1) / 2; // left partition is never smaller

    var lo: usize = 0;
    var hi: usize = small.len;

    while (lo <= hi) {
        const i = lo + (hi - lo) / 2;
        const j = left_count - i;

        const a_left: i64 = if (i == 0) std.math.minInt(i64) else small[i - 1];
        const a_right: i64 = if (i == small.len) std.math.maxInt(i64) else small[i];
        const b_left: i64 = if (j == 0) std.math.minInt(i64) else large[j - 1];
        const b_right: i64 = if (j == large.len) std.math.maxInt(i64) else large[j];

        if (a_left <= b_right and b_left <= a_right) {
            if (total % 2 == 1) {
                const median = @max(a_left, b_left);
                return std.fmt.allocPrint(allocator, "{d:.5}\n", .{@as(f64, @floatFromInt(median))});
            }
            const left_val = @max(a_left, b_left);
            const right_val = @min(a_right, b_right);
            const median = (@as(f64, @floatFromInt(left_val)) + @as(f64, @floatFromInt(right_val))) / 2.0;
            return std.fmt.allocPrint(allocator, "{d:.5}\n", .{median});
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
