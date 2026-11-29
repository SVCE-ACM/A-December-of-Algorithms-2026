const std = @import("std");

fn parseInput(allocator: std.mem.Allocator, input: []const u8) !struct { a: []i64 } {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const a = try allocator.alloc(i64, n);
    for (a) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);
    return .{ .a = a };
}

const State = enum { need_up, rising, falling, done };

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.a);
    const a = in.a;

    if (a.len < 4) return std.fmt.allocPrint(allocator, "false\n", .{});

    var state: State = .need_up;
    var k: usize = 0;
    while (k + 1 < a.len) : (k += 1) {
        const x = a[k];
        const y = a[k + 1];

        if (x == y) return std.fmt.allocPrint(allocator, "false\n", .{});

        if (x < y) {
            // going up
            state = switch (state) {
                .need_up => .rising,
                .rising, .done => state,
                .falling => .done,
            };
        } else {
            // going down
            switch (state) {
                .need_up, .done => return std.fmt.allocPrint(allocator, "false\n", .{}),
                .rising => state = .falling,
                .falling => {},
            }
        }
    }

    return std.fmt.allocPrint(allocator, "{s}\n", .{if (state == .done) "true" else "false"});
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
