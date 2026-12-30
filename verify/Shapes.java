import java.nio.file.*;
import java.util.*;
import net.minecraft.SharedConstants;
import net.minecraft.core.*;
import net.minecraft.core.registries.BuiltInRegistries;
import net.minecraft.server.Bootstrap;
import net.minecraft.world.level.EmptyBlockGetter;
import net.minecraft.world.level.block.*;
import net.minecraft.world.level.material.Fluids;
import net.minecraft.world.level.block.state.BlockState;
import net.minecraft.world.phys.AABB;

/** Every state of every block of the game: its collision boxes and what a body feels of it. args: unused, answers. */
public class Shapes {
    public static void main(String[] a) throws Exception {
        SharedConstants.tryDetectVersion();
        Bootstrap.bootStrap();
        try (var w = Files.newBufferedWriter(Path.of(a[1]))) {
            for (Block b : BuiltInRegistries.BLOCK) {
                String name = BuiltInRegistries.BLOCK.getKey(b).getPath();
                for (BlockState s : b.getStateDefinition().getPossibleStates()) {
                    StringBuilder t = new StringBuilder(name).append('|');
                    s.getValues().forEach(v -> t.append(v.property().getName()).append('=').append(v.valueName()).append(','));
                    t.append('|').append(s == b.defaultBlockState() ? 1 : 0).append('|');
                    try {
                        for (AABB x : s.getCollisionShape(EmptyBlockGetter.INSTANCE, BlockPos.ZERO).toAabbs())
                            t.append(x.minX + " " + x.minY + " " + x.minZ + " " + x.maxX + " " + x.maxY + " " + x.maxZ + ";");
                    } catch (Throwable e) { t.append("?"); }
                    boolean chokes = false;
                    try { chokes = s.isSuffocating(EmptyBlockGetter.INSTANCE, BlockPos.ZERO); } catch (Throwable e) { }
                    t.append('|').append(chokes ? 1 : 0).append('|').append(b.getFriction() + " " + b.getSpeedFactor() + " " + b.getJumpFactor() + " " + s.getDestroySpeed(EmptyBlockGetter.INSTANCE, BlockPos.ZERO)
                        + " " + b.getExplosionResistance() + " " + (s.requiresCorrectToolForDrops() ? 1 : 0));
                    boolean holds = b instanceof LiquidBlockContainer;
                    t.append(" " + (holds ? 1 : 0) + " " + (holds && ((LiquidBlockContainer) b).canPlaceLiquid(null, EmptyBlockGetter.INSTANCE, BlockPos.ZERO, s, Fluids.WATER.defaultFluidState()) ? 1 : 0) + " " + (s.isSolid() ? 1 : 0)).append('\n');
                    w.write(t.toString());
                }
            }
        }
        System.out.flush();
        Runtime.getRuntime().halt(0);
    }
}
