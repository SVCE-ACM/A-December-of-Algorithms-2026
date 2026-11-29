const std = @import("std");

const Edge = struct { a: usize, b: usize };

fn orderUsize(_: void, a: usize, b: usize) std.math.Order {
    return std.math.order(a, b);
}

fn parseInput(allocator: std.mem.Allocator, input: []const u8) !struct { edges: []Edge, n: usize } {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const m = try std.fmt.parseInt(usize, it.next().?, 10);
    const edges = try allocator.alloc(Edge, m);
    for (edges) |*e| {
        e.a = try std.fmt.parseInt(usize, it.next().?, 10);
        e.b = try std.fmt.parseInt(usize, it.next().?, 10);
    }
    return .{ .edges = edges, .n = n };
}

fn formatOrder(allocator: std.mem.Allocator, order: []const usize) ![]u8 {
    var buf: std.ArrayListUnmanaged(u8) = .empty;
    for (order, 0..) |v, i| {
        if (i > 0) try buf.append(allocator, ' ');
        var tmp: [32]u8 = undefined;
        try buf.appendSlice(allocator, try std.fmt.bufPrint(&tmp, "{d}", .{v}));
    }
    try buf.append(allocator, '\n');
    return buf.toOwnedSlice(allocator);
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.edges);

    var adj = try allocator.alloc(std.ArrayListUnmanaged(usize), in.n);
    defer allocator.free(adj);
    for (adj) |*list| list.* = .empty;
    defer for (adj) |*list| list.deinit(allocator);

    const indegree = try allocator.alloc(usize, in.n);
    defer allocator.free(indegree);
    for (indegree) |*v| v.* = 0;

    for (in.edges) |e| {
        try adj[e.a].append(allocator, e.b);
        indegree[e.b] += 1;
    }

    var ready = std.PriorityQueue(usize, void, orderUsize).initContext({});
    defer ready.deinit(allocator);
    for (indegree, 0..) |d, i| {
        if (d == 0) try ready.push(allocator, i);
    }

    var order: std.ArrayListUnmanaged(usize) = .empty;
    defer order.deinit(allocator);

    while (ready.pop()) |module| {
        try order.append(allocator, module);
        for (adj[module].items) |next| {
            indegree[next] -= 1;
            if (indegree[next] == 0) try ready.push(allocator, next);
        }
    }

    if (order.items.len != in.n) return allocator.dupe(u8, "-1\n");
    return formatOrder(allocator, order.items);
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
