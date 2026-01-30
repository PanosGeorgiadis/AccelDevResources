#!/usr/bin/env python3
"""
build_order.py

Reads package dependencies and prints a valid build order (topological sort, Kahn's allgorithm).

Input format (one line per package):
0:
1: 0
2: 0
3: 1, 2
4: 3

Example usage:
- From a file:
    python build_order.py input.txt

- From stdin:
    cat input.txt | python build_order.py

- Or use the built-in example by running without arguments.
"""

import sys
import argparse
from collections import defaultdict, deque

def parse_lines(lines):
    deps = {}
    for raw in lines:
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        if ":" not in line:
            raise ValueError(f"Invalid line (missing ':'): {line}")
        left, right = line.split(":", 1)
        pkg = left.strip()
        if pkg == "":
            raise ValueError(f"Empty package id in line: {line}")
        # Allow integer package ids or strings; try int conversion
        try:
            pkg = int(pkg)
        except ValueError:
            pass
        right = right.strip()
        if right == "":
            deps_list = []
        else:
            deps_list = [d.strip() for d in right.split(",") if d.strip()]
            # convert to ints when possible
            new = []
            for d in deps_list:
                try:
                    new.append(int(d))
                except ValueError:
                    new.append(d)
            deps_list = new
        deps[pkg] = deps_list
    return deps

def find_build_order(deps):
    # Create set of all nodes (packages and dependencies)
    nodes = set(deps.keys())
    for v in deps.values():
        nodes.update(v)

    # adjacency: from node -> list of dependents (i.e., edges dep -> pkg)
    adj = defaultdict(list)
    indegree = {n: 0 for n in nodes}

    for pkg, requires in deps.items():
        for r in requires:
            adj[r].append(pkg)
            indegree[pkg] += 1

    q = deque([n for n, d in indegree.items() if d == 0])
    order = []
    while q:
        n = q.popleft()
        order.append(n)
        for m in adj[n]:
            indegree[m] -= 1
            if indegree[m] == 0:
                q.append(m)

    if len(order) != len(nodes):
        # find nodes involved in cycle (indegree > 0)
        cycle_nodes = [n for n, d in indegree.items() if d > 0]
        raise RuntimeError(f"Cycle detected or missing dependency among: {cycle_nodes}")
    return order

def main():
    parser = argparse.ArgumentParser(description="Compute build order from package dependencies.")
    parser.add_argument("file", nargs="?", help="Optional input file (defaults to stdin).")
    args = parser.parse_args()

    if args.file:
        with open(args.file, "r", encoding="utf-8") as f:
            lines = f.readlines()
    else:
        if sys.stdin.isatty():
            # No file and no stdin piped: use example
            lines = [
                "0:\n",
                "1: 0\n",
                "2: 0\n",
                "3: 1, 2\n",
                "4: 3\n",
            ]
            print("No input provided — using built-in example:")
            print("".join(lines))
        else:
            lines = sys.stdin.readlines()

    try:
        deps = parse_lines(lines)
        order = find_build_order(deps)
        print(", ".join(str(x) for x in order))
    except Exception as e:
        print("Error:", e, file=sys.stderr)
        sys.exit(1)

if __name__ == "__main__":
    main()