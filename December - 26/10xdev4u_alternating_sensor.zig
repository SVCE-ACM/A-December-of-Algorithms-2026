const std = @import("std");

const MOD: i64 = 1_000_000_007;

fn parseInput(allocator: std.mem.Allocator, input: []const u8) !struct { start: []const u8, target: []const u8, words: [][]const u8 } {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const start = it.next().?;
    const target = it.next().?;
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const words = try allocator.alloc([]const u8, n);
    for (words) |*w| w.* = it.next().?;
    return .{ .start = start, .target = target, .words = words };
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.words);

    const length = in.start.len;
    if (length != in.target.len) return allocator.dupe(u8, "-1 0\n");

    var index: std.StringHashMapUnmanaged(usize) = .empty;
    defer index.deinit(allocator);

    var words: std.ArrayListUnmanaged([]const u8) = .empty;
    defer words.deinit(allocator);
    for (in.words) |w| {
        try index.put(allocator, w, words.items.len);
        try words.append(allocator, w);
    }

    const target_idx = index.get(in.target) orelse return allocator.dupe(u8, "-1 0\n");

    var start_idx: usize = undefined;
    if (index.get(in.start)) |idx| {
        start_idx = idx;
    } else {
        start_idx = words.items.len;
        try index.put(allocator, in.start, start_idx);
        try words.append(allocator, in.start);
    }

    const width = length + 1; // last changed position, mapped from -1..L-1 to 0..L
    const total = words.items.len * width;
    const dist = try allocator.alloc(i32, total);
    defer allocator.free(dist);
    const ways = try allocator.alloc(i64, total);
    defer allocator.free(ways);
    for (dist) |*v| v.* = -1;
    for (ways) |*v| v.* = 0;

    var queue: std.ArrayListUnmanaged(usize) = .empty;
    defer queue.deinit(allocator);

    const first = start_idx * width + 0; // no previous changed position
    dist[first] = 0;
    ways[first] = 1;
    try queue.append(allocator, first);

    var head: usize = 0;
    while (head < queue.items.len) {
        const state = queue.items[head];
        head += 1;

        const word_idx = state / width;
        const last = state % width;
        const word = words.items[word_idx];
        const next_dist = dist[state] + 1;

        var pos: usize = 0;
        while (pos < length) : (pos += 1) {
            if (pos + 1 == last) continue; // cannot repeat the previous position

            var candidate: [32]u8 = undefined;
            @memcpy(candidate[0..length], word);
            var ch: u8 = 'a';
            while (ch <= 'z') : (ch += 1) {
                if (ch == word[pos]) continue;
                candidate[pos] = ch;
                const next_idx = index.get(candidate[0..length]) orelse continue;
                const next_state = next_idx * width + (pos + 1);

                if (dist[next_state] == -1) {
                    dist[next_state] = next_dist;
                    ways[next_state] = ways[state];
                    try queue.append(allocator, next_state);
                } else if (dist[next_state] == next_dist) {
                    ways[next_state] = @mod(ways[next_state] + ways[state], MOD);
                }
            }
        }
    }

    var best: i32 = std.math.maxInt(i32);
    var count: i64 = 0;
    var last_slot: usize = 0;
    while (last_slot < width) : (last_slot += 1) {
        const state = target_idx * width + last_slot;
        if (dist[state] == -1) continue;
        if (dist[state] < best) {
            best = dist[state];
            count = ways[state];
        } else if (dist[state] == best) {
            count = @mod(count + ways[state], MOD);
        }
    }

    if (best == std.math.maxInt(i32)) return allocator.dupe(u8, "-1 0\n");
    return std.fmt.allocPrint(allocator, "{d} {d}\n", .{ best, count });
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
