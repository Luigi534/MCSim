import java.lang.reflect.*;
import java.nio.*;
import java.nio.channels.FileChannel;
import java.nio.file.*;
import java.util.*;
import net.minecraft.commands.arguments.blocks.BlockStateParser;
import net.minecraft.core.*;
import net.minecraft.core.registries.Registries;
import net.minecraft.server.MinecraftServer;
import net.minecraft.server.level.ServerLevel;
import net.minecraft.world.level.ChunkPos;
import net.minecraft.world.level.block.*;
import net.minecraft.world.level.block.state.BlockState;
import net.minecraft.world.level.gamerules.GameRules;

/** Worlds in a row that change by themselves (flow.py): all their blocks after every tick of a real server. */
public class Flow {
    static final int APART = 32, ROW = 16, Y0 = 100;

    public static void main(String[] a) throws Exception {
        MinecraftServer server = Oracle.server();
        ServerLevel level = server.overworld();
        level.getGameRules().set(GameRules.RANDOM_TICK_SPEED, 0, server);
        level.getGameRules().set(GameRules.SPAWN_MOBS, false, server);
        level.getGameRules().set(GameRules.BLOCK_DROPS, false, server);    // a dropped item that catches fire in lava melts powder snow, on a throw of the die
        ByteBuffer in = ByteBuffer.wrap(Files.readAllBytes(Path.of(a[0]))).order(ByteOrder.LITTLE_ENDIAN);
        int n = in.getInt(), ticks = in.getInt(), sx = in.getInt(), sy = in.getInt(), sz = in.getInt(), per = in.getInt();
        byte[] text = new byte[in.getInt()];
        in.get(text);
        List<BlockState> states = new ArrayList<>();
        for (String s : new String(text, "UTF-8").split("\n")) states.add(BlockStateParser.parseForBlock(level.registryAccess().lookupOrThrow(Registries.BLOCK), s, false).blockState());
        int wide = ROW * APART / 16, deep = (n + ROW - 1) / ROW * APART / 16;
        for (int x = 0; x < wide; x++) for (int z = 0; z < deep; z++) level.setChunkForced(x, z, true);
        Field check = net.minecraft.world.ticks.LevelTicks.class.getDeclaredField("tickCheck");  // our chunks always tick, whatever the server thinks of them
        check.setAccessible(true);
        java.util.function.LongPredicate always = c -> true;
        check.set(level.getBlockTicks(), always);
        check.set(level.getFluidTicks(), always);
        for (int x = 0; x < wide; x++) for (int z = 0; z < deep; z++) level.getChunk(x, z);
        int size = sx * sy * sz;
        BlockPos.MutableBlockPos p = new BlockPos.MutableBlockPos();
        short[][] scenes = new short[n][size];
        for (int k = 0; k < n; k++) { in.asShortBuffer().get(scenes[k]); in.position(in.position() + size * 2); }
        int[] edits = new int[n * per * 5];
        in.asIntBuffer().get(edits);
        for (int pass = 0; pass < 2; pass++) for (int k = 0; k < n; k++) for (int i = 0; i < size; i++) {
            at(p, k, i % sx, i / (sx * sz), i / sx % sz);
            BlockState s = states.get(scenes[k][i]);
            if (pass == 0) { if (!s.isAir()) level.setBlock(p, s, 2 | 16 | 32 | 512); }
            else if (s.getBlock() instanceof FenceBlock || s.getBlock() instanceof WallBlock || s.getBlock() instanceof IronBarsBlock || s.getBlock() instanceof StairBlock)
                level.setBlock(p, Block.updateFromNeighbourShapes(level.getBlockState(p), level, p.immutable()), 2 | 16 | 32 | 512);
        }
        var all = new net.minecraft.world.level.levelgen.structure.BoundingBox(-16, Y0 - 1, -16, wide * 16 + 16, Y0 + sy, deep * 16 + 16);
        level.getBlockTicks().clearArea(all);  // laying the scene asked for some
        level.getFluidTicks().clearArea(all);
        Map<BlockState, Integer> seen = new LinkedHashMap<>();
        ByteBuffer out = ByteBuffer.allocate(n * ticks * size * 2).order(ByteOrder.LITTLE_ENDIAN);
        long before = level.getGameTime();
        for (int t = 0; t < ticks; t++) {
            for (int k = 0; k < n; k++) for (int i = 0; i < per; i++) {
                int e = (k * per + i) * 5;
                if (edits[e] == t) level.setBlockAndUpdate(at(p, k, edits[e + 1], edits[e + 2], edits[e + 3]).immutable(), states.get(edits[e + 4]));
            }
            level.tick(() -> true);
            for (int k = 0; k < n; k++) for (int i = 0; i < size; i++)
                out.putShort((k * ticks + t) * size * 2 + i * 2, (short) (int) seen.computeIfAbsent(level.getBlockState(at(p, k, i % sx, i / (sx * sz), i / sx % sz)), s -> seen.size()));
        }
        if (level.getGameTime() != before + ticks) throw new IllegalStateException("time went " + (level.getGameTime() - before));
        StringBuilder names = new StringBuilder();
        for (BlockState s : seen.keySet()) names.append(BlockStateParser.serialize(s)).append('\n');
        Files.writeString(Path.of(a[1] + ".names"), names);
        try (FileChannel c = FileChannel.open(Path.of(a[1]), StandardOpenOption.CREATE, StandardOpenOption.WRITE, StandardOpenOption.TRUNCATE_EXISTING)) { while (out.hasRemaining()) c.write(out); }
        System.out.flush();
        Runtime.getRuntime().halt(0);
    }
    static BlockPos.MutableBlockPos at(BlockPos.MutableBlockPos p, int k, int x, int y, int z) { return p.set(k % ROW * APART + x, Y0 + y, k / ROW * APART + z); }
}
