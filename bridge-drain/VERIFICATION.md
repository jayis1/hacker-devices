# Bridge Drain verification

Author: jayis1.

## Scope and evidence

This run was performed by the standalone owner in degraded review mode. Supplied peer reports were advisory; they did not inspect the implementation. The owner performed implementation, tests, CAD checks and final review. No independent implementation-review signoff or physical prototype validation is claimed.

The publication run recovered the untracked bridge-drain directory left by an interrupted execution of this same authorized task. Its provenance was confirmed against the original task transcript before adoption; no unrelated work was staged. On recovery, `git pull --ff-only` reported already up to date at ff4b2ee1e6e6f702d14dbd71595f377156355e48. Origin fetch and push both named jayis1/hacker-devices; remote HEAD named main. No temporary task branch was created and daily-ideas was not accessed or changed. All software and CAD acceptance checks below were rerun against the recovered files, including a clean firmware rebuild. The recovery inventory covered 158 device README files; the release-topology search matched only this design, and the closest Edge Fit, Rank Drain and Release Balance contracts were inspected directly.

## Executed software checks

- `make -C bridge-drain/firmware clean all test`: PASS with Arm GCC 14.2.1, Cortex-M4 Thumb soft-float, C11 and warnings as errors. ELF text 3656 bytes, data 0 bytes, BSS 1692 bytes; BIN generated. This verifies target compilation/linking, not flashing or physical execution.
- Engine test: 142,888 transitions through repeated operation words of depth eight compared against an independent Boolean-array connected-component oracle. Additional checks cover every occupied set, disconnected runs, nonwrapping endpoints, eligibility changes, repeated singleton reuse, malformed interfaces, duplicate/orphan events, acquisition gaps, timestamp wrap, frozen halt and transactional exhaustion. Address/undefined-behavior sanitizers passed.
- UART test: bounded submissions, overlap rejection, one-byte service, timeout, recovery and timestamp wrap passed against mapped host registers. This is not a physical USART test.
- Production main-loop test: lost boot, repeating policy for late attachment, transmit timeout and watchdog startup failure passed using controlled board functions.
- `xvfb-run -a /usr/bin/python3 -m unittest discover -s bridge-drain/tests -p 'test_*.py' -v`: 21 tests passed. Independent enumeration checked 26,748 legal sparse prefix pairs.
- Companion regressions reject checksum-valid hidden bridge release/reentry behind two continuous neighbors, permit a neighbor to return first, and validate orphan/duplicate fault context. Continuing TRACK cannot omit acquired observations; HALT timestamps never make evidence live.
- Real C engine/encoder fixtures passed through the production Python parser and actual Tk event loop. Linux pseudo-terminals exercised serial reads, disconnect, terminal attribute restoration, constructor failure, double-connect refusal, all three screens, replay and private JSON export. Synthetic fixture records are not physical GPIO or USB captures.
- `python3 -m compileall -q bridge-drain/app bridge-drain/tests bridge-drain/tools`: PASS.
- `python3 bridge-drain/tools/check_release.py`: PASS; 3567 README words and 599 nonblank, comment-stripped production C lines, excluding headers and tests. The checker enforces jayis1 attribution in every deliverable, required KiCad files, private-key-marker exclusion and whitespace checks.

## Executed CAD checks

KiCad CLI 9.0.2 and system Python pcbnew bindings were used.

- `/usr/bin/python3 bridge-drain/tools/generate_hardware.py`: the interrupted implementation run generated the native schematic, routed board, project, authored symbol library, library table, manifest and saved XML netlist. Recovery validated these existing artifacts directly rather than regenerating their identifiers.
- `/usr/bin/python3 bridge-drain/tools/check_hardware.py`: ERC zero violations; DRC zero violations and zero unconnected items. No rule exceptions were needed.
- Fresh schematic XML, saved XML, actual PCB pads and manifest agree on 14 components, 30 pads and 9 nets. Values and complete library-qualified footprint identities were also compared.
- Fresh native schematic SVG export succeeded. The SVG was rasterized with rsvg-convert and visually inspected: four labelled input channels, series/pulldown arrangement, ground-only connector, MCU harness, title and jayis1 attribution are visible without apparent label collisions.

The board is a passive harness carrier for an external purchased NUCLEO-F401RE, not a standalone MCU board. Passive-only ERC does not validate the external module's power, solder bridges, harness or voltage compatibility.

## Review boundaries and remaining physical work

Originality is repository-relative. Edge Fit constrains free-run splitting on admission; Bridge Drain instead constrains occupied-run splitting on release and permits every vacant admission. The reused carrier and platform code are acknowledged in README.md; no new electrical topology or globally novel graph algorithm is claimed.

Sparse companion validation enforces necessary bounds, not complete hidden-history reconstruction. Initial endpoint validity does not prove a reachable boot history. CRC is not authentication. There is no persistent boot identifier; some missed resets are indistinguishable. Diagnostic declarations are trusted and can be forged or omitted by a malicious target.

No fabrication, component procurement, assembly, MCU programming, electrical interoperability, measured power consumption, timing calibration, watchdog hardware recovery, ESD/EMC assessment or regulatory testing occurred. Those are physical acceptance gates, not represented by software test results. The design is an unbuilt engineering prototype and must remain so labelled until bench evidence exists.

Commit and remote publication are verified outside this file to avoid embedding a self-referential commit identifier. Final reporting must confirm the remote default branch contains the release commit and the worktree is clean.
