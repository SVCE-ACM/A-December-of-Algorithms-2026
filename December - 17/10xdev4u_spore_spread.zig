const std = @import("std");

const Node = struct { idx: usize, time: i32 };

fn parseInput(allocator: std.mem.Allocator, input: []const u8) !struct { grid: []u8, m: usize, n: usize } {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const m = try std.fmt.parseInt(usize, it.next().?, 10);
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const grid = try allocator.alloc(u8, m * n);
    for (grid) |*v| {
        const x = try std.fmt.parseInt(i32, it.next().?, 10);
        v.* = @intCast(x);
    }
    return .{ .grid = grid, .m = m, .n = n };
}

fn infect(grid: []u8, queue: *std.ArrayListUnmanaged(Node), allocator: std.mem.Allocator, idx: usize, time: i32) !bool {
    if (grid[idx] == 1) {
        grid[idx] = 2;
        try queue.append(allocator, .{ .idx = idx, .time = time });
        return true;
    }
    return false;
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.grid);

    var queue: std.ArrayListUnmanaged(Node) = .empty;
    defer queue.deinit(allocator);

    for (in.grid, 0..) |v, idx| {
        if (v == 2) try queue.append(allocator, .{ .idx = idx, .time = 0 });
    }

    var minutes: i32 = 0;
    var head: usize = 0;
    while (head < queue.items.len) {
        const cur = queue.items[head];
        head += 1;
        const next_time = cur.time + 1;

        const r = cur.idx / in.n;
        const c = cur.idx % in.n;

        if (r > 0) {
            if (try infect(in.grid, &queue, allocator, cur.idx - in.n, next_time)) minutes = next_time;
        }
        if (r + 1 < in.m) {
            if (try infect(in.grid, &queue, allocator, cur.idx + in.n, next_time)) minutes = next_time;
        }
        if (c > 0) {
            if (try infect(in.grid, &queue, allocator, cur.idx - 1, next_time)) minutes = next_time;
        }
        if (c + 1 < in.n) {
            if (try infect(in.grid, &queue, allocator, cur.idx + 1, next_time)) minutes = next_time;
        }
    }

    for (in.grid) |v| {
        if (v == 1) return allocator.dupe(u8, "-1\n");
    }
    return std.fmt.allocPrint(allocator, "{d}\n", .{minutes});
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
