const std = @import("std");

const MOD: i64 = 1_000_000_007;
const INF: i32 = 1_000_000_000;

fn parseInput(allocator: std.mem.Allocator, input: []const u8) !struct { caps: []i64, t: usize } {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const t = try std.fmt.parseInt(usize, it.next().?, 10);
    const caps = try allocator.alloc(i64, n);
    for (caps) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);
    return .{ .caps = caps, .t = t };
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.caps);

    const min_cells = try allocator.alloc(i32, in.t + 1);
    defer allocator.free(min_cells);
    const ways = try allocator.alloc(i64, in.t + 1);
    defer allocator.free(ways);

    for (min_cells) |*v| v.* = INF;
    for (ways) |*v| v.* = 0;
    min_cells[0] = 0; // zero cells reach zero charge
    ways[0] = 1; // the empty combination

    // Capacity on the outside, ascending sum on the inside: each combination
    // is generated once (unordered) and every capacity can be reused.
    for (in.caps) |c| {
        const cap: usize = @intCast(c);
        if (cap == 0 or cap > in.t) continue;

        var s = cap;
        while (s <= in.t) : (s += 1) {
            if (min_cells[s - cap] + 1 < min_cells[s]) {
                min_cells[s] = min_cells[s - cap] + 1;
            }
            ways[s] = @mod(ways[s] + ways[s - cap], MOD);
        }
    }

    if (min_cells[in.t] == INF) return allocator.dupe(u8, "-1 0\n");
    return std.fmt.allocPrint(allocator, "{d} {d}\n", .{ min_cells[in.t], ways[in.t] });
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
