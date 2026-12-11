"""Fails when ratchet-server's CLIENT-CHANGES.md has entries newer than the one this extension reviewed.

Usage: check-client-changes.py CLIENT-CHANGES.md .github/client-changes.reviewed

An entry heading is "### <date> · <commit> · <kind>: <title>", newest first. Entries are compared
without the commit field, because a new entry says "(this commit)" until it is filled in.

A newer entry whose first "Impact:" line says plain "none" (followed by a period or the end of the
line) passes: it needs no work here. It is listed in the log, and the reviewed line does not move
for it. "Impact: none for ..." (a condition somebody must check), "optional", "required" and an
entry with no impact line still fail.
"""

import re
import sys

SEP = " · "


def key(heading):
    fields = heading[len("### ") :].strip().split(SEP)
    return SEP.join([fields[0]] + fields[2:]) if len(fields) >= 3 else SEP.join(fields)


IMPACT = re.compile(r"\bImpact:\s*(.*)$", re.IGNORECASE)
NONE = re.compile(r"none(?:\.|$)", re.IGNORECASE)


def impact_none(body):
    """True when the first "Impact:" line of an entry's body says plain "none"."""
    for line in body:
        m = IMPACT.search(line)
        if m:
            return NONE.match(m.group(1).strip()) is not None
    return False


def main(changes_path, reviewed_path):
    with open(changes_path, encoding="utf-8") as f:
        lines = f.read().splitlines()

    start = lines.index("## Changes") + 1 if "## Changes" in lines else 0
    entries = []  # the heading lines, newest first
    bodies = []  # the lines under each heading
    for line in lines[start:]:
        if line.startswith("### "):
            entries.append(line)
            bodies.append([])
        elif line.startswith("## ") and start:
            break  # the end of "## Changes"
        elif entries:
            bodies[-1].append(line)

    with open(reviewed_path, encoding="utf-8") as f:
        reviewed = [
            line.strip() for line in f if line.strip() and not line.startswith("#")
        ]

    if len(reviewed) != 1:
        print(f"::error::{reviewed_path} must hold exactly one entry, found {len(reviewed)}")
        return 1

    keys = [key(e) for e in entries]

    if reviewed[0] not in keys:
        print(
            f"::error::the reviewed entry is not in the server's CLIENT-CHANGES.md (was it "
            f"reworded?): {reviewed[0]}"
        )
        return 1

    newer_idx = range(keys.index(reviewed[0]))
    passed = [entries[i] for i in newer_idx if impact_none(bodies[i])]
    newer = [entries[i] for i in newer_idx if not impact_none(bodies[i])]

    if passed:
        print(
            f"Passed with \"Impact: none\" ({len(passed)}), no work needed here; {reviewed_path} "
            f"does not move for them:"
        )

        for e in passed:
            print(f"  {e[len('### '):]}")

    if newer:
        print(
            f"::error::ratchet-server has {len(newer)} CLIENT-CHANGES.md "
            f"{'entry' if len(newer) == 1 else 'entries'} this extension has not dealt with. Do the "
            f"extension work, then put the newest one in {reviewed_path}."
        )

        for e in newer:
            print(f"  {e[len('### '):]}")

        return 1

    print(f"Up to date with CLIENT-CHANGES.md: {reviewed[0]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1], sys.argv[2]))
