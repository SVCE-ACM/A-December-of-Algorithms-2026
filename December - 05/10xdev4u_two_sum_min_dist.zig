const std = @import("std");

fn parseInput(allocator: std.mem.Allocator, input: []const u8) !struct { a: []i64, target: i64, d: usize } {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const target = try std.fmt.parseInt(i64, it.next().?, 10);
    const d = try std.fmt.parseInt(usize, it.next().?, 10);

    const a = try allocator.alloc(i64, n);
    for (a) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);
    return .{ .a = a, .target = target, .d = d };
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.a);

    var seen: std.AutoHashMapUnmanaged(i64, usize) = .empty;
    defer seen.deinit(allocator);

    for (in.a, 0..) |v, j| {
        if (j >= in.d) {
            const eligible = j - in.d;
            const gop = try seen.getOrPut(allocator, in.a[eligible]);
            if (!gop.found_existing) {
                gop.value_ptr.* = eligible;
            }
        }

        const needed = in.target - v;
        if (seen.get(needed)) |i| {
            return std.fmt.allocPrint(allocator, "{d} {d}\n", .{ i, j });
        }
    }

    return std.fmt.allocPrint(allocator, "-1 -1\n", .{});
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
