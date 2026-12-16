"""Read-only evidence and original-source checks. Uses only Python 3.10+ stdlib."""
from collections import Counter
from hashlib import sha256
import json
from pathlib import Path
import re
from zipfile import ZipFile

HERE = Path(__file__).resolve().parent
DOCS = HERE.parent
SOURCE = Path("D:/Main01")
CHECKPOINT = DOCS.parent / "Checkpoints" / "Main01-local.zip"
EXPECTED_ZIP = "47deb1a47271d58e218cd31e3697a7c692717950895d1b735714b469fb2ee288"


def check(condition, message):
    if not condition:
        raise SystemExit("FAIL " + message)


def read(stem):
    return json.loads((HERE / (stem + ".json")).read_text(encoding="utf-8"))


def source_check():
    baseline = read("source-sha256")
    files = [SOURCE / "Main01.uproject"]
    for folder in ("Config", "Content", "Plugins", "Source"):
        files.extend(p for p in (SOURCE / folder).rglob("*") if p.is_file())
    current = {}
    for path in files:
        check(path.is_file() and path.resolve().is_relative_to(SOURCE.resolve()),
              "source missing or outside expected project")
        current[path.relative_to(SOURCE).as_posix()] = [
            path.stat().st_size, sha256(path.read_bytes()).hexdigest()]
    check(current == baseline and len(current) == 245, "source inventory changed")
    check(sha256(CHECKPOINT.read_bytes()).hexdigest() == EXPECTED_ZIP, "checkpoint digest")
    with ZipFile(CHECKPOINT) as z:
        check(Counter(z.namelist()) == Counter(current.keys()), "archive members")
        changed = [k for k, (_, digest) in current.items() if sha256(z.read(k)).hexdigest() != digest]
        check(changed == ["Config/DefaultEngine.ini"], "unexpected archive differences")
        config = z.read(changed[0])
        check(b"SecurityToken=" not in config and b"bEnablePlugin=False" in config,
              "archive config sanitization")
    print("PASS 245 original hashes and sanitized checkpoint")


def evidence_check():
    tools = read("lab-tools")
    check(tools["instance"]["projectFile"] == "D:/Main001/Lab/Main01.uproject", "wrong target")
    sets = tools["toolsets"]
    modes = Counter(mode for group in sets.values() for mode in group.values())
    check(len(sets) == 120 and modes == {"read": 970, "write": 1297, "execute": 90},
          "tool inventory")
    check(len(read("observed-assets")) == 238, "asset inventory")
    missing = read("observed-references")
    check(len(missing) == 7 and sum("hard_game" in x for x in missing.values()) == 1,
          "dependency classification")
    core, extra, systems = [read("observed-" + name)
                            for name in ("confirm", "confirm_extra", "systems")]
    check(sum(map(len, (core, extra, systems))) == 93, "fixture count")
    check(all("result" in r and "error" not in r for group in (core, extra, systems)
              for r in group.values()), "fixture errors")
    check(core["duplicate_class"]["result"] == "World" and core["playing"]["result"]
          and not core["stopped"]["result"], "level and PIE")
    check(any(w["worldType"] == "PIE" and w["playerCount"] == 1
              for w in core["worlds"]["result"]), "player count")
    check(core["widget_compiled"]["result"] and "AuditPulse" in core["graph"]["result"]["dsl"],
          "widget and graph")
    check(json.loads(extra["roundtrip"]["result"]) == [True, True, 42], "save round trip")
    check(json.loads(extra["input"]["result"]) == [12, 13, "J", True], "input mapping")
    check(systems["end"]["result"] == 72 and systems["fps_check"]["result"]["numerator"] == 24,
          "sequence")
    check(read("compiler")["exit"] == 0, "compiler")
    play = read("play")
    check(play["horizontal_cm"] > 1 and len(play["frames"]) == 8, "play test")
    check(read("render-reads")["GetFrameTimings"]["returnValue"]["gpuMs"] > 0,
          "rendered GPU timing")
    for filename in ("direct-editor.png", "play.png", "viewport.png"):
        data = (HERE / filename).read_bytes()
        check(data.startswith(b"\x89PNG\r\n\x1a\n") and len(data) > 1000, filename)
    check(len(read("corroboration")["ToolsetRegistry.AgentSkillToolset.ListSkills"]
              ["response"]["returnValue"]) == 85, "skill count")
    print("PASS inventory, recorded result checks and compiler record")


def doc_check():
    names = ("AI-STUDIO-AUDIT AI-STUDIO-ARCHITECTURE MCP-CAPABILITY-MATRIX TOOL-COMPARISON "
             "ASSET-GENERATION-PIPELINE VISUAL-DEVELOPMENT-WORKFLOW INSTALLATION-PLAN "
             "SECURITY-AND-LICENSING PERFORMANCE-BUDGET HACKATHON-STRATEGY PHASE-0-REPORT").split()
    docs = {name: (DOCS / (name + ".md")).read_text(encoding="utf-8") for name in names}
    for name, text in docs.items():
        check(len(text) > 800 and text.count(chr(96) * 3) % 2 == 0, "document " + name)
        for ref in re.findall(r"\]\(([^)]+)\)", text):
            if not ref.startswith(("https://", "http://", "#")):
                check((DOCS / ref.split("#")[0]).is_file(), "broken local link " + ref)
    rows = [line.split("|") for line in docs["MCP-CAPABILITY-MATRIX"].splitlines()
            if re.match(r"^\| \d+ \|", line)]
    check([int(r[1]) for r in rows] == list(range(1, 31)), "matrix coverage")
    counts = Counter(r[3].strip() for r in rows)
    check(set(counts) <= {"VERIFIED WORKING", "AVAILABLE BUT UNTESTED",
                          "PARTIALLY SUPPORTED", "UNSUPPORTED", "BLOCKED"}, "status")
    weights = re.findall(r"^\| [^|]+ \| (\d+) \|", docs["HACKATHON-STRATEGY"], re.M)
    check(len(weights) == 10 and sum(map(int, weights)) == 100, "rubric")
    print("PASS 11 documents, local links and scorecard", dict(counts))


if __name__ == "__main__":
    source_check()
    evidence_check()
    doc_check()
