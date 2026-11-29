const std = @import("std");

const Node = struct { value: i64, left: usize = std.math.maxInt(usize), right: usize = std.math.maxInt(usize) };

fn parseTokens(allocator: std.mem.Allocator, input: []const u8) ![]i64 {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const tokens = try allocator.alloc(i64, n);
    for (tokens) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);
    return tokens;
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const tokens = try parseTokens(allocator, input);
    defer allocator.free(tokens);

    var nodes: std.ArrayListUnmanaged(Node) = .empty;
    defer nodes.deinit(allocator);

    var queue: std.ArrayListUnmanaged(usize) = .empty;
    defer queue.deinit(allocator);

    try nodes.append(allocator, .{ .value = tokens[0] });
    try queue.append(allocator, 0);

    var t: usize = 1;
    var head: usize = 0;
    while (head < queue.items.len and t < tokens.len) {
        const current = queue.items[head];
        head += 1;

        if (t < tokens.len) {
            const value = tokens[t];
            t += 1;
            if (value != -1) {
                const idx = nodes.items.len;
                try nodes.append(allocator, .{ .value = value });
                nodes.items[current].left = idx;
                try queue.append(allocator, idx);
            }
        }
        if (t < tokens.len) {
            const value = tokens[t];
            t += 1;
            if (value != -1) {
                const idx = nodes.items.len;
                try nodes.append(allocator, .{ .value = value });
                nodes.items[current].right = idx;
                try queue.append(allocator, idx);
            }
        }
    }

    const gain = try allocator.alloc(i64, nodes.items.len);
    defer allocator.free(gain);
    for (gain) |*v| v.* = 0;

    var best: i64 = std.math.minInt(i64);

    // Reverse preorder visits children before their parent.
    var i: usize = queue.items.len;
    while (i > 0) {
        i -= 1;
        const idx = queue.items[i];
        const node = nodes.items[idx];
        const left_gain = if (node.left == std.math.maxInt(usize)) 0 else @max(0, gain[node.left]);
        const right_gain = if (node.right == std.math.maxInt(usize)) 0 else @max(0, gain[node.right]);
        const through = node.value + left_gain + right_gain;
        if (through > best) best = through;
        gain[idx] = node.value + @max(left_gain, right_gain);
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
