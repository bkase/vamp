<div align="center">

<a href="https://vamp.build"><img src="docs/pictures/launch.jpg" width="100%" alt="vamp: a vampire bat made of phones, in a crimson cave full of sleeping phones"></a>

# vamp

**Run compiled iPhone apps on Linux or Mac, fast. Built in Blood.**

Fork a running app 3,000 times. See every copy on one infinite canvas. Go hunt a bug.

### [Get early access at vamp.build](https://vamp.build)

[Try it](#try-it) · [What runs](#what-runs) · [Compatibility & limits](#compatibility--limits) · [How it works](#how-it-works) · [Docs](#docs)

</div>

vamp runs the app that `xcodebuild` made, unmodified, on **Linux (arm64)** or **macOS (Apple Silicon)**.
Its arm64 machine code runs natively on the CPU. Everything it calls (libSystem, the Objective-C and Swift
runtimes, Foundation, UIKit, SwiftUI and more) is written from scratch here, in
[Blood](https://github.com/anomalyco/blood). No Mac, no Xcode and no Apple code are needed at run time.

- **[Fork everything](#fork-everything):** copy a running app in well under a millisecond, thousands of times.
- **[One infinite canvas](#one-infinite-canvas):** every copy is live. Tap it, inspect it, fork it again.
- **[A native window on your Mac](#a-native-window-on-your-mac):** hundreds of copies side by side, drawn with Metal at up to 120 Hz.
- **[Fast end-to-end tests](#end-to-end-tests-45-times-faster):** 45 times faster on a real open-source suite.
- **[Bug hunting](#lets-hunt-a-bug):** state a rule, change the timing in every fork, replay what breaks.
- **[Hot reload](#hot-reload-that-keeps-its-place)** that keeps every phone where it was.

## Fork everything

A running app can be frozen and copied in well under a millisecond. Copies share all memory until they
change it, so a test does not have to start at the beginning, and thousands fit on one machine.

One end-to-end test of the Tasks app, played in 3,000 live copies at once:

| | |
|---|---|
| Start all 3,000 copies | 276 ms, 92 µs per fork |
| All of them done | 4.37 s later, 40 playing at a time |
| Work done | 60,000 acts, and 3,000 screens compared at the end, 0 wrong |
| Memory | about 1.4 MB per copy |

<sub>Measured on an NVIDIA GB10 (arm64, 128 GB), limited to 8 cores. The command is [below](#play-it-in-thousands-of-copies).</sub>

## One infinite canvas

![69 live copies of one app on the canvas, each on a different screen it found by itself](docs/pictures/explore.png)

One app exploring itself. Every phone is a live process you can tap in, inspect and fork again. The canvas runs in a
browser, so the phones can be on another machine.

## A native window on your Mac

![One app in hundreds of live copies side by side in the Mac window, each in a different state](docs/pictures/mac-window.jpg)

The same canvas in a window of its own, drawn by your Mac's graphics processor. Try something different in each copy.

<sub>On an M4 Max with 1,201 live phones, 300 of them busy and the canvas moving, the median time between frames was 8.33 ms,
which is 120 Hz. With nearly idle phones we measured about 60 Hz. [How to open it](#in-a-window-of-your-mac).</sub>

## End-to-end tests, 45 times faster

On a real open-source app's end-to-end suite, hundreds of UI tests:

| | |
|---|---|
| One Apple Simulator | about 3.5 hours (estimated) |
| vamp, with forks | **4 min 36 s** |

Tests that begin the same way share their beginning: do it once, then fork a live phone for each test. Time is virtual, so nothing
waits for an animation.

<sub>The suite was ported to [`nav`](nav), our language for tests. 538 of its 575 cases passed in that run; the time does not
mean that all did. Measured with 28 workers on one Linux arm64 machine, without 11 s of warm-up. Compiled XCTest bundles [run too](#run-its-tests), less quickly.</sub>

## Let's hunt a bug

Forks this cheap make new ways of testing practical. Say what must always hold, fork the moment before it matters, and change the
timing in every copy.

> One tap on Pay, one charge: **□ (charges ≤ taps)**

![A coffee app with $20.00 before Pay; beside it a copy that ends with $15.00 and one charge, and one with $10.00 and two charges](docs/pictures/hunt.jpg)

Here is a small coffee app of ours with a common mistake in it: when the bank is slow to answer, the app asks again. Of 120 copies,
each with a bank and a timing of its own, 2 were charged twice. Forked from the same moment with the same timing, both
did it again in 10 of 10 replays.

In [`nav`](nav) you write such rules as [laws](#write-tests-that-fork) that are checked after every step.
[Twins](#write-tests-that-fork) repeat a test with a disruption after each one, and
[the explorer](#find-every-screen) goes looking by itself.

## Hot reload that keeps its place

![Three phones on 1, 4 and 8 laps, before and after a color changed in the source](docs/pictures/hot-reload.png)

Save a source file and every phone on the canvas follows. Here one color changed; each phone kept its own
lap count. The canvas reported 22 ms for that reload.

## Look inside

![The inspector: the view tree of a SwiftUI app beside the phone, with one row selected](docs/pictures/inspect.png)

Pick anything on the screen and see where it is in the view tree, with its size, position and label, or
read the app's log.

## What runs

![SwiftUI grid, settings in dark mode, a web view, Metal shaders, and Core ML with SQLite and Core Data](docs/pictures/features.png)

- **Languages:** Swift, Objective-C, C, C++, Rust and React Native apps, as release or debug builds.
- **Frameworks:** SwiftUI, UIKit, Foundation, Swift Charts, SwiftData, Core Data, SQLite, Metal, Core ML,
  web views, widgets and app extensions, and more, each as far as apps have needed it.
- **Extensions** run as phones of their own: `vamp run MyApp.app/PlugIns/Widgets.appex`.
- **Builds:** arm64 builds for Apple's simulator and unencrypted `.ipa` files.

These are open-source apps as their authors published them:

![Code App, Yattee, Prisim, FileManager and Crate running](docs/pictures/real-apps.png)

<p align="center"><sub>
<a href="https://github.com/thebaselab/codeapp">Code App</a> ·
<a href="https://github.com/yattee/yattee">Yattee</a> ·
<a href="https://github.com/Alzaden/PrisimBrowser">Prisim</a> ·
<a href="https://github.com/xsxs18-dev/FileManager">FileManager</a> ·
<a href="https://github.com/oneamendez/crate">Crate</a>.
They belong to their authors and are not part of this repository.
</sub></p>

Of 46 such apps we tried, 45 get through a short series of taps without ending early. That is not a promise
that everything in them works: features that need a server, an account or special hardware do not.

## Try it

You need **Linux on arm64** or **macOS 15 or newer on Apple Silicon (arm64)**: the code of the apps is not translated.

### Prebuilt binaries

No Blood install is required.

**Homebrew**

```sh
brew install bkase/tap/vamp
vamp serve MyApp.app
```

**Tarball.** Take `vamp-VERSION-macos-arm64.tar.gz` or `vamp-VERSION-linux-arm64.tar.gz` (Linux needs
glibc 2.38 or newer, e.g. Ubuntu 24.04+) and `SHA256SUMS.txt` from [Releases](https://github.com/bkase/vamp/releases):

```sh
shasum -a 256 --ignore-missing -c SHA256SUMS.txt
tar -xzf vamp-*-arm64.tar.gz
./vamp-*-arm64/vamp serve MyApp.app
```

The binary is not notarized by Apple. If a browser downloaded it, macOS says that `vamp` was not opened, and
the command hangs until that is answered. Take the mark of the download off before you unpack it:

```sh
xattr -d com.apple.quarantine vamp-*-macos-arm64.tar.gz
```

If you have unpacked it already, `xattr -dr com.apple.quarantine vamp-*-macos-arm64` does the same for the folder.
`curl`, `gh` and Homebrew leave no such mark.

Keep `web` and `fonts` next to `vamp`; it looks for them there. A link to it from your `PATH` is fine.

**Docker**, on an arm64 machine. The image is built from this repository and brings a test app along:

```sh
git clone --depth 1 https://github.com/bkase/vamp && cd vamp
docker build -t vamp .
docker run --rm --init -p 127.0.0.1:8123:8123 vamp

# or with an app of yours
docker run --rm --init -p 127.0.0.1:8123:8123 -v "$PWD/MyApp.app:/MyApp.app:ro" \
    vamp serve --listen 0.0.0.0 /MyApp.app
```

Then open http://localhost:8123. Whoever reaches the port controls the app, so keep it on 127.0.0.1.

### Build from source

This was built with Blood 0.0.22; Blood is young, and other versions may not compile it.

```sh
curl -fsSL https://blood-lang.org/install.sh | sh
export PATH="$HOME/.blood/bin:$PATH"

git clone --depth 1 https://github.com/bkase/vamp && cd vamp
blood pkg fetch
blood build vamp.main -o build/vamp --lto thin         # a few minutes
sh web/build.sh                                        # the canvas

./build/vamp serve fixtures/swiftui/Tasks/release/Tasks.app
```

The examples below use `./build/vamp` and the test apps of a clone. With a prebuilt binary, write `vamp` instead, and
set `VAMP_BIN` to its path for tests.

### On the canvas

Open the address it prints. Tap in the phone, press `F` to fork it, `E` to let it explore itself, `I` to
inspect and `?` for the rest. To run an app of yours, build it with `xcodebuild -sdk iphonesimulator`, copy
the `.app` over and give its path instead.

### In a window of your Mac

`vamp-gpu` shows the canvas of a running `vamp serve` in a native window. It is not in the prebuilt downloads yet, so build it in a clone:

```sh
blood build vamp_gpu.main -o build/vamp-gpu
./build/vamp serve fixtures/swiftui/Shapes/release/Shapes.app      # in one terminal
./build/vamp-gpu                                                 # in another
```

It connects to `ws://127.0.0.1:8123/ws`; give another address if `serve` prints one.

> [!WARNING]
> **An app runs with your rights.** This is no sandbox: the app's code runs natively in a process of yours.
> Run apps you do not trust inside one, such as `bwrap --unshare-all`.

### Write tests that fork

Tests are written in Blood with [`nav`](nav). A test asks `vamp daemon` for a phone, says what to do and what
must hold, and forks the phone where things can go two ways:

```rust
test "a task is added" {
    provide { std.sys.Host, nav_sim.Live, nav_sim.Daemon("fixtures/swiftui/Tasks/release/Tasks.app"), nav.Choice.Fixed([]) } {
        nav.tap(nav.button("Finish Buy milk"))?
        nav.expect(nav.text("2 finished, 100 minutes left"))?
        nav.tap(nav.button("Add"))?
        nav.type_text("Feed the cat")?

        nav.branch("somebody changes their mind") {      // in a fork: this phone stays where it is
            nav.tap(nav.button("Cancel"))?
            nav.expect_gone(nav.text("Feed the cat"))?
        }?
        nav.tap(nav.button("Save"))?
        nav.expect(nav.text("2 finished, 115 minutes left"))?
    }
}
```

**Laws** hold all the time, not only where a test looks. Twins do the same with a disruption after each step,
and must end up on the same screen:

```rust
test "a new task is in the list, whatever comes between" {
    let saved = nav.tl.did("tap button \"Save\"")
    let law = nav.tl.Spec.new("what is saved is listed", nav.tl.leads_to_within(saved, nav.tl.shows(nav.text("Feed the cat")), 1000))
    provide {
        std.sys.Host, nav_sim.Live, nav_sim.Daemon("fixtures/swiftui/Tasks/release/Tasks.app")
        nav.Monitors.Of([law]), nav.Phone.Monitor, nav.Twist.Of(.None), nav.Phone.Adverse
    } {
        nav.unmoved_by([.LeaveAndReturn, .TextSizeAndBack]) {
            nav.tap(nav.button("Add"))?
            nav.type_text("Feed the cat")?
            nav.tap(nav.button("Save"))?
        }?
        for v in nav.Monitors.finish(nav.Phone.current()) { v.assert_ok()? }
    }
}
```

There are also laws about everything that could happen (`nav.tl.always_can`: home is never out of reach), laws
about numbers that say by how much they hold, and `nav.reach`, which finds the way to a screen by itself and
writes it to a lockfile. Time is virtual, so nothing waits for an animation.

| Package | What it does |
|---|---|
| [`nav`](nav) | The language: what is on the screen, what to do, laws, graphs. No FFI. |
| [`nav_sim`](nav_sim) | Phones of `vamp daemon`, for compiled apps; an explorer; lockfiles |
| [`nav_ui`](nav_ui) | The same for apps written with Blood's own UI, inside the test's process |
| [`examples`](examples) | Live E2E, temporal logic, Adverse Twin, Angelic hole & Go-Explore suites for `Tasks`, `Settings`, `Weather`, `Tiles`, `Shapes`, plus **Astral Observatory** (a mobile app built with Blood's `pkg/ui`) |

```sh
blood test nav_examples          # runs the compiled app and Blood pkg/ui suites
blood run nav_examples.main      # runs the live Tasks + Astral Observatory CLI showcase
```

A package of yours needs `nav` and `nav_sim` in its `deps`, the latter with `allow_ffi: true`, as in
[`examples/package.blood`](examples/package.blood). Tests start `build/vamp`, or what `VAMP_BIN` names.
[NAVIGATION_DSL.md](docs/NAVIGATION_DSL.md) has the whole design.

### Play it in thousands of copies

```sh
T=fixtures/swiftui/Tasks
./build/vamp stress $T/release/Tasks.app 3000 play $T/acts.json
```

Every copy does all of the acts, a JSON list of `nav.Act`, and all must end up with the same screen.

### Find every screen

```sh
./build/vamp explore $T/release/Tasks.app --screens 200 --out screens
```

Each copy tries one thing there is to do on a screen. You get a picture of every new screen, a test in Blood that
leads there (`001.blood`), and `graph.json`: all screens and what leads from one to another.

### Reload while you edit

```sh
sh fixtures/guests/build.sh tap         # needs LLVM 20 in ~/.local/llvm-20
./build/vamp serve build/guests/tap --build "sh fixtures/guests/build.sh tap" --watch fixtures/guests
```

Use your own build command and source folder in the same way.

### Run its tests

`./build/vamp xctest MyApp.app MyTests.xctest` runs a bundle of XCTest's that Xcode built for a simulator: `--list`,
`--only Class/test`, `--skip`, and `--json` for programs. UI tests (`XCUIApplication`) drive the app in a
`vamp daemon`: they find elements, tap, drag, type and take screenshots.

### Prepare HEIF-only asset catalogs

When Xcode builds for one device, a catalog can contain a HEIF image with no alternate
bitmap. If vamp reports an unsupported HEIF asset, run this on the build Mac.

```sh
python3 -I scripts/cache-heif.py MyApp.app --output build/heif
VAMP_HEIF_CACHE="$PWD/build/heif" ./build/vamp serve MyApp.app
```

The script uses `build/vamp` (override with `--vamp`) to read the app’s catalogs and
macOS `sips` to convert their HEIF pictures to PNG. It leaves the app untouched.
For Linux, copy the cache with the app and set `VAMP_HEIF_CACHE` to the new path.
Treat this directory like the app itself. It contains copies of its pictures.

Run the script again when the images change. Cache entries are named by the digest
of the original bytes, so existing entries for other builds can coexist. A readable
rendition in the catalog still takes precedence. This applies to named images in
`Assets.car`. It does not decode HEIF files loaded directly from disk or the network.

### See what is missing

`./build/vamp missing MyApp.app` lists what an app imports that is not written yet. Such a function
answers zero and is reported when it is called; `VAMP_STRICT=1` stops there. More switches are in
[ARCHITECTURE.md](docs/ARCHITECTURE.md).

## How it works

```mermaid
flowchart LR
    A["Your compiled .app<br>(arm64)"] --> B["Mach-O loader"]
    B --> C["App code runs<br>on the CPU"]
    C <--> D["Our libSystem, Swift,<br>UIKit, SwiftUI…"]
    D --> E["Display list"]
    E --> F["Canvas in the browser<br>(WebAssembly)"]
    C -- "freeze, then fork()" --> C
```

- **No emulator.** vamp routes each system function the app imports to our implementation, using Apple's binary interface.
- **All state lives in the app's own memory**, ours included. That is why an ordinary `fork()` copies a whole
  phone, and why a copy costs only the pages it writes to.
- **Phones never draw pixels.** They send what is on the screen as a list, and the browser or the Mac's graphics processor draws it.
- **It is all Blood**: simulator, renderer and canvas, apart from a small JavaScript shim for the browser and
  helper scripts for tests.

**Why Blood?** It has no global variables and no garbage collector, so all state of a phone lies at fixed addresses that
`fork()` shares copy-on-write, at about 90 µs a copy, and its effects and layers are what [`nav`](nav) is built from.
The prebuilt binaries need no Blood toolchain to run.

| Folder | What is in it |
|---|---|
| [`sim`](sim) | The simulator: loader, runtimes, frameworks, server, explorer, daemon for tests |
| [`nav`](nav), [`nav_sim`](nav_sim), [`nav_ui`](nav_ui), [`examples`](examples) | The language for tests, and the phones it drives |
| [`draw`](draw) | Fonts, display lists and turning them into pixels |
| [`viewer`](viewer), [`web`](web) | The canvas and its page |
| [`paint`](paint), [`gpu_host`](gpu_host) | The canvas drawn with Metal, in a window of the Mac's own |
| [`fixtures`](fixtures) | Test apps with their source, some of them compiled, and what they should print |

## Compatibility & Limits

This is a prototype. "Runs" means as far as apps have needed it, not that all of a framework is there.

| | Runs today | Current limits |
|---|---|---|
| **Languages** | Swift, Objective-C, C, C++, Rust, React Native | arm64 only |
| **Builds** | Release and debug builds for the simulator; `.ipa` files that are not encrypted | Encrypted apps from the App Store are refused |
| **UI** | SwiftUI, UIKit, Swift Charts | One phone, 402 by 874 points, with the look of OS 18; no iPad or other sizes |
| **Letters and symbols** | Text layout uses character widths measured on Apple's simulator | Drawn with Inter, not San Francisco, and symbols of our own: no match pixel for pixel |
| **System and data** | Foundation, SwiftData, Core Data, SQLite | Hundreds of rarely used system functions are missing |
| **Graphics and models** | Metal, Core ML | Only what apps have needed so far |
| **Web views** | Pages with scripts, modules, workers, canvas, WebGL and WebAssembly, in an engine of our own | It is smaller than a real browser's, and pages from the internet do not load; those of a server at `127.0.0.1` do |
| **Extensions** | Widgets and app extensions, each as a phone of its own | They do not share an app group with their app |
| **Network** | An app can talk to a server inside itself, and with `VAMP_HOST_LOOPBACK=1` over HTTP and web sockets to one at `127.0.0.1`, also in web views | No internet: requests fail as they do offline. Services that need an account, such as CloudKit, refuse |

It is for tests before a merge and for feedback while you or an agent work. Signing, final QA on a real iPhone and
App Store submission still need Apple's tools.

## Tests

```sh
blood test                               # unit tests
blood test nav_examples                  # whole apps, driven with nav
sh fixtures/guests/check.sh              # Objective-C, C and C++ apps; needs LLVM 20 in ~/.local/llvm-20
python3 -I fixtures/serve_test.py        # the server, as a browser uses it
```

## Docs

[Architecture](docs/ARCHITECTURE.md) · [Tests: navigation and temporal logic](docs/NAVIGATION_DSL.md) ·
[SwiftUI](docs/SWIFTUI.md) · [Charts](docs/CHARTS.md) ·
[Letters and fonts](docs/LETTERS.md) · [Databases](docs/STORE.md) · [Protocol of the canvas](docs/PROTOCOL.md)

## Provenance & License

This repository contains no Apple source code, SDK headers, frameworks, simulator runtimes, fonts or SF Symbols
outlines. Every runtime, framework and icon is written from scratch, guided by public documentation, open
specifications and measurements of behavior. [CLEAN_ROOM.md](CLEAN_ROOM.md) says exactly what is here, what is not and how
compatibility is reached; [CONTRIBUTING.md](CONTRIBUTING.md) has the rules for contributions.

[Apache 2.0](LICENSE) covers everything written here. See [NOTICE](NOTICE) for third-party open data and font
attributions (SCOWL, Unicode 16.0, and the open fonts in [`fonts`](fonts) and [`fixtures/fonts`](fixtures/fonts)),
and [SECURITY.md](SECURITY.md) for guidance on sandboxing untrusted apps.
iPhone, Mac, macOS, Metal, Xcode, SwiftUI and UIKit are trademarks of Apple Inc. This is an independent project with no connection to Apple.

## Get early access

Everything here is Apache 2.0 and stays so. We are also building services on top of it: fast CI on Linux arm64, and bug hunts that run
for you. **[Sign up at vamp.build](https://vamp.build)**, or fork it right here.

Does your app need something that is not there yet? Run `vamp missing YourApp.app` and
[open an issue](https://github.com/bkase/vamp/issues) with what it lists.
