const std = @import("std");

fn parseInput(allocator: std.mem.Allocator, input: []const u8) !struct { grid: []i8, m: usize, n: usize } {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const m = try std.fmt.parseInt(usize, it.next().?, 10);
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const grid = try allocator.alloc(i8, m * n);
    for (grid) |*v| {
        const x = try std.fmt.parseInt(i32, it.next().?, 10);
        v.* = @intCast(x);
    }
    return .{ .grid = grid, .m = m, .n = n };
}

fn walk(grid: []i8, m: usize, n: usize, idx: usize, left: usize) usize {
    if (grid[idx] == 2) return if (left == 0) 1 else 0;

    var total: usize = 0;
    const r = idx / n;
    const c = idx % n;

    const neighbours = [_]struct { ok: bool, idx: usize }{
        .{ .ok = r > 0, .idx = if (r > 0) idx - n else 0 },
        .{ .ok = r + 1 < m, .idx = if (r + 1 < m) idx + n else 0 },
        .{ .ok = c > 0, .idx = if (c > 0) idx - 1 else 0 },
        .{ .ok = c + 1 < n, .idx = if (c + 1 < n) idx + 1 else 0 },
    };

    for (neighbours) |nb| {
        if (!nb.ok or grid[nb.idx] == -1) continue;
        const old = grid[nb.idx];
        if (old != 2) grid[nb.idx] = -1; // mark visited, but keep the end identifiable
        total += walk(grid, m, n, nb.idx, left - 1);
        grid[nb.idx] = old; // restore
    }
    return total;
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.grid);

    var start: usize = 0;
    var left: usize = 1; // the end cell must be the last one entered
    for (in.grid, 0..) |v, idx| {
        if (v == 1) start = idx;
        if (v == 0) left += 1;
    }

    in.grid[start] = -1; // mark start as visited
    const answer = walk(in.grid, in.m, in.n, start, left);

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
