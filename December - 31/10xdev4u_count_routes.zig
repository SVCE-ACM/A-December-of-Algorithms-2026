const std = @import("std");

const MOD: i64 = 1_000_000_007;

const Context = struct {
    locations: []const i64,
    finish: usize,
    memo: []i64,
    width: usize,
};

fn dfs(ctx: *Context, city: usize, fuel: usize) i64 {
    const state = city * ctx.width + fuel;
    if (ctx.memo[state] != -1) return ctx.memo[state];

    var total: i64 = if (city == ctx.finish) 1 else 0;
    for (ctx.locations, 0..) |to_pos, next| {
        if (next == city) continue;
        const diff = @abs(ctx.locations[city] - to_pos);
        if (diff > fuel) continue;
        total = @mod(total + dfs(ctx, next, fuel - @as(usize, @intCast(diff))), MOD);
    }

    ctx.memo[state] = total;
    return total;
}

fn parseInput(allocator: std.mem.Allocator, input: []const u8) !struct { locations: []i64, start: usize, finish: usize, fuel: usize } {
    var it = std.mem.tokenizeAny(u8, input, " \t\r\n");
    const n = try std.fmt.parseInt(usize, it.next().?, 10);
    const locations = try allocator.alloc(i64, n);
    for (locations) |*v| v.* = try std.fmt.parseInt(i64, it.next().?, 10);
    const start = try std.fmt.parseInt(usize, it.next().?, 10);
    const finish = try std.fmt.parseInt(usize, it.next().?, 10);
    const fuel = try std.fmt.parseInt(usize, it.next().?, 10);
    return .{ .locations = locations, .start = start, .finish = finish, .fuel = fuel };
}

// Pure logic: return the program's exact stdout for the given stdin.
// Keep all I/O in main() so tests can call solve() directly.
pub fn solve(allocator: std.mem.Allocator, input: []const u8) ![]u8 {
    const in = try parseInput(allocator, input);
    defer allocator.free(in.locations);

    const width = in.fuel + 1;
    const memo = try allocator.alloc(i64, in.locations.len * width);
    defer allocator.free(memo);
    for (memo) |*v| v.* = -1;

    var ctx = Context{
        .locations = in.locations,
        .finish = in.finish,
        .memo = memo,
        .width = width,
    };
    const answer = dfs(&ctx, in.start, in.fuel);
    return std.fmt.allocPrint(allocator, "{d}\n", .{answer});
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
