const std = @import("std");

// The whole first line is the password - it may contain spaces.
fn parseInput(input: []const u8) []const u8 {
    var end = std.mem.indexOfScalar(u8, input, '\n') orelse input.len;
    if (end > 0 and input[end - 1] == '\r') end -= 1;
    return input[0..end];
}

fn isAlphaNum(c: u8) bool {
    return (c >= 'a' and c <= 'z') or
        (c >= 'A' and c <= 'Z') or
        (c >= '0' and c <= '9');
}

fn lower(c: u8) u8 {
    return if (c >= 'A' and c <= 'Z') c + 32 else c;
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const s = parseInput(input);

    var left: usize = 0;
    var right: usize = s.len; // exclusive, so no underflow

    while (left < right) {
        while (left < right and !isAlphaNum(s[left])) left += 1;
        while (left < right and !isAlphaNum(s[right - 1])) right -= 1;

        if (left < right) {
            if (lower(s[left]) != lower(s[right - 1])) {
                return allocator.dupe(u8, "false\n");
            }
            left += 1;
            right -= 1;
        }
    }

    return allocator.dupe(u8, "true\n");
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
