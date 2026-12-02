# Pair Overlap verification

Author: jayis1

Validation date: 2026-12-02 UTC. Status: unbuilt engineering prototype; software and native CAD validation completed, not physical product qualification.

## Recovery and review scope

The repository is jayis1/hacker-devices, with configured remote default branch main. `git pull --ff-only origin main` completed before recovery. The existing untracked pair-overlap directory was traced to an interrupted execution of this same authorized device task. It was recovered rather than discarded or duplicated. No other device directory was changed. The inspected nearest contracts were Paired Lead, Retire Distance and Bank Separation; their cumulative admission skew, admission-age and forbidden co-residency rules differ from this per-lifetime required-overlap rule. Originality is scoped to the inspected repository, not a worldwide prior-art search.

This was standalone-owner execution with advisory review, not full collective validation. A read-only code review identified missing-acquisition acceptance in continuing TRACK telemetry and unsupported exhaustion/watchdog-startup claims. New C and Python regressions failed against the recovered sources before the corresponding validation changes. All listed tests then passed. Initial snapshot validation remains a set of necessary invariants rather than a complete boot-to-snapshot reachability proof, as documented in README.md.

## Executed commands and results

Commands below run from the device directory unless otherwise stated.

- `make -C firmware clean all test`: PASS. GNU Arm Embedded GCC 14.2.1 compiled and linked Cortex-M4 firmware with warnings treated as errors, then objcopy produced the binary. Linked sections: 3,840 bytes text, zero initialized data, 1,692 bytes BSS. BSS does not include runtime stack consumption; stack timing and high-water measurements require hardware.
- Engine test with address and undefined-behavior sanitizers: PASS, 80,617 independent interval-oracle prefixes plus drain, wrong-pair, retained-credit, renewal, gap, simultaneous-strobe, transactional exhaustion, timer-wrap and encoder-boundary cases.
- Serial test with undefined-behavior sanitizer: PASS for bounds, timeout, recovery and timestamp wrap.
- Production-main scheduler test with undefined-behavior sanitizer: PASS for periodic late-attachment policy, lost boot transmission, timeout and watchdog startup.
- `/usr/bin/python3 -m unittest discover -s tests -p test_app.py -v`: PASS, 11 tests. Includes real C-encoder records, sparse legal histories, CRC-valid impossible credit transitions, missing-acquisition rejection, terminal-reason evidence, hidden-operation cap, bounded replay, FIFO rejection, private export, overwrite refusal and reset/halt evidence handling.
- `xvfb-run -a /usr/bin/python3 tests/test_gui.py`: PASS. Real Tk event loop with synthetic C records and Linux pseudo-terminals exercised Ledger, History and Integrity tabs, reconnect, replay, export and hangup. This does not constitute a physical USB/MCU integration test.
- `/usr/bin/python3 tools/check_hardware.py`: PASS with KiCad 9.0.2. ERC: zero violations. DRC: zero violations and zero unconnected items. Fresh schematic netlist, saved netlist, manifest and actual PCB pads agree: 14 components, 30 pads, nine nets, including values and full footprint identities.
- `kicad-cli sch export svg`: PASS. The resulting SVG was converted with rsvg-convert and visually inspected. References, values, net labels and author/title block are readable without collisions. Native schematic uses real passive symbols and named-net connections; it does not pretend the separately purchased development module is integrated onto this carrier.
- `/usr/bin/python3 tools/check_release.py`: PASS before adding this report: 3,100 README words, 609 nonblank production C lines after comment removal, 34 attributed deliverables. The report adds one attributed deliverable; the release gate is rerun before commit.
- `git diff --check`: PASS. Release gate also checks author attribution, required CAD filenames and private-key markers. Build products, Python caches and KiCad local preferences are ignored.

Host compiler: GCC 14.2.0. Application/test interpreter: Python 3.13.5. No downloaded application dependencies or radio services are required. The optional CairoSVG renderer was unavailable; installed rsvg-convert successfully performed the actual rendering conversion instead.

## Interpretation and outstanding physical work

These are real tool results, not simulations presented as electrical measurements. Test stimulus and pseudo-terminal streams are explicitly synthetic. ERC/DRC and exact connectivity establish inspectable CAD consistency under the installed rules, not connector orientation on purchased parts, physical manufacture, signal integrity, regulatory compliance or suitability for an arbitrary target.

Before operation, fabricate and inspect the carrier; confirm footprints and connector orientation against purchased parts; measure continuity, resistance and ground offsets; verify the exact Nucleo revision and solder-bridge configuration; program the intended image; measure input levels, loading, UART timing, acquisition latency and watchdog behavior; then correlate a harmless owner-controlled trace with an independent logic analyzer. No hardware was available for these checks in this run. There is no galvanic isolation, certified protection, active target control or security attestation. Authorized low-energy bench use only.

Publication is performed on main after the final staged-scope and release checks. The final response reports the commit only after remote readback; this document does not pre-claim a successful push.
