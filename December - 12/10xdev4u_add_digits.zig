const std = @import("std");

fn parseInput(input: []const u8) !i64 {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    return std.fmt.parseInt(i64, it.next().?, 10);
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const n = try parseInput(input);

    // Digital root: 10 == 1 (mod 9), so repeated digit summing preserves
    // the remainder modulo 9. A positive multiple of 9 maps to 9, not 0.
    const root: i64 = if (n == 0)
        0
    else if (@mod(n, 9) == 0)
        9
    else
        @mod(n, 9);

    return std.fmt.allocPrint(allocator, "{d}\n", .{root});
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
