"""The real game's side: its jars out of the gradle cache, the oracle compiled against them. Nothing of the game is kept here."""
import glob, json, os, subprocess, zipfile

HERE = os.path.dirname(os.path.abspath(__file__))
HOME = os.environ.get("GRADLE_USER_HOME", os.path.expanduser("~/.gradle"))
JDK = os.environ.get("MCSIM_JDK", r"C:\Program Files\Java\jdk-25")
VERSION = "26.4.1"
WORK = os.path.join(HERE, "..", "build", "verify")


# Without a gradle cache (Linux): point MCSIM_BUNDLE at an unzipped copy of the server jar from Mojang (its META-INF holds
# the game's jar and every library).
BUNDLE = os.environ.get("MCSIM_BUNDLE")


def classpath():
    if BUNDLE:
        meta = os.path.join(BUNDLE, "META-INF")
        cp = [os.path.join(meta, "versions", VERSION, "server-%s.jar" % VERSION)]
        cp += sorted(glob.glob(os.path.join(meta, "libraries", "**", "*.jar"), recursive=True))
        return os.pathsep.join(os.path.abspath(j) for j in cp)
    loom = os.path.join(HOME, "caches", "fabric-loom")
    cp = [os.path.join(loom, "minecraftMaven", "net", "minecraft", "minecraft-common-deobf", VERSION, "minecraft-common-deobf-%s.jar" % VERSION)]
    with zipfile.ZipFile(os.path.join(loom, VERSION, "minecraft-server.jar")) as z:
        libs = [l.split("\t")[1] for l in z.read("META-INF/libraries.list").decode().splitlines()]
    for lib in libs:
        group, name, version, *rest = lib.split(":")
        cp += [j for j in glob.glob(os.path.join(HOME, "caches", "modules-2", "files-2.1", group, name, version, "*", "%s-%s%s.jar" % (name, version, "".join("-" + r for r in rest))))]
    return os.pathsep.join(os.path.abspath(j) for j in cp)


def tag(name, kind="block"):
    """The names in a tag of the game's own data pack, tags inside it opened."""
    out = set()
    with zipfile.ZipFile(classpath().split(os.pathsep)[0]) as z:
        def add(t):
            for v in json.loads(z.read("data/minecraft/tags/%s/%s.json" % (kind, t)))["values"]:
                v = (v if isinstance(v, str) else v["id"]).replace("minecraft:", "")
                add(v[1:]) if v[0] == "#" else out.add(v)
        add(name)
    return out


def oracle(scenes, answers, main="Oracle", folder=HERE):
    os.makedirs(WORK, exist_ok=True)
    cp, src, cls = classpath(), os.path.join(folder, main + ".java"), os.path.join(WORK, main + ".class")
    if not os.path.exists(cls) or os.path.getmtime(cls) < os.path.getmtime(src):
        subprocess.run([os.path.join(JDK, "bin", "javac"), "-nowarn", "-proc:none", "-cp", os.path.abspath(WORK) + os.pathsep + cp, "-d", WORK, src], check=True)
    subprocess.run([os.path.join(JDK, "bin", "java"), "-Xmx2G", "-Doracle.tmp=" + os.path.abspath(WORK), "-cp", os.path.abspath(WORK) + os.pathsep + cp, main, scenes, answers], check=True, cwd=WORK, stderr=None if os.environ.get("VERIFY_LOUD") else subprocess.DEVNULL)
