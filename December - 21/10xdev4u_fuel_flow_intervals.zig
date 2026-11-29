const std = @import("std");

fn parseInput(allocator: std.mem.Allocator, input: []const u8) !struct { values: []i64, k: i64 } {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const k = try std.fmt.parseInt(i64, it.next().?, 10);
    const values = try allocator.alloc(i64, n);
    for (values) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);
    return .{ .values = values, .k = k };
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.values);

    var seen: std.AutoHashMapUnmanaged(i64, i64) = .empty;
    defer seen.deinit(allocator);

    try seen.put(allocator, 0, 1); // empty prefix before any reading

    var prefix: i64 = 0;
    var answer: i64 = 0;

    for (in.values) |v| {
        prefix += v;
        const needed = prefix - in.k;
        if (seen.get(needed)) |count| answer += count;

        const gop = try seen.getOrPut(allocator, prefix);
        if (!gop.found_existing) gop.value_ptr.* = 0;
        gop.value_ptr.* += 1;
    }

    return std.fmt.allocPrint(allocator, "{d}\n", .{answer});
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
