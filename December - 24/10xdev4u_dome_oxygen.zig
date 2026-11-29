const std = @import("std");

const Cell = struct { level: i64, idx: usize };

fn lessCell(_: void, a: Cell, b: Cell) std.math.Order {
    return std.math.order(a.level, b.level);
}

fn parseInput(allocator: std.mem.Allocator, input: []const u8) !struct { grid: []i64, m: usize, n: usize } {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const m = try std.fmt.parseInt(usize, it.next().?, 10);
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const grid = try allocator.alloc(i64, m * n);
    for (grid) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);
    return .{ .grid = grid, .m = m, .n = n };
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.grid);

    const visited = try allocator.alloc(bool, in.grid.len);
    defer allocator.free(visited);
    for (visited) |*v| v.* = false;

    var heap = std.PriorityQueue(Cell, void, lessCell).initContext({});
    defer heap.deinit(allocator);

    // Every boundary cell is a leak point at its own height.
    for (0..in.m) |r| {
        for (0..in.n) |c| {
            if (r != 0 and r + 1 != in.m and c != 0 and c + 1 != in.n) continue;
            const idx = r * in.n + c;
            visited[idx] = true;
            try heap.push(allocator, .{ .level = in.grid[idx], .idx = idx });
        }
    }

    var trapped: i64 = 0;
    while (heap.pop()) |cur| {
        const r = cur.idx / in.n;
        const c = cur.idx % in.n;

        const neighbours = [_]struct { ok: bool, idx: usize }{
            .{ .ok = r > 0, .idx = if (r > 0) cur.idx - in.n else 0 },
            .{ .ok = r + 1 < in.m, .idx = if (r + 1 < in.m) cur.idx + in.n else 0 },
            .{ .ok = c > 0, .idx = if (c > 0) cur.idx - 1 else 0 },
            .{ .ok = c + 1 < in.n, .idx = if (c + 1 < in.n) cur.idx + 1 else 0 },
        };

        for (neighbours) |nb| {
            if (!nb.ok or visited[nb.idx]) continue;
            visited[nb.idx] = true;

            if (in.grid[nb.idx] < cur.level) {
                trapped += cur.level - in.grid[nb.idx];
                try heap.push(allocator, .{ .level = cur.level, .idx = nb.idx });
            } else {
                try heap.push(allocator, .{ .level = in.grid[nb.idx], .idx = nb.idx });
            }
        }
    }

    return std.fmt.allocPrint(allocator, "{d}\n", .{trapped});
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
