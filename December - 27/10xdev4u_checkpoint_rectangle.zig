const std = @import("std");

fn parseInput(allocator: std.mem.Allocator, input: []const u8) !struct { h: []i64, w: []i64, p: usize } {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const p = try std.fmt.parseInt(usize, it.next().?, 10);
    const h = try allocator.alloc(i64, n);
    for (h) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);
    const w = try allocator.alloc(i64, n);
    for (w) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);
    return .{ .h = h, .w = w, .p = p };
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.h);
    defer allocator.free(in.w);

    const n = in.h.len;
    const prefix = try allocator.alloc(i64, n + 1);
    defer allocator.free(prefix);
    prefix[0] = 0;
    for (in.w, 0..) |width, i| prefix[i + 1] = prefix[i] + width;

    const left = try allocator.alloc(usize, n);
    defer allocator.free(left);
    const right = try allocator.alloc(usize, n);
    defer allocator.free(right);

    var stack: std.ArrayListUnmanaged(usize) = .empty;
    defer stack.deinit(allocator);

    // Nearest strictly smaller bar on the left.
    for (in.h, 0..) |height, i| {
        while (stack.items.len > 0 and in.h[stack.items[stack.items.len - 1]] >= height) {
            stack.items.len -= 1;
        }
        left[i] = if (stack.items.len == 0) 0 else stack.items[stack.items.len - 1] + 1;
        try stack.append(allocator, i);
    }

    stack.items.len = 0;
    // Nearest strictly smaller bar on the right.
    var i: usize = n;
    while (i > 0) {
        i -= 1;
        while (stack.items.len > 0 and in.h[stack.items[stack.items.len - 1]] >= in.h[i]) {
            stack.items.len -= 1;
        }
        right[i] = if (stack.items.len == 0) n else stack.items[stack.items.len - 1];
        try stack.append(allocator, i);
    }

    var best: i64 = 0;
    for (in.h, 0..) |height, j| {
        if (left[j] > in.p or in.p > right[j] - 1) continue;
        const width = prefix[right[j]] - prefix[left[j]];
        const area = height * width;
        if (area > best) best = area;
    }

    return std.fmt.allocPrint(allocator, "{d}\n", .{best});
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
