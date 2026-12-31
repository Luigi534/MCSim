import java.io.*;
import java.lang.reflect.*;
import java.nio.*;
import java.nio.file.*;
import java.util.*;
import com.mojang.serialization.Lifecycle;
import net.minecraft.*;
import net.minecraft.commands.Commands;
import net.minecraft.core.*;
import net.minecraft.core.registries.Registries;
import net.minecraft.gametest.framework.GameTestServer;
import net.minecraft.resources.*;
import net.minecraft.server.*;
import net.minecraft.server.level.ServerLevel;
import net.minecraft.server.packs.repository.*;
import net.minecraft.server.permissions.LevelBasedPermissionSet;
import net.minecraft.util.Util;
import net.minecraft.world.flag.*;
import net.minecraft.world.level.*;
import net.minecraft.world.level.biome.*;
import net.minecraft.world.level.block.state.BlockState;
import net.minecraft.world.level.chunk.ChunkAccess;
import net.minecraft.world.level.chunk.status.*;
import net.minecraft.world.level.dimension.LevelStem;
import net.minecraft.world.level.levelgen.*;
import net.minecraft.world.level.levelgen.densityfunction.DensityFunction;
import net.minecraft.world.level.levelgen.presets.WorldPresets;
import net.minecraft.world.level.storage.*;

/** Worlds the real server makes from a seed. Works through a text file of jobs, one a line, all for the seed of its first line:
 *  seed S structures(true|false)
 *  tables OUT                              the biome search trees, flat
 *  density OUT DIM POINTS NAMES...         the density functions NAMES at the int triples of the file POINTS
 *  features OUT                            the decorations of each dimension, step by step, in the game's order
 *  structures OUT                          the structures, then the sets they come in, in the game's order
 *  starts OUT DIM CHUNKS                   the buildings that start in the chunks listed in the file CHUNKS, piece by piece
 *  decorate OUT DIM X0 Z0 NX NZ NAMES      blocks of the chunks once they and their neighbours are decorated one after the other (along x,
 *                                          then z), with the decorations listed in the file NAMES (- for the game's own loop)
 *  chunks OUT DIM STATUS X0 Z0 NX NZ       blocks (and biomes, block by block) of the chunks at a step of their making */
public class World {
    static MinecraftServer server(long seed, boolean structures) throws Exception {
        SharedConstants.tryDetectVersion();
        Bootstrap.bootStrap();
        var access = LevelStorageSource.createDefault(Files.createTempDirectory(Path.of(System.getProperty("oracle.tmp")), "world")).validateAndCreateAccess("oracle");
        PackRepository packs = ServerPacksSource.createPackRepository(access);
        packs.reload();
        WorldDataConfiguration config = new WorldDataConfiguration(new DataPackConfig(List.of("vanilla"), List.of()), FeatureFlags.DEFAULT_FLAGS);
        LevelSettings settings = new LevelSettings("Oracle", GameType.CREATIVE, LevelSettings.DifficultySettings.DEFAULT, true, config);
        var init = new WorldLoader.InitConfig(new WorldLoader.PackConfig(packs, config, false, true), Commands.CommandSelection.DEDICATED, LevelBasedPermissionSet.OWNER);
        WorldStem stem = Util.<WorldStem>blockUntilDone(executor -> WorldLoader.load(init, context -> {
            Registry<LevelStem> none = new MappedRegistry<>(Registries.LEVEL_STEM, Lifecycle.stable()).freeze();
            WorldDimensions dims = context.datapackWorldRegistries().lookupOrThrow(Registries.WORLD_PRESET).getOrThrow(WorldPresets.NORMAL).value().createWorldDimensions();
            WorldDimensions.Complete all = dims.bake(none);
            PrimaryLevelData data = new PrimaryLevelData(settings, all.specialWorldProperty(), all.lifecycle());
            return new WorldLoader.DataLoadOutput<>(new LevelDataAndDimensions.WorldDataAndGenSettings(data, new WorldGenSettings(new WorldOptions(seed, structures, false), dims)), all.dimensionsRegistryAccess());
        }, WorldStem::new, Util.backgroundExecutor(), executor)).get();
        Constructor<?> c = GameTestServer.class.getDeclaredConstructors()[0];
        c.setAccessible(true);
        MinecraftServer s = (MinecraftServer) c.newInstance(Thread.currentThread(), access, packs, stem, Optional.empty(), false, 1);
        Method m = MinecraftServer.class.getDeclaredMethod("initServer");
        m.setAccessible(true);
        if (!(boolean) m.invoke(s)) throw new IllegalStateException("no server");
        return s;
    }

    static Object get(Object o, String field) throws Exception {
        for (Class<?> c = o.getClass(); c != null; c = c.getSuperclass())
            try { Field f = c.getDeclaredField(field); f.setAccessible(true); return f.get(o); } catch (NoSuchFieldException e) { }
        throw new NoSuchFieldException(field);
    }

    static int walk(Object node, List<String> out) throws Exception {
        int at = out.size();
        out.add(null);
        StringBuilder s = new StringBuilder();
        for (Climate.Parameter p : (Climate.Parameter[]) get(node, "parameterSpace")) s.append(p.min()).append(' ').append(p.max()).append(' ');
        if (node.getClass().getSimpleName().equals("Leaf")) s.append(((Holder<?>) get(node, "value")).unwrapKey().get().identifier());
        else for (Object child : (Object[]) get(node, "children")) walk(child, out);
        out.set(at, out.size() + " " + s);
        return at;
    }

    static ServerLevel level(MinecraftServer s, String dim) { return s.getLevel(ResourceKey.create(Registries.DIMENSION, Identifier.parse(dim))); }

    @SuppressWarnings("unchecked")
    static List<FeatureSorter.StepFeatureData> steps(ServerLevel level) throws Exception {
        return ((java.util.function.Supplier<List<FeatureSorter.StepFeatureData>>) get(level.getChunkSource().getGenerator(), "featuresPerStep")).get();
    }

    static void decorate(ServerLevel level, int cx, int cz, Set<String> only) throws Exception {
        var generator = level.getChunkSource().getGenerator();
        var step = ChunkPyramid.GENERATION_PYRAMID.getStepTo(ChunkStatus.FEATURES);
        Method find = net.minecraft.server.level.ChunkMap.class.getDeclaredMethod("getUpdatingChunkIfPresent", long.class);
        find.setAccessible(true);
        ChunkAccess chunk = level.getChunkSource().getChunk(cx, cz, ChunkStatus.TERRAIN, true);
        var around = net.minecraft.util.StaticCache2D.<net.minecraft.server.level.GenerationChunkHolder>create(cx, cz, step.getAccumulatedRadiusOf(ChunkStatus.EMPTY),
            (x, z) -> { try { return (net.minecraft.server.level.GenerationChunkHolder) find.invoke(level.getChunkSource().chunkMap, ChunkPos.pack(x, z)); } catch (Exception e) { throw new RuntimeException(e); } });
        var region = new net.minecraft.server.level.WorldGenRegion(level, around, step, chunk);
        if (only == null) {
            generator.applyBiomeDecoration(region, chunk, level.structureManager().forWorldGenRegion(region));
            return;
        }
        BlockPos origin = SectionPos.of(chunk.getPos(), level.getMinSectionY()).origin();
        WorldgenRandom random = new WorldgenRandom(new XoroshiroRandomSource(0L));
        long seed = random.setDecorationSeed(level.getSeed(), origin.getX(), origin.getZ());
        Set<Holder<Biome>> biomes = new HashSet<>();
        for (int x = -1; x <= 1; x++) for (int z = -1; z <= 1; z++) region.getChunk(cx + x, cz + z).collectBiomesInPalette(biomes);
        var placer = new net.minecraft.world.level.levelgen.placement.FeaturePlacer(region, generator);
        var placed = level.registryAccess().lookupOrThrow(Registries.PLACED_FEATURE);
        int number = 0;
        for (FeatureSorter.StepFeatureData d : steps(level)) {
            for (int i = 0; i < d.features().size(); i++) {
                var f = d.features().get(i);
                if (!only.contains(placed.getKey(f).toString())) continue;
                int at = number;
                if (biomes.stream().noneMatch(b -> { var l = generator.getBiomeGenerationSettings(b).features(); return at < l.size() && l.get(at).stream().anyMatch(h -> h.value() == f); })) continue;
                random.setFeatureSeed(seed, i, number);
                placer.placeWithBiomeCheck(f, random, origin);
            }
            number++;
        }
    }

    static <T> void addNames(StringBuilder b, Registry<T> r) { for (T v : r) b.append(' ').append(r.getKey(v)); }

    static void write(String file, ByteBuffer b) throws IOException { try (var f = new FileOutputStream(file)) { f.getChannel().write(b); } }

    public static void main(String[] a) throws Exception {
        List<String> jobs = Files.readAllLines(Path.of(a[0]));
        String[] first = jobs.get(0).split(" ");
        MinecraftServer server = server(Long.parseLong(first[1]), Boolean.parseBoolean(first[2]));
        for (String line : jobs.subList(1, jobs.size())) {
            String[] j = line.split(" ");
            if (j[0].equals("tables")) {
                List<String> all = new ArrayList<>();
                for (String dim : new String[]{"overworld", "the_nether"}) {
                    Object list = ((com.mojang.datafixers.util.Either<?, ?>) get(level(server, dim).getChunkSource().getGenerator().getBiomeSource(), "parameters")).map(l -> l, r -> ((MultiNoiseBiomeSourceParameterList) ((Holder<?>) r).value()).parameters());
                    List<String> out = new ArrayList<>();
                    walk(get(get(list, "index"), "root"), out);
                    all.add(dim + " " + out.size());
                    all.addAll(out);
                }
                Files.write(Path.of(j[1]), all);
                List<String> kinds = new ArrayList<>();
                var biomes = server.overworld().registryAccess().lookupOrThrow(Registries.BIOME);
                biomes.forEach(b -> kinds.add(biomes.getKey(b).toString()));
                Files.write(Path.of(j[1] + ".names"), kinds);
            } else if (j[0].equals("density")) {
                ServerLevel level = level(server, j[2]);
                IntBuffer p = ByteBuffer.wrap(Files.readAllBytes(Path.of(j[3]))).order(ByteOrder.LITTLE_ENDIAN).asIntBuffer();
                int n = p.capacity() / 3;
                ByteBuffer out = ByteBuffer.allocate(n * 4 * (j.length - 4)).order(ByteOrder.LITTLE_ENDIAN);
                NoiseRouter router = ((NoiseBasedChunkGenerator) level.getChunkSource().getGenerator()).generatorSettings().value().noiseRouter();
                for (int k = 4; k < j.length; k++) {
                    DensityFunction f = j[k].startsWith("router.") ? (DensityFunction) get(router, java.util.regex.Pattern.compile("_(.)").matcher(j[k].substring(7)).replaceAll(m -> m.group(1).toUpperCase()))
                        : level.registryAccess().lookupOrThrow(Registries.DENSITY_FUNCTION).getValue(Identifier.parse(j[k]));
                    for (int i = 0; i < n; i++) out.putFloat(level.getChunkSource().randomState().sampleBlockValueUncached(f, p.get(3 * i), p.get(3 * i + 1), p.get(3 * i + 2)));
                }
                write(j[1], out.flip());
            } else if (j[0].equals("volume")) {      // volume OUT DIM CX CZ NAMES: a chunk at once, as its generator asks: [x][z][y]
                ServerLevel level = level(server, j[2]);
                var generator = (NoiseBasedChunkGenerator) level.getChunkSource().getGenerator();
                NoiseSettings shape = generator.generatorSettings().value().noiseSettings();
                var volume = new net.minecraft.world.level.levelgen.densityfunction.DensityVolume(16, shape.height(), 16, Integer.parseInt(j[3]) * 16, shape.minY(), Integer.parseInt(j[4]) * 16);
                ByteBuffer out = ByteBuffer.allocate(256 * shape.height() * 4 * (j.length - 5)).order(ByteOrder.LITTLE_ENDIAN);
                RandomState state = level.getChunkSource().randomState();
                for (int k = 5; k < j.length; k++) {
                    DensityFunction f = level.registryAccess().lookupOrThrow(Registries.DENSITY_FUNCTION).getValue(Identifier.parse(j[k]));
                    var context = net.minecraft.world.level.levelgen.densityfunction.SamplerContext.builder().useBufferArena(state.acquireDensityBufferPool()).enableCaches().build();
                    var buffer = state.samplersWithContext(context).get(f).sampleVolume(volume);
                    for (int x = 0; x < 16; x++) for (int z = 0; z < 16; z++) for (int y = 0; y < shape.height(); y++) out.putFloat(buffer.get(volume.indexUnchecked(x, y, z)));
                }
                write(j[1], out.flip());
            } else if (j[0].equals("features")) {
                List<String> out = new ArrayList<>();
                for (String dim : new String[]{"overworld", "the_nether", "the_end"}) {
                    ServerLevel level = level(server, dim);
                    var placed = level.registryAccess().lookupOrThrow(Registries.PLACED_FEATURE);
                    int step = 0;
                    for (FeatureSorter.StepFeatureData d : steps(level)) {
                        StringBuilder b = new StringBuilder(dim + " " + step++);
                        for (var f : d.features()) b.append(' ').append(placed.getKey(f));
                        out.add(b.toString());
                    }
                }
                Files.write(Path.of(j[1]), out);
            } else if (j[0].equals("structures")) {
                List<String> out = new ArrayList<>();
                for (ResourceKey<? extends Registry<?>> k : List.of(Registries.STRUCTURE, Registries.STRUCTURE_SET)) {
                    StringBuilder b = new StringBuilder("order");
                    addNames(b, (Registry<?>) server.registryAccess().lookupOrThrow((ResourceKey) k));
                    out.add(b.toString());
                }
                Files.write(Path.of(j[1]), out);
            } else if (j[0].equals("starts")) {
                ServerLevel level = level(server, j[2]);
                var names = level.registryAccess().lookupOrThrow(Registries.STRUCTURE);
                var context = net.minecraft.world.level.levelgen.structure.pieces.StructurePieceSerializationContext.fromLevel(level);
                List<String> out = new ArrayList<>();
                for (String at : Files.readAllLines(Path.of(j[3]))) {
                    String[] c = at.split(" ");
                    var starts = level.getChunkSource().getChunk(Integer.parseInt(c[0]), Integer.parseInt(c[1]), ChunkStatus.STRUCTURE_STARTS, true).getAllStarts();
                    starts.entrySet().stream().sorted(Comparator.comparingInt(e -> names.getId(e.getKey()))).forEach(e -> {
                        out.add("start " + names.getKey(e.getKey()).getPath() + " " + at);
                        for (var p : e.getValue().getPieces()) {
                            var tag = p.createTag(context);
                            var b = p.getBoundingBox();
                            StringBuilder s = new StringBuilder("piece " + b.minX() + " " + b.minY() + " " + b.minZ() + " " + b.maxX() + " " + b.maxY() + " " + b.maxZ() + " " + tag.getIntOr("O", -1) + " " + p.getGenDepth());
                            if (p instanceof net.minecraft.world.level.levelgen.structure.PoolElementStructurePiece q) {
                                s.append(" at " + q.getPosition().getX() + " " + q.getPosition().getY() + " " + q.getPosition().getZ() + " " + q.getRotation().ordinal() + " " + q.getGroundLevelDelta());
                                for (var i : q.getJunctions()) s.append(" / " + i.getSourceX() + " " + i.getSourceGroundY() + " " + i.getSourceZ());
                            } else if (p instanceof net.minecraft.world.level.levelgen.structure.TemplateStructurePiece q)
                                s.append(" at " + q.templatePosition().getX() + " " + q.templatePosition().getY() + " " + q.templatePosition().getZ() + " " + q.getRotation().ordinal() + " " + q.placeSettings().getMirror().ordinal());
                            out.add(s.toString());
                        }
                    });
                }
                Files.write(Path.of(j[1]), out);
            } else if (j[0].equals("decorate")) {
                ServerLevel level = level(server, j[2]);
                int x0 = Integer.parseInt(j[3]), z0 = Integer.parseInt(j[4]), nx = Integer.parseInt(j[5]), nz = Integer.parseInt(j[6]);
                Set<String> only = j[7].equals("-") ? null : new HashSet<>(Files.readAllLines(Path.of(j[7])));
                for (int cz = z0 - 2; cz < z0 + nz + 2; cz++) for (int cx = x0 - 2; cx < x0 + nx + 2; cx++)
                    if (level.getChunkSource().getChunk(cx, cz, ChunkStatus.TERRAIN, true).getPersistedStatus() != ChunkStatus.TERRAIN) throw new IllegalStateException("already decorated: " + cx + " " + cz);
                for (int cz = z0 - 1; cz <= z0 + nz; cz++) for (int cx = x0 - 1; cx <= x0 + nx; cx++) decorate(level, cx, cz, only);
                Map<BlockState, Integer> known = new IdentityHashMap<>();
                List<String> names = new ArrayList<>();
                int low = level.getMinY(), high = level.getHeight();
                ByteBuffer out = ByteBuffer.allocate(nx * nz * 256 * high * 2).order(ByteOrder.LITTLE_ENDIAN);
                BlockPos.MutableBlockPos p = new BlockPos.MutableBlockPos();
                for (int cz = 0; cz < nz; cz++) for (int cx = 0; cx < nx; cx++) {
                    ChunkAccess c = level.getChunkSource().getChunk(x0 + cx, z0 + cz, ChunkStatus.TERRAIN, true);
                    for (int y = low; y < low + high; y++) for (int z = 0; z < 16; z++) for (int x = 0; x < 16; x++)
                        out.putShort((short) (int) known.computeIfAbsent(c.getBlockState(p.set(x, y, z)), s -> { names.add(net.minecraft.commands.arguments.blocks.BlockStateParser.serialize(s)); return names.size() - 1; }));
                }
                write(j[1], out.flip());
                Files.write(Path.of(j[1] + ".names"), names);
            } else if (j[0].equals("chunks")) {
                ServerLevel level = level(server, j[2]);
                int x0 = Integer.parseInt(j[4]), z0 = Integer.parseInt(j[5]), nx = Integer.parseInt(j[6]), nz = Integer.parseInt(j[7]), low = level.getMinY(), high = level.getHeight();
                ChunkStatus status = ChunkStatus.byName(j[3]);
                ByteBuffer out = ByteBuffer.allocate(nx * nz * 256 * high * 3).order(ByteOrder.LITTLE_ENDIAN);
                Map<BlockState, Integer> known = new IdentityHashMap<>();
                List<String> names = new ArrayList<>();
                var biomes = level.registryAccess().lookupOrThrow(Registries.BIOME);
                BlockPos.MutableBlockPos p = new BlockPos.MutableBlockPos();
                for (int cz = 0; cz < nz; cz++) for (int cx = 0; cx < nx; cx++) {
                    ChunkAccess c = level.getChunkSource().getChunk(x0 + cx, z0 + cz, status, true);
                    boolean late = c.getPersistedStatus().isAfter(status);     // around the spawn everything is made at once
                    for (int y = low; y < low + high; y++) for (int z = 0; z < 16; z++) for (int x = 0; x < 16; x++)
                        out.putShort(late ? -1 : (short) (int) known.computeIfAbsent(c.getBlockState(p.set(x, y, z)), s -> { names.add(net.minecraft.commands.arguments.blocks.BlockStateParser.serialize(s)); return names.size() - 1; }));
                    for (int y = low; y < low + high; y++) for (int z = 0; z < 16; z++) for (int x = 0; x < 16; x++) out.put((byte) biomes.getId(c.getBiome(x, y, z).value()));
                }
                write(j[1], out.flip());
                List<String> kinds = new ArrayList<>();
                biomes.forEach(b -> kinds.add(biomes.getKey(b).toString()));
                Files.write(Path.of(j[1] + ".names"), names);
                Files.write(Path.of(j[1] + ".biomes"), kinds);
            }
            System.err.println("done " + line);
        }
        System.err.flush();
        Runtime.getRuntime().halt(0);
    }
}
