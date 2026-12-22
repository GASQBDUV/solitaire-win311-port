"""Builds SOL/build/Solitaire.apk from the packed page, without Gradle.  Needs the Android SDK and a JDK."""
import glob, os, shutil, subprocess, sys, tempfile, zipfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build_sol_web as web
ROOT = os.path.abspath(web.ROOT); SRC = os.path.join(ROOT, 'src', 'android'); BUILD = os.path.join(ROOT, 'build')
SDK = os.environ.get('ANDROID_HOME') or os.path.expandvars(r'%LOCALAPPDATA%\Android\Sdk')
JDK = os.environ.get('SOL_JDK') or r'F:\Claude\tools-ghidra\jdk-21.0.13+9'
BT = sorted(glob.glob(os.path.join(SDK, 'build-tools', '*')))[-1]
JAR = sorted(glob.glob(os.path.join(SDK, 'platforms', 'android-*', 'android.jar')))[-1]
KEY = os.path.expanduser(r'~\.android\debug.keystore')

def run(*a): subprocess.run(a, check=True)
java = lambda *a: run(os.path.join(JDK, 'bin', 'java.exe'), *a)

web.main()
with tempfile.TemporaryDirectory() as t:
    p = lambda *a: os.path.join(t, *a)
    shutil.copytree(os.path.join(SRC, 'res'), p('res'))
    os.makedirs(p('res', 'mipmap-xxxhdpi')); os.makedirs(p('assets')); os.makedirs(p('cls'))
    icon, none = web.icon_px(), (0, 0, 0, 0)
    big = [[icon[(y - 104) // 7][(x - 104) // 7] if 104 <= x < 328 and 104 <= y < 328 else none for x in range(432)] for y in range(432)]
    open(p('res', 'mipmap-xxxhdpi', 'front.png'), 'wb').write(web.png(432, 432, big))
    shutil.copy(os.path.join(BUILD, 'Solitaire.html'), p('assets'))
    run(os.path.join(BT, 'aapt2.exe'), 'compile', '--dir', p('res'), '-o', p('res.zip'))
    run(os.path.join(BT, 'aapt2.exe'), 'link', '-I', JAR, '--manifest', os.path.join(SRC, 'AndroidManifest.xml'),
        '-A', p('assets'), '-o', p('a.apk'), p('res.zip'))
    run(os.path.join(JDK, 'bin', 'javac.exe'), '-nowarn', '--release', '11', '-cp', JAR, '-d', p('cls'),
        *glob.glob(os.path.join(SRC, 'java', '**', '*.java'), recursive=True))
    java('-cp', os.path.join(BT, 'lib', 'd8.jar'), 'com.android.tools.r8.D8', '--release', '--min-api', '26', '--lib', JAR,
         '--output', t, *glob.glob(p('cls', '**', '*.class'), recursive=True))
    with zipfile.ZipFile(p('a.apk'), 'a', zipfile.ZIP_DEFLATED) as z: z.write(p('classes.dex'), 'classes.dex')
    run(os.path.join(BT, 'zipalign.exe'), '-f', '4', p('a.apk'), p('b.apk'))
    out = os.path.join(BUILD, 'Solitaire.apk')
    java('-jar', os.path.join(BT, 'lib', 'apksigner.jar'), 'sign', '--ks', KEY, '--ks-pass', 'pass:android',
         '--v4-signing-enabled', 'false', '--out', out, p('b.apk'))
    java('-jar', os.path.join(BT, 'lib', 'apksigner.jar'), 'verify', out)
    print('APK', os.path.getsize(out) // 1024, 'kB')
