const std = @import("std");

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

fn pushIf(grid: []u8, stack: *std.ArrayListUnmanaged(usize), allocator: std.mem.Allocator, idx: usize) !void {
    if (grid[idx] == 1) {
        grid[idx] = 0; // mark on push so the same cell never enters twice
        try stack.append(allocator, idx);
    }
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.grid);

    var stack: std.ArrayListUnmanaged(usize) = .empty;
    defer stack.deinit(allocator);

    var fields: usize = 0;
    var largest: usize = 0;

    for (in.grid, 0..) |cell, idx| {
        if (cell == 0) continue;

        fields += 1;
        var area: usize = 0;
        in.grid[idx] = 0;
        try stack.append(allocator, idx);

        while (stack.items.len > 0) {
            const last = stack.items.len - 1;
            const cur = stack.items[last];
            stack.items.len = last;
            area += 1;

            const r = cur / in.n;
            const c = cur % in.n;

            if (r > 0) try pushIf(in.grid, &stack, allocator, cur - in.n);
            if (r + 1 < in.m) try pushIf(in.grid, &stack, allocator, cur + in.n);
            if (c > 0) try pushIf(in.grid, &stack, allocator, cur - 1);
            if (c + 1 < in.n) try pushIf(in.grid, &stack, allocator, cur + 1);
        }

        if (area > largest) largest = area;
    }

    return std.fmt.allocPrint(allocator, "{d} {d}\n", .{ fields, largest });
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
