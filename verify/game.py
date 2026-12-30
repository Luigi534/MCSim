"""The real game's side: its jars out of the gradle cache, the oracle compiled against them. Nothing of the game is kept here."""
import glob, os, subprocess, zipfile

HERE = os.path.dirname(os.path.abspath(__file__))
HOME = os.environ.get("GRADLE_USER_HOME", os.path.expanduser("~/.gradle"))
JDK = os.environ.get("MCSIM_JDK", r"C:\Program Files\Java\jdk-25")
VERSION = "26.4.1"
WORK = os.path.join(HERE, "..", "build", "verify")


def classpath():
    loom = os.path.join(HOME, "caches", "fabric-loom")
    cp = [os.path.join(loom, "minecraftMaven", "net", "minecraft", "minecraft-common-deobf", VERSION, "minecraft-common-deobf-%s.jar" % VERSION)]
    with zipfile.ZipFile(os.path.join(loom, VERSION, "minecraft-server.jar")) as z:
        libs = [l.split("\t")[1] for l in z.read("META-INF/libraries.list").decode().splitlines()]
    for lib in libs:
        group, name, version, *rest = lib.split(":")
        cp += [j for j in glob.glob(os.path.join(HOME, "caches", "modules-2", "files-2.1", group, name, version, "*", "%s-%s%s.jar" % (name, version, "".join("-" + r for r in rest))))]
    return ";".join(os.path.abspath(j) for j in cp)


def oracle(scenes, answers, main="Oracle", folder=HERE):
    os.makedirs(WORK, exist_ok=True)
    cp, src, cls = classpath(), os.path.join(folder, main + ".java"), os.path.join(WORK, main + ".class")
    if not os.path.exists(cls) or os.path.getmtime(cls) < os.path.getmtime(src):
        subprocess.run([os.path.join(JDK, "bin", "javac"), "-nowarn", "-proc:none", "-cp", cp, "-d", WORK, src], check=True)
    subprocess.run([os.path.join(JDK, "bin", "java"), "-Xmx2G", "-Doracle.tmp=" + os.path.abspath(WORK), "-cp", os.path.abspath(WORK) + ";" + cp, main, scenes, answers], check=True, cwd=WORK, stderr=None if os.environ.get("VERIFY_LOUD") else subprocess.DEVNULL)
