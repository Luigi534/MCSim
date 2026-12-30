import java.lang.reflect.*;
import java.nio.file.*;
import java.util.*;
import net.minecraft.SharedConstants;
import net.minecraft.core.*;
import net.minecraft.core.registries.BuiltInRegistries;
import net.minecraft.server.Bootstrap;
import net.minecraft.world.level.*;
import net.minecraft.world.level.block.*;
import net.minecraft.world.level.block.state.*;
import net.minecraft.world.level.block.state.properties.Property;
import net.minecraft.world.level.levelgen.Heightmap;
import net.minecraft.world.level.material.*;
import net.minecraft.world.phys.shapes.*;

/** Every block state of the game: its properties, and what world generation asks of it. args: unused, answers.
 *  block|name|first state|default state|classes|property=values;...|ignite odds,burn odds      then one line of flags (hex) for its states, see tools/compile_states.py */
public class States {
    @SuppressWarnings({"unchecked", "rawtypes"})
    static String values(Property p) { StringBuilder b = new StringBuilder(p.getName() + "="); String c = ""; for (Object v : p.getPossibleValues()) { b.append(c).append(p.getName((Comparable) v)); c = ","; } return b.toString(); }

    static long flags(BlockState s) {
        var w = EmptyBlockGetter.INSTANCE;
        var o = BlockPos.ZERO;
        FluidState f = s.getFluidState();
        VoxelShape hit = s.getCollisionShape(w, o), support = s.getBlockSupportShape(w, o);
        boolean[] b = new boolean[52];
        b[0] = s.isAir(); b[1] = s.isSolid(); b[2] = s.isCollisionShapeFullBlock(w, o); b[3] = s.canBeReplaced(); b[4] = s.liquid();
        b[5] = f.is(Fluids.WATER); b[6] = f.is(Fluids.LAVA); b[7] = f.isSource(); b[8] = !f.isEmpty() && f.getAmount() == 8;
        b[9] = s.getBlock() instanceof LiquidBlock;
        b[10] = Heightmap.Types.OCEAN_FLOOR.isOpaque().test(s); b[11] = Heightmap.Types.WORLD_SURFACE.isOpaque().test(s);
        b[12] = Heightmap.Types.MOTION_BLOCKING.isOpaque().test(s); b[13] = Heightmap.Types.MOTION_BLOCKING_NO_LEAVES.isOpaque().test(s);
        b[14] = !hit.getFaceShape(Direction.UP).isEmpty();
        for (Direction d : Direction.values()) {
            int i = d.ordinal();
            b[16 + i] = s.isFaceSturdy(w, o, d); b[22 + i] = s.isFaceSturdy(w, o, d, SupportType.CENTER);
            b[28 + i] = Block.isFaceFull(support, d) || Block.isFaceFull(hit, d);
            VoxelShape hides = s.getFaceOcclusionShape(d);
            b[34 + i] = hides != net.minecraft.world.phys.shapes.Shapes.empty() && Block.isShapeFullBlock(hides);
        }
        for (Direction d : Direction.values()) b[42 + d.ordinal()] = Block.isFaceFull(hit, d);
        b[40] = s.isRandomlyTicking(); b[41] = s.isSolidRender(); b[48] = s.isFaceSturdy(w, o, Direction.UP, SupportType.RIGID); b[49] = s.hasBlockEntity();
        b[50] = f.is(net.minecraft.tags.FluidTags.WATER); b[51] = f.is(net.minecraft.tags.FluidTags.LAVA);
        long v = 0;
        for (int i = 0; i < b.length; i++) if (b[i]) v |= 1L << i;
        return v | (long) s.getLightEmission() << 52 | (long) s.getLightDampening() << 56;
    }

    @SuppressWarnings("unchecked")
    public static void main(String[] a) throws Exception {
        SharedConstants.tryDetectVersion();
        Bootstrap.bootStrap();
        Path jar = Path.of(a[1]);
        List<String> out = new ArrayList<>();
        // heights ask for tags, which only a loaded data pack has
        World.server(0, false);
        var ignite = FireBlock.class.getDeclaredField("igniteOdds"); var burn = FireBlock.class.getDeclaredField("burnOdds");
        ignite.setAccessible(true); burn.setAccessible(true);
        var lights = (it.unimi.dsi.fastutil.objects.Object2IntMap<Block>) ignite.get(Blocks.FIRE); var eats = (it.unimi.dsi.fastutil.objects.Object2IntMap<Block>) burn.get(Blocks.FIRE);
        for (Block b : BuiltInRegistries.BLOCK) {
            StringBuilder kinds = new StringBuilder(), props = new StringBuilder(), flags = new StringBuilder();
            for (Class<?> c = b.getClass(); c != Block.class && c != null; c = c.getSuperclass()) kinds.append(kinds.isEmpty() ? "" : ",").append(c.getSimpleName());
            for (Property<?> p : b.getStateDefinition().getProperties()) props.append(props.isEmpty() ? "" : ";").append(values(p));
            var states = b.getStateDefinition().getPossibleStates();
            for (BlockState s : states) flags.append(flags.isEmpty() ? "" : " ").append(Long.toHexString(flags(s)));
            for (int i = 0; i < states.size(); i++) if (Block.getId(states.get(i)) != Block.getId(states.get(0)) + i) throw new IllegalStateException("states out of order: " + b);
            out.add("block|" + BuiltInRegistries.BLOCK.getKey(b).getPath() + "|" + Block.getId(states.get(0)) + "|" + Block.getId(b.defaultBlockState()) + "|" + kinds + "|" + props + "|" + lights.getInt(b) + "," + eats.getInt(b));
            out.add(flags.toString());
        }
        Files.write(jar, out);
        System.out.flush();
        Runtime.getRuntime().halt(0);
    }
}
