# Wait Cycle verification record

Author: jayis1.

## Scope and status

Unbuilt engineering prototype; software execution and native CAD validation only. This was an owner-executed run with advisory review, not a full collective hardware review. Only this device directory changed. The repository was initially clean at 6e02c7278a3dbb93892487cdd6c44121336de9bb on main; `git pull --ff-only origin main` reported already up to date. The remote advertised main as its default branch. No task branch was created. Publication is verified separately after commit rather than embedding a self-referential commit identifier here.

## Executed commands and results

1. `make -C wait-cycle/firmware clean all test` — exit 0.
   - GNU Arm GCC 14.2.1, Cortex-M4 Thumb, soft-float, C11, warnings treated as errors.
   - Real STM32F401RE startup/vector/linker build produced ELF and binary.
   - Target size: text 3164 bytes, data 0 bytes, BSS 1660 bytes.
   - Address/undefined sanitizer engine tests passed: all 256 ordered stable-vector transitions, 4096 three-plateau histories against a separate segment/adjacency oracle, inclusive persistence threshold, recovery, independent-channel chatter, rejected glitch, gap abandonment/requalification, duplicate timestamp, timer wrap, transactional exhaustion and serialization rejection.
   - UART register-model tests passed: buffer bounds, busy refusal, timeout, recovery and timestamp wrap.
   - Production scheduler test passed: one-shot boot, periodic late-attachment policy, status output and watchdog-failed startup.

2. `xvfb-run -a /usr/bin/python3 -m unittest discover -s wait-cycle/tests -p test_app.py -v` — exit 0; 12 tests passed.
   - Real C encoder fixtures parsed with zero errors and no frozen-session reason.
   - Additional real-encoder gap/requalification and terminal exhaustion fixtures passed. The exhaustion fixture explicitly seeds a boundary counter; it is not a measured lifetime trace.
   - CRC-valid invalid snapshots and sparse transitions rejected, including impossible gap budgets, too-fast requalification, unsupported first terminal transitions, maximum growth without exposure, and a threshold crossed just before segment closure.
   - Real Tk event loop with paced Linux pseudo-terminal delivery exercised the Ledger, History and Integrity tabs, duplicate connection refusal, disconnect, restored termios, reconnect clearing, actual PTY hangup, non-TTY failure and replay.
   - Bounded regular-file replay, FIFO rejection, oversized-file rejection, private mode-0600 JSON export, overwrite refusal, partial-frame accounting and injected setup-failure terminal restoration passed.
   - Mock host clock exercised freshness and buffered-backlog rejection. Fixtures and clock mocks are synthetic software tests, not physical measurements.

3. `/usr/bin/python3 wait-cycle/tools/generate_hardware.py` followed by `/usr/bin/python3 wait-cycle/tools/check_hardware.py` — exit 0 using KiCad 9.0.2.
   - ERC: zero violations.
   - DRC: zero violations; zero unconnected items.
   - Fresh exported schematic XML, saved netlist, actual PCB and manifest agree on fourteen references, thirty pads, nine nets, component values and full footprint identities.
   - Native schematic exported to PDF and SVG. PDF raster visually inspected: four signal channels, series/pulldown resistors, input headers, ground-only header and MCU header are legible, with no observed label collisions. These temporary renders are not deliverable CAD sources.

4. `python3 wait-cycle/tools/check_release.py` — passed before this record was added: 3304 README words and 523 nonblank, noncomment production C lines, excluding headers and tests. All then-present 33 deliverables carried jayis1 attribution. This record adds one attributed deliverable; the release gate is rerun before publication.

5. `git diff --check` — exit 0. Final staged scope and attribution are reviewed before commit. No CI workflow, vendored dependency, credential, capture or binary build artifact is intentionally included.

## Review findings resolved

Read-only advisory review found three companion-validation gaps. Regression tests first reproduced acceptance of impossible missed-tick budgets, missed persistence credit when a segment closed between snapshots, and unsupported terminal reasons. The owner added acquired-sample/requalification bounds, threshold accounting through closure or abandonment, watchdog-startup restrictions, and a necessary exhaustion-time bound. All regressions subsequently passed. Sparse validation remains a set of necessary consistency checks, not a complete reconstruction of every possible hidden history.

## Manufacturer checks and tooling limitations

ST UM1724 revision 17 was downloaded directly and its text inspected. Table 16 confirms NUCLEO-F401RE CN8 A0/PA0, A1/PA1, A2/PA4 and A3/PB0. Section 7.10 confirms default USART2/ST-LINK routing with SB13/SB14 on and SB62/SB63 off. The actual purchased board revision still requires inspection. No supplier stock or physical component fit was verified.

The configured web extractor could not extract URLs, so the manufacturer PDF was fetched directly instead. CairoSVG was unavailable; native KiCad PDF export and pdftoppm provided the inspected raster. The GitHub CLI had no authenticated session; ordinary Git HTTPS remote reads and publication use the repository's existing credential mechanism, without reading or displaying credential files.

## Not performed

Fabrication, assembly, continuity measurements, MCU programming, silicon execution, input loading/threshold tests, power-sequencing tests, calibrated timing, watchdog reset measurements, brownout, physical USB interoperability, enclosure fit, thermal qualification, ESD/EMC and regulatory acceptance were not performed. No real target was attached. No exploit, credential collection, network attack or target actuation occurred. Passing these checks does not prove a diagnostic adapter truthful, a target deadlocked, or the assembly safe for deployment.
