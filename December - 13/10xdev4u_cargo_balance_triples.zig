const std = @import("std");

fn parseInput(allocator: std.mem.Allocator, input: []const u8) ![]i64 {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const a = try allocator.alloc(i64, n);
    for (a) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);
    return a;
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const a = try parseInput(allocator, input);
    defer allocator.free(a);

    std.mem.sort(i64, a, {}, std.sort.asc(i64));

    var count: usize = 0;
    if (a.len < 3) return std.fmt.allocPrint(allocator, "{d}\n", .{count});

    var i: usize = 0;
    while (i + 2 < a.len) : (i += 1) {
        // A triple with this first value was already counted at the earlier i.
        if (i > 0 and a[i] == a[i - 1]) continue;

        var l = i + 1;
        var r = a.len - 1;
        while (l < r) {
            const sum = a[i] + a[l] + a[r];
            if (sum == 0) {
                count += 1;
                l += 1;
                r -= 1;
                // Equal offsets are interchangeable, so skip repeats.
                while (l < r and a[l] == a[l - 1]) l += 1;
                while (l < r and a[r] == a[r + 1]) r -= 1;
            } else if (sum < 0) {
                l += 1;
            } else {
                r -= 1;
            }
        }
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
