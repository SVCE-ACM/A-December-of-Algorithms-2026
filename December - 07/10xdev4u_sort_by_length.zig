const std = @import("std");

fn parseInput(allocator: std.mem.Allocator, input: []const u8) ![][]const u8 {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const words = try allocator.alloc([]const u8, n);
    for (words) |*w| w.* = it.next().?;
    return words;
}

fn formatWords(allocator: std.mem.Allocator, words: []const []const u8) ![]u8 {
    var buf: std.ArrayListUnmanaged(u8) = .empty;
    for (words, 0..) |w, i| {
        if (i > 0) try buf.append(allocator, ' ');
        try buf.appendSlice(allocator, w);
    }
    try buf.append(allocator, '\n');
    return buf.toOwnedSlice(allocator);
}

fn lessByLen(_: void, a: []const u8, b: []const u8) bool {
    return a.len < b.len;
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const words = try parseInput(allocator, input);
    defer allocator.free(words);

    std.mem.sort([]const u8, words, {}, lessByLen);

    return formatWords(allocator, words);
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
