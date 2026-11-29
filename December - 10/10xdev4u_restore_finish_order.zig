const std = @import("std");

fn parseInput(allocator: std.mem.Allocator, input: []const u8) !struct { order: []i64, friends: []i64 } {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const m = try std.fmt.parseInt(usize, it.next().?, 10);

    const order = try allocator.alloc(i64, n);
    for (order) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);

    const friends = try allocator.alloc(i64, m);
    for (friends) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);

    return .{ .order = order, .friends = friends };
}

fn formatList(allocator: std.mem.Allocator, values: []const i64) ![]u8 {
    if (values.len == 0) return allocator.dupe(u8, "\n");
    var buf: std.ArrayListUnmanaged(u8) = .empty;
    for (values, 0..) |v, i| {
        if (i > 0) try buf.append(allocator, ' ');
        var tmp: [32]u8 = undefined;
        try buf.appendSlice(allocator, try std.fmt.bufPrint(&tmp, "{d}", .{v}));
    }
    try buf.append(allocator, '\n');
    return buf.toOwnedSlice(allocator);
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.order);
    defer allocator.free(in.friends);

    var friends_set: std.AutoHashMapUnmanaged(i64, void) = .empty;
    defer friends_set.deinit(allocator);
    for (in.friends) |f| try friends_set.put(allocator, f, {});

    var result: std.ArrayListUnmanaged(i64) = .empty;
    defer result.deinit(allocator);
    for (in.order) |v| {
        if (friends_set.contains(v)) try result.append(allocator, v);
    }

    return formatList(allocator, result.items);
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
