const std = @import("std");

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

    var out: std.ArrayListUnmanaged(u8) = .empty;
    var running: i64 = 0;

    for (a, 0..) |v, i| {
        running += v;
        if (i > 0) try out.append(allocator, ' ');
        var tmp: [32]u8 = undefined;
        try out.appendSlice(allocator, try std.fmt.bufPrint(&tmp, "{d}", .{running}));
    }
    try out.append(allocator, '\n');
    return out.toOwnedSlice(allocator);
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
