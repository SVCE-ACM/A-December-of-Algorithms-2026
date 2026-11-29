const std = @import("std");

const Interval = struct { l: i64, r: i64 };

fn lessInterval(_: void, a: Interval, b: Interval) bool {
    if (a.l != b.l) return a.l < b.l;
    return a.r < b.r;
}

fn parseInput(allocator: std.mem.Allocator, input: []const u8) ![]Interval {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const intervals = try allocator.alloc(Interval, n);
    for (intervals) |*v| {
        v.l = try std.fmt.parseInt(i64, it.next().?, 10);
        v.r = try std.fmt.parseInt(i64, it.next().?, 10);
    }
    return intervals;
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const intervals = try parseInput(allocator, input);
    defer allocator.free(intervals);

    std.mem.sort(Interval, intervals, {}, lessInterval);

    var merged: std.ArrayListUnmanaged(Interval) = .empty;
    defer merged.deinit(allocator);

    for (intervals) |current| {
        if (merged.items.len == 0) {
            try merged.append(allocator, current);
            continue;
        }
        var last = &merged.items[merged.items.len - 1];
        // Closed intervals overlap when the next start is <= the current end.
        if (current.l <= last.r) {
            if (current.r > last.r) last.r = current.r;
        } else {
            try merged.append(allocator, current);
        }
    }

    var covered: i64 = 0;
    for (merged.items) |interval| covered += interval.r - interval.l + 1;

    return std.fmt.allocPrint(allocator, "{d} {d}\n", .{ merged.items.len, covered });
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
