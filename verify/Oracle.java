import com.mojang.authlib.GameProfile;
import java.io.*;
import java.lang.reflect.*;
import java.nio.*;
import java.nio.channels.FileChannel;
import java.nio.file.*;
import java.util.*;
import net.minecraft.SharedConstants;
import net.minecraft.commands.arguments.blocks.BlockStateParser;
import net.minecraft.core.*;
import net.minecraft.core.registries.*;
import net.minecraft.gametest.framework.GameTestServer;
import net.minecraft.server.*;
import net.minecraft.server.level.ServerLevel;
import net.minecraft.server.packs.repository.*;
import net.minecraft.tags.FluidTags;
import net.minecraft.world.Difficulty;
import net.minecraft.world.effect.MobEffects;
import net.minecraft.world.entity.*;
import net.minecraft.world.entity.player.Player;
import net.minecraft.world.level.*;
import net.minecraft.world.level.block.*;
import net.minecraft.world.level.block.state.BlockState;
import net.minecraft.world.level.storage.LevelStorageSource;
import net.minecraft.world.phys.*;

/** Plays scenes (scenes.py) with a real player on a real headless server: where the body is after every tick. */
public class Oracle {
    record Keys(int forward, int left, boolean jump, boolean sprint, boolean shift) {}

    /** The client's own player decides about sprinting, crouching and the keys (LocalPlayer.aiStep); the rest is the game's. */
    static class Body extends Player {
        Keys keys = new Keys(0, 0, false, false, false), next = keys;
        boolean crouching;

        Body(Level level) { super(level, new GameProfile(UUID.randomUUID(), "Oracle")); }
        @Override public GameType gameMode() { return GameType.SURVIVAL; }
        @Override public boolean isEffectiveAi() { return true; }
        @Override public boolean isLocalPlayer() { return true; }
        @Override public boolean isClientAuthoritative() { return false; }
        @Override public boolean isShiftKeyDown() { return keys != null && keys.shift; }
        @Override public boolean isCrouching() { return crouching; }
        @Override public boolean isUnderWater() { return wasUnderwater; }
        @Override protected boolean isHorizontalCollisionMinor(Vec3 m) {
            float r = getYRot() * (float) (Math.PI / 180.0);
            double s = net.minecraft.util.Mth.sin(r), c = net.minecraft.util.Mth.cos(r), x = xxa * c - zza * s, z = zza * c + xxa * s, a = x * x + z * z, b = m.x * m.x + m.z * m.z;
            return !(a < 1.0E-5F) && !(b < 1.0E-5F) && Math.acos((x * m.x + z * m.z) / Math.sqrt(a * b)) < 0.13962634F;
        }
        boolean slowly() { return isCrouching() || isVisuallyCrawling(); }
        boolean possible(boolean shallowToo) { return hasEnoughFoodToDoExhaustiveManoeuvres() && (shallowToo || !isInShallowWater()); }

        @Override public void aiStep() {
            crouching = !isSwimming() && canPlayerFitWithinBlocksAndEntitiesWhen(Pose.CROUCHING)
                && (isShiftKeyDown() || !canPlayerFitWithinBlocksAndEntitiesWhen(Pose.STANDING));
            boolean jumped = keys.jump;
            keys = next;
            double w = getBbWidth() * 0.35;
            out(getX() - w, getZ() + w); out(getX() - w, getZ() - w); out(getX() + w, getZ() - w); out(getX() + w, getZ() + w);
            if (!isSprinting() && keys.forward > 0 && possible(false) && (!isFallFlying() || isEyeInFluid(FluidTags.SWIMMABLE)) && (!slowly() || isEyeInFluid(FluidTags.SWIMMABLE)) && keys.sprint) setSprinting(true);
            if (isSprinting()) {
                if (isSwimming()) {
                    if (!possible(true) || !isInSwimmableLiquid() || !(keys.forward > 0) && !onGround() && !keys.shift) setSprinting(false);
                } else if (!possible(false) || !(keys.forward > 0) || horizontalCollision && !minorHorizontalCollision) setSprinting(false);
            }
            if (keys.jump && !jumped && !onClimbable()) tryToStartFallFlying();
            if (isInWater() && keys.shift && isAffectedByFluids()) goDownInWater();
            super.aiStep();
        }

        // ServerPlayer.fallDamageResettingHack, which the server runs before it counts a fall
        @Override protected void checkFallDamage(boolean ground, BlockState on, BlockPos under) {
            Vec3 from = oldPosition(), to = position();
            if (to.y < from.y) for (BlockPos q : BlockPos.betweenClosed(BlockPos.containing(from), BlockPos.containing(to))) {
                BlockState s = level().getBlockState(q);
                if (s.is(net.minecraft.tags.BlockTags.FALL_DAMAGE_RESETTING) && s.getEntityInsideCollisionShape(level(), q, this).clip(from, to, q) != null) {
                    fallDistance = isInWater() ? 0 : (from.y - to.y) * (isInLava() ? 0.5 : 1);
                    break;
                }
            }
            super.checkFallDamage(ground, on, under);
        }

        @Override public void applyInput() {
            Vec2 v = new Vec2(keys.left, keys.forward).normalized();
            if (v.lengthSquared() != 0) {
                v = v.scale(0.98f);
                if (slowly()) v = v.scale((float) getAttributeValue(net.minecraft.world.entity.ai.attributes.Attributes.SNEAKING_SPEED));
                float l = v.length();
                Vec2 u = v.scale(1 / l);
                float a = Math.abs(u.x), b = Math.abs(u.y), r = b > a ? a / b : b / a;
                v = u.scale(Math.min(l * net.minecraft.util.Mth.sqrt(1 + r * r), 1));
            }
            xxa = v.x; zza = v.y;
            setJumping(keys.jump);
        }

        boolean chokes(BlockPos p) {
            AABB b = getBoundingBox();
            return level().collidesWithSuffocatingBlock(this, new AABB(p.getX(), b.minY, p.getZ(), p.getX() + 1.0, b.maxY, p.getZ() + 1.0).deflate(1.0E-7));
        }
        void out(double x, double z) {
            BlockPos p = BlockPos.containing(x, getY(), z);
            if (!chokes(p)) return;
            double fx = x - p.getX(), fz = z - p.getZ(), best = Double.MAX_VALUE;
            Direction to = null;
            for (Direction d : new Direction[]{Direction.WEST, Direction.EAST, Direction.NORTH, Direction.SOUTH}) {
                double at = d.getAxis().choose(fx, 0, fz), far = d.getAxisDirection() == Direction.AxisDirection.POSITIVE ? 1 - at : at;
                if (far < best && !chokes(p.relative(d))) { best = far; to = d; }
            }
            if (to == null) return;
            Vec3 v = getDeltaMovement();
            if (to.getAxis() == Direction.Axis.X) setDeltaMovement(0.1 * to.getStepX(), v.y, v.z); else setDeltaMovement(v.x, v.y, 0.1 * to.getStepZ());
        }
    }

    static List<net.minecraft.core.Holder<net.minecraft.world.effect.MobEffect>> effects() { return List.of(MobEffects.SPEED, MobEffects.SLOWNESS, MobEffects.HASTE, MobEffects.MINING_FATIGUE,
        MobEffects.STRENGTH, MobEffects.WEAKNESS, MobEffects.REGENERATION, MobEffects.POISON, MobEffects.RESISTANCE, MobEffects.FIRE_RESISTANCE, MobEffects.WATER_BREATHING,
        MobEffects.JUMP_BOOST, MobEffects.HUNGER, MobEffects.LEVITATION, MobEffects.WITHER, MobEffects.SLOW_FALLING); }
    static final EquipmentSlot[] SLOTS = {EquipmentSlot.HEAD, EquipmentSlot.CHEST, EquipmentSlot.LEGS, EquipmentSlot.FEET};
    static final String[] ENCH = {"protection", "fire_protection", "feather_falling", "soul_speed", "frost_walker", "depth_strider", "swift_sneak", "respiration"};
    static final int[] ON = {-1, 1, 3, 3, 3, 3, 2, 0};
    static String[] items;

    /** Effects, armor and enchantments of the scene (play.hpp, wear) */
    static void wear(Body b, int[] kit) throws Exception {
        for (int e = 0; e < 16; e++) if (kit[e] != 0) b.addEffect(new net.minecraft.world.effect.MobEffectInstance(effects().get(e), 60000, kit[e] - 1));
        var known = b.level().registryAccess().lookupOrThrow(Registries.ENCHANTMENT);
        for (int s = 0; s < 4; s++) if (kit[16 + s] != 0) {
            var item = net.minecraft.core.registries.BuiltInRegistries.ITEM.getValue(net.minecraft.resources.Identifier.parse(items[kit[16 + s]]));
            var stack = new net.minecraft.world.item.ItemStack(item);
            for (int i = 0; i < ENCH.length; i++) if (kit[20 + i] != 0 && (ON[i] < 0 || ON[i] == s))
                stack.enchant(known.getOrThrow(net.minecraft.resources.ResourceKey.create(Registries.ENCHANTMENT, net.minecraft.resources.Identifier.parse(ENCH[i]))), kit[20 + i]);
            b.setItemSlot(SLOTS[s], stack);
        }
        Method m = net.minecraft.world.entity.LivingEntity.class.getDeclaredMethod("detectEquipmentUpdates");
        m.setAccessible(true);
        m.invoke(b);
    }

    static MinecraftServer server() throws Exception {
        SharedConstants.tryDetectVersion();
        Bootstrap.bootStrap();
        var access = LevelStorageSource.createDefault(Files.createTempDirectory(Path.of(System.getProperty("oracle.tmp")), "world")).validateAndCreateAccess("oracle");
        var s = GameTestServer.create(Thread.currentThread(), access, ServerPacksSource.createPackRepository(access), Optional.empty(), false, 1);
        Method m = MinecraftServer.class.getDeclaredMethod("initServer");
        m.setAccessible(true);
        if (!(boolean) m.invoke(s)) throw new IllegalStateException("no server");
        s.setDifficulty(Difficulty.NORMAL, true);
        return s;
    }

    /** args: scenes, answers. Little endian: n, ticks, sx, sy, sz, palette (lines of text), then every scene. */
    public static void main(String[] a) throws Exception {
        MinecraftServer server = server();
        ServerLevel level = server.overworld();
        ByteBuffer in = ByteBuffer.wrap(Files.readAllBytes(Path.of(a[0]))).order(ByteOrder.LITTLE_ENDIAN);
        int n = in.getInt(), ticks = in.getInt(), sx = in.getInt(), sy = in.getInt(), sz = in.getInt();
        byte[] text = new byte[in.getInt()];
        in.get(text);
        List<BlockState> states = new ArrayList<>();
        for (String s : new String(text, "UTF-8").split("\n")) states.add(BlockStateParser.parseForBlock(level.registryAccess().lookupOrThrow(Registries.BLOCK), s, false).blockState());
        text = new byte[in.getInt()];
        in.get(text);
        items = new String(text, "UTF-8").split("\n");
        BlockState air = Blocks.AIR.defaultBlockState();
        final int x0 = 0, y0 = 100, z0 = 0;  // the place decides how bamboo leans
        ByteBuffer out = ByteBuffer.allocate(n * ticks * 16 * 8).order(ByteOrder.LITTLE_ENDIAN);
        short[] before = new short[sx * sy * sz], now = new short[sx * sy * sz];
        BlockPos.MutableBlockPos p = new BlockPos.MutableBlockPos();
        long began = System.nanoTime();
        for (int k = 0; k < n; k++) {
            in.asShortBuffer().get(now);
            in.position(in.position() + now.length * 2);
            for (int pass = 0; pass < 2; pass++)  // what stands on something comes after it; nothing tells its neighbours
                for (int i = 0, y = 0; y < sy; y++) for (int z = 0; z < sz; z++) for (int x = 0; x < sx; x++, i++)
                    if (now[i] != before[i] || k == 0 && pass == 0) {
                        level.setBlock(p.set(x0 + x, y0 + y, z0 + z), pass == 0 ? air : states.get(now[i]), 2 | 16 | 32 | 512);
                    }
            System.arraycopy(now, 0, before, 0, now.length);
            for (int pass = 0; pass < 2; pass++)  // fences, walls, panes and stairs join their neighbours
                for (int i = now.length - 1; i >= 0; i--) {
                    Block w = states.get(now[i]).getBlock();
                    if (!(w instanceof FenceBlock || w instanceof WallBlock || w instanceof IronBarsBlock || w instanceof StairBlock)) continue;
                    p.set(x0 + i % sx, y0 + i / (sx * sz), z0 + i / sx % sz);
                    level.setBlock(p, Block.updateFromNeighbourShapes(level.getBlockState(p), level, p.immutable()), 2 | 16 | 32 | 512);
                    before[i] = -1;
                }
            Body b = new Body(level);
            b.setPos(x0 + in.getDouble(), y0 + in.getDouble(), z0 + in.getDouble());
            b.setYRot((float) in.getDouble()); b.setXRot((float) in.getDouble());
            b.setDeltaMovement(0, 0, 0);
            int[] kit = new int[32];
            in.asIntBuffer().get(kit);
            in.position(in.position() + 128);
            wear(b, kit);
            level.addFreshEntity(b);
            for (int t = 0; t < ticks; t++) {
                int f = in.get(), l = in.get(), bits = in.get();
                in.get();
                float dy = in.getFloat(), dp = in.getFloat();
                b.setYRot(b.getYRot() + dy); b.setYHeadRot(b.getYRot());
                b.setXRot(Math.max(-90, Math.min(90, b.getXRot() + dp)));
                b.next = new Keys(f, l, (bits & 1) != 0, (bits & 2) != 0, (bits & 4) != 0);
                b.setOldPosAndRot();
                b.tick();
                Vec3 v = b.getDeltaMovement();
                double[] row = {b.getX() - x0, b.getY() - y0, b.getZ() - z0, v.x, v.y, v.z, b.onGround() ? 1 : 0, b.isSprinting() ? 1 : 0, b.isSwimming() ? 1 : 0,
                    b.isInWater() ? 1 : 0, b.getHealth(), b.fallDistance, b.getRemainingFireTicks(), b.getAirSupply(), b.getBbHeight(), b.getTicksFrozen()};
                for (double q : row) out.putDouble(q);
            }
            b.discard();
            for (int i = 0; i < now.length; i++)  // what the scene changed goes back
                if (level.getBlockState(p.set(x0 + i % sx, y0 + i / (sx * sz), z0 + i / sx % sz)) != states.get(now[i])) before[i] = -1;
        }
        try (FileChannel c = FileChannel.open(Path.of(a[1]), StandardOpenOption.CREATE, StandardOpenOption.WRITE, StandardOpenOption.TRUNCATE_EXISTING)) { out.flip(); while (out.hasRemaining()) c.write(out); }
        System.out.printf("%d scenes, %d ticks, %.1f s%n", n, n * ticks, (System.nanoTime() - began) / 1e9);
        System.out.flush();
        Runtime.getRuntime().halt(0);
    }
}
