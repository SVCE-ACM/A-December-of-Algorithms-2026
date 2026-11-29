const std = @import("std");

fn parseInput(allocator: std.mem.Allocator, input: []const u8) !struct { points: []i32, target: i32 } {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const points = try allocator.alloc(i32, n);
    for (points) |*p| p.* = try std.fmt.parseInt(i32, it.next().?, 10);
    const target = try std.fmt.parseInt(i32, it.next().?, 10);
    return .{ .points = points, .target = target };
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.points);
    var freq: std.AutoHashMapUnmanaged(i32, usize) = .empty;
    defer freq.deinit(allocator);
    var count: usize = 0;

    for (in.points, 0..) |v, j| {
        if (j >= 2) {
            const gop = try freq.getOrPut(allocator, in.points[j - 2]);
            if (!gop.found_existing) gop.value_ptr.* = 0;
            gop.value_ptr.* += 1;
        }
        count += freq.get(in.target - v) orelse 0;
    }
    return std.fmt.allocPrint(allocator, "{d}\n", .{count});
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
