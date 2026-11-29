const std = @import("std");

fn valueOf(c: u8) i32 {
    return switch (c) {
        'I' => 1,
        'V' => 5,
        'X' => 10,
        'L' => 50,
        'C' => 100,
        'D' => 500,
        'M' => 1000,
        else => unreachable,
    };
}

fn parseInput(input: []const u8) []const u8 {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    return it.next().?;
}

// return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const s = parseInput(input);

    var i: usize = s.len;
    var total: i32 = 0;
    var biggest: i32 = 0;
    while (i > 0) {
        i -= 1;
        const v = valueOf(s[i]);
        if (v < biggest) {
            total -= v;
        } else {
            total += v;
            biggest = v;
        }
    }

    var n = total;
    var digit_sum: i32 = 0;
    while (n > 0) {
        digit_sum += @mod(n, 10);
        n = @divTrunc(n, 10);
    }

    return std.fmt.allocPrint(allocator, "{d} {d}\n", .{ total, digit_sum });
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
