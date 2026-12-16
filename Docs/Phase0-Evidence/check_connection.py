"""Read-only, single-host UE 5.9 diagnostic. No discovery outside the configured loopback port."""
import argparse
import http.client
import json
import os
from pathlib import Path
import subprocess
import sys


def require(ok, message):
    if not ok:
        raise RuntimeError(message)


def owner():
    netstat = Path(os.environ["SystemRoot"]) / "System32/netstat.exe"
    raw = subprocess.check_output([str(netstat), "-ano", "-p", "tcp"], timeout=8)
    rows = [line.split() for line in raw.decode("ascii", "ignore").splitlines()]
    matching = [row for row in rows if len(row) == 5 and row[0] == "TCP"
                and row[1].endswith(":8765") and row[2] == "0.0.0.0:0"]
    require(len(matching) == 1 and matching[0][1] == "127.0.0.1:8765",
            "No unique IPv4 loopback listener at 127.0.0.1:8765")
    return int(matching[0][-1])


def check(project, pid):
    require(project.suffix.lower() == ".uproject" and project.is_file(), "Expected a project file")
    require(pid > 0 and owner() == pid, "Port is owned by a different process")
    headers = {"Content-Type": "application/json", "Accept": "application/json, text/event-stream"}

    def request(method, params, number):
        body = dict(jsonrpc="2.0", method=method, params=params)
        if number is not None:
            body["id"] = number
        conn = http.client.HTTPConnection("127.0.0.1", 8765, timeout=6)
        try:
            conn.request("POST", "/mcp", json.dumps(body), headers)
            res = conn.getresponse()
            require(res.status in (200, 202, 204), f"HTTP {res.status}")
            if method == "initialize" and res.getheader("Mcp-Session-Id"):
                headers["Mcp-Session-Id"] = res.getheader("Mcp-Session-Id")
            if number is None:
                return None
            require(res.getheader("Content-Type", "").startswith("application/json"),
                    "Expected a JSON response from Unreal")
            raw = res.read(1048577)
            require(len(raw) <= 1048576, "Unexpectedly large response")
            reply = json.loads(raw)
            require(reply.get("id") == number and "result" in reply, f"{method} failed")
            require(not reply["result"].get("isError"), f"{method} tool failed")
            return reply["result"]
        finally:
            conn.close()

    hello = request("initialize", dict(protocolVersion="2025-06-18", capabilities={},
                                       clientInfo=dict(name="phase0-read", version="1")), 1)
    require(hello["serverInfo"]["name"] == "unreal-mcp", "Wrong server")
    info = hello["_meta"]["com.epicgames.unrealengine/instance"]
    require(info["processId"] == pid and Path(info["projectFile"]).resolve() == project.resolve(),
            "Project path or process ID mismatch")
    require(info["engineVersion"] == "5.9.0-61469031", "Engine version changed, reassess schemas")
    require(hello["protocolVersion"] == "2025-06-18", "Protocol change")
    headers["MCP-Protocol-Version"] = hello["protocolVersion"]
    request("notifications/initialized", {}, None)
    names = sorted(tool["name"] for tool in request("tools/list", {}, 2)["tools"])
    require("call_tool" in names and owner() == pid, "Dispatch unavailable or listener changed")
    def read_tool(group, tool, number):
        require(owner() == pid, "Listener changed")
        response = request("tools/call", dict(name="call_tool", arguments=dict(
            toolset_name=group, tool_name=tool, arguments={})), number)
        payload = response.get("structuredContent")
        if payload is None:
            payload = json.loads(response["content"][0]["text"])
        return payload["returnValue"]

    playing = read_tool("EditorToolset.EditorAppToolset", "IsPIERunning", 3)
    if playing:
        worlds = read_tool("SceneCaptureToolset.SceneCaptureToolset", "ListWorlds", 4)
        maps = [w["mapPath"] for w in worlds if w["worldType"] == "Editor"]
        require(len(maps) == 1, "Expected one editor world")
        level = maps[0]
    else:
        level = read_tool("EditorToolset.LevelToolset", "GetCurrentLevel", 4)
    require(isinstance(level, str) and level.startswith("/"), "No loaded level")
    print(json.dumps(dict(pid=pid, project=str(project.resolve()), engine=info["engineVersion"],
                          metaTools=names, playing=playing, level=level), indent=2))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("project", type=Path)
    parser.add_argument("pid", type=int)
    args = parser.parse_args()
    try:
        check(args.project, args.pid)
    except RuntimeError as exc:
        sys.exit("STOP " + str(exc))
    except (OSError, ValueError, KeyError, AttributeError, IndexError, TypeError,
            http.client.HTTPException, subprocess.SubprocessError) as exc:
        sys.exit("STOP diagnostic failure " + type(exc).__name__)
