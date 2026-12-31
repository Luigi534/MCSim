import java.io.*;
import java.lang.reflect.*;
import java.nio.*;
import java.nio.file.*;
import java.util.*;
import net.minecraft.commands.arguments.blocks.BlockStateParser;
import net.minecraft.core.*;
import net.minecraft.core.registries.*;
import net.minecraft.resources.Identifier;
import net.minecraft.server.MinecraftServer;
import net.minecraft.server.level.ServerLevel;
import net.minecraft.tags.FluidTags;
import net.minecraft.world.entity.EntityType;
import net.minecraft.world.entity.EntitySpawnReason;
import net.minecraft.world.entity.Mob;
import net.minecraft.world.entity.ai.attributes.Attributes;
import net.minecraft.world.level.EmptyBlockGetter;
import net.minecraft.world.level.block.*;
import net.minecraft.world.level.block.state.BlockState;
import net.minecraft.world.level.gamerules.GameRules;
import net.minecraft.world.level.pathfinder.*;
import net.minecraft.world.phys.AABB;

/** Paths of the game's own mobs through random scenes (paths.py).
 *  in: lines "size sx sy sz", "palette a|b|c", then for each scene "scene mob x y z tx ty tz reach" and a line of sx*sy*sz palette numbers ([y][z][x]).
 *  out: the states of the palette, then for each scene the mob's numbers and the nodes of its path. */
public class Paths {
    static final int APART = 48, ROW = 16, Y0 = 100;

    static Object get(Object o, String field) throws Exception {
        for (Class<?> c = o.getClass(); c != null; c = c.getSuperclass())
            try { Field f = c.getDeclaredField(field); f.setAccessible(true); return f.get(o); } catch (NoSuchFieldException e) { }
        throw new NoSuchFieldException(field);
    }

    public static void main(String[] a) throws Exception {
        MinecraftServer server = Oracle.server();
        ServerLevel level = server.overworld();
        level.getGameRules().set(GameRules.RANDOM_TICK_SPEED, 0, server);
        level.getGameRules().set(GameRules.SPAWN_MOBS, false, server);
        List<String> in = Files.readAllLines(java.nio.file.Path.of(a[0]));
        String[] size = in.get(0).split(" ");
        int sx = Integer.parseInt(size[1]), sy = Integer.parseInt(size[2]), sz = Integer.parseInt(size[3]);
        List<BlockState> palette = new ArrayList<>();
        for (String s : in.get(1).substring(8).split("\\|")) palette.add(BlockStateParser.parseForBlock(level.registryAccess().lookupOrThrow(net.minecraft.core.registries.Registries.BLOCK), s, false).blockState());
        List<String> out = new ArrayList<>();
        // every state a scene can hold once fences and the like have joined: told as it is met
        Map<BlockState, Integer> states = new LinkedHashMap<>();
        states.put(Blocks.AIR.defaultBlockState(), 0);
        Method typeOf = WalkNodeEvaluator.class.getDeclaredMethod("getPathTypeFromState", net.minecraft.world.level.BlockGetter.class, BlockPos.class);
        typeOf.setAccessible(true);
        BlockPos.MutableBlockPos p = new BlockPos.MutableBlockPos();
        for (int k = 0, line = 2; line < in.size(); k++, line += 2) {
            String[] q = in.get(line).split(" ");
            String[] cells = in.get(line + 1).split(" ");
            int ox = k % ROW * APART, oz = k / ROW * APART;
            for (int x = -2; x <= (sx + 31) / 16; x++) for (int z = -2; z <= (sz + 31) / 16; z++) level.getChunk((ox >> 4) + x, (oz >> 4) + z);
            for (int i = 0; i < cells.length; i++) {
                BlockState s = palette.get(Integer.parseInt(cells[i]));
                if (!s.isAir()) level.setBlock(p.set(ox + i % sx, Y0 + i / (sx * sz), oz + i / sx % sz), s, 2 | 16 | 32 | 512);
            }
            for (int i = 0; i < cells.length; i++) {
                p.set(ox + i % sx, Y0 + i / (sx * sz), oz + i / sx % sz);
                BlockState s = level.getBlockState(p);
                if (s.getBlock() instanceof FenceBlock || s.getBlock() instanceof WallBlock || s.getBlock() instanceof IronBarsBlock || s.getBlock() instanceof StairBlock)
                    level.setBlock(p, Block.updateFromNeighbourShapes(s, level, p.immutable()), 2 | 16 | 32 | 512);
            }
            StringBuilder world = new StringBuilder("world");
            for (int i = 0; i < cells.length; i++) {
                BlockState s = level.getBlockState(p.set(ox + i % sx, Y0 + i / (sx * sz), oz + i / sx % sz));
                Integer n = states.get(s);
                if (n == null) {
                    n = states.size(); states.put(s, n);
                    StringBuilder b = new StringBuilder("state " + n + " " + ((PathType) typeOf.invoke(null, level, p)).ordinal() + " "
                        + ((s.isAir() ? 1 : 0) | (s.isSolid() ? 2 : 0) | (s.getFluidState().is(FluidTags.ENTITY_FLOATABLE) ? 4 : 0)));
                    for (AABB box : s.getCollisionShape(EmptyBlockGetter.INSTANCE, BlockPos.ZERO).toAabbs())
                        b.append(" " + box.minX + " " + box.minY + " " + box.minZ + " " + box.maxX + " " + box.maxY + " " + box.maxZ);
                    out.add(b.toString());
                }
                world.append(' ').append(n);
            }
            EntityType<?> kind = BuiltInRegistries.ENTITY_TYPE.getValue(Identifier.parse(q[1]));
            Mob mob = (Mob) kind.create(level, EntitySpawnReason.COMMAND);
            double x = ox + Double.parseDouble(q[2]), y = Y0 + Double.parseDouble(q[3]), z = oz + Double.parseDouble(q[4]);
            mob.snapTo(x, y, z, 0.0F, 0.0F);
            mob.setOnGround(true);
            var navigation = mob.getNavigation();
            var path = navigation.createPath(new BlockPos(ox + Integer.parseInt(q[5]), Y0 + Integer.parseInt(q[6]), oz + Integer.parseInt(q[7])), Integer.parseInt(q[8]));
            Object finder = get(navigation, "pathFinder"), walker = get(navigation, "nodeEvaluator");
            Method longest = net.minecraft.world.entity.ai.navigation.PathNavigation.class.getDeclaredMethod("getMaxPathLength");
            longest.setAccessible(true);
            StringBuilder m = new StringBuilder("mob " + ox + " " + oz + " " + x + " " + y + " " + z + " " + mob.getBbWidth() + " " + mob.getBbHeight() + " " + mob.maxUpStep() + " " + mob.getMaxFallDistance()
                + " " + get(finder, "maxVisitedNodes") + " " + longest.invoke(navigation) + " " + (((NodeEvaluator) walker).canFloat() ? 1 : 0) + " " + (((NodeEvaluator) walker).canPassDoors() ? 1 : 0)
                + " " + (((NodeEvaluator) walker).canOpenDoors() ? 1 : 0) + " " + (((NodeEvaluator) walker).canWalkOverFences() ? 1 : 0));
            for (PathType t : PathType.values()) m.append(" ").append(mob.getPathfindingMalus(t));
            out.add(m.toString());
            out.add(world.toString());
            StringBuilder r = new StringBuilder("path ");
            if (path == null) r.append("none");
            else {
                r.append(path.canReach() ? 1 : 0);
                for (int i = 0; i < path.getNodeCount(); i++) { var node = path.getNode(i); r.append(" " + node.x + " " + node.y + " " + node.z); }
            }
            out.add(r.toString());
            mob.discard();
        }
        Files.write(java.nio.file.Path.of(a[1]), out);
        Runtime.getRuntime().halt(0);
    }
}
