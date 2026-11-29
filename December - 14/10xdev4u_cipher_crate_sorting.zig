const std = @import("std");

fn parseInput(allocator: std.mem.Allocator, input: []const u8) ![][]const u8 {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const words = try allocator.alloc([]const u8, n);
    for (words) |*w| w.* = it.next().?;
    return words;
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const words = try parseInput(allocator, input);
    defer allocator.free(words);

    // Two words are anagrams exactly when their 26 letter counts match.
    var groups: std.AutoHashMapUnmanaged([26]u8, usize) = .empty;
    defer groups.deinit(allocator);

    var largest: usize = 0;
    for (words) |w| {
        var signature: [26]u8 = undefined;
        for (&signature) |*c| c.* = 0;

        for (w) |ch| signature[ch - 'a'] += 1;

        const gop = try groups.getOrPut(allocator, signature);
        if (!gop.found_existing) gop.value_ptr.* = 0;
        gop.value_ptr.* += 1;

        if (gop.value_ptr.* > largest) largest = gop.value_ptr.*;
    }

    return std.fmt.allocPrint(allocator, "{d} {d}\n", .{ groups.count(), largest });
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
