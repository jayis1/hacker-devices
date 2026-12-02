# Release Balance verification record

Author: jayis1.

Executed on 2026-12-02 in the jayis1/hacker-devices checkout, starting from main commit a1dcd92287f586bbe51caf334bcac47c1b18cfc2. The initial worktree was clean, origin identified the intended repository, remote HEAD named main, and `git pull --ff-only` reported already up to date. No temporary task branch was created. Publication is on main, not a separate hardware tree or another repository.

## Executed software checks

- Arm GCC 14.2.1 / GNU Make: `make -C firmware all test` compiled and linked the real Cortex-M4 target, with `-Wall -Wextra -Werror`. The ELF is ARM ELF32, EABI5 soft-float, executable entry 0x08000175. Linked size: text 3644 bytes, data 0, BSS 1692. ELF/BIN/map are reproducible ignored build outputs, not committed binaries.
- Host GCC 14.2.0: engine tests passed 141544 independently evaluated release-ticket oracle transitions. The oracle explores repeated operations through depth eight and stores explicit release totals and independent live flags, rather than deriving history from production admission counts. The new tied-low-tag release test first failed against the inherited fixed-rank implementation, then passed after the policy change.
- Engine testing also covers the full occupancy/history comparison cube, vacant candidates, immediate singleton renewal, retained drain history, less-served incumbents, allowed catch-up, interface ambiguity, duplicate/orphan events, skipped samples, halt immutability, repeated timestamps, timestamp wrap, serializer bounds and atomic rollback at observation-counter exhaustion. Engine tests ran with address and undefined-behavior sanitizers.
- UART tests passed bounded-buffer submission, timeout, recovery and timestamp-wrap checks. Scheduler tests passed lost boot transmission, periodic late-attachment compatibility, timeout accounting and watchdog-startup-fault serialization. These use controlled host board/transport implementations; they are not physical MCU execution.
- Python 3.13.5: `xvfb-run -a /usr/bin/python3 -m unittest discover -s tests -p 'test_*.py' -v` passed 21 tests. This includes 28116 independent legal sparse-prefix comparisons, release-history cubes, CRC-valid impossible hidden renewals, numeric-rank independence, vacant-peer exclusion, catch-up limits and barriers removed by a real intervening peer release.
- Actual Tk event-loop tests passed all three screens, real C-encoder replay, batched history display, synthetic PTY connection/hangup, double-connect refusal, terminal-attribute restoration, invalid-device handling, private JSON export and overwrite refusal. Export contents and mode 0600 were read back. Transport inputs are synthetic, not device captures.
- `python3 -m compileall -q app tests tools` passed. `tools/check_release.py` verified the README threshold, production C threshold, format-compatible jayis1 credit, required CAD files and whitespace. At the initial gate the README had 3524 whitespace-delimited words and production `.c` files had 595 nonblank lines after comments were stripped. Counts exclude tests and headers.

## Executed CAD and reference checks

- KiCad CLI 9.0.2 and system Python pcbnew bindings regenerated the design using `tools/generate_hardware.py`.
- `tools/check_hardware.py` reported zero ERC violations, zero DRC violations and zero unconnected items.
- Fresh schematic XML netlist, saved netlist, PCB and connectivity manifest agree on 14 components, 30 electrical pads and nine nets. Component values and full footprint library identities agree as well.
- The schematic was exported to SVG, rendered to PNG using rsvg-convert and visually inspected. All four series/pulldown channels, target headers, MCU harness, ground-only connector, reference/value labels and jayis1 title credit are visible. No waived ERC/DRC violations are needed.
- ST's UM1724 Rev 17 was downloaded directly from the manufacturer. Table 16, pages 44–45, confirms CN8 pins 1–4 map to PA0, PA1, PA4 and PB0, and PA2 is USART2_TX. Section 7.10 confirms the default VCP arrangement: SB13/SB14 ON and SB62/SB63 OFF. The actual purchased board revision and solder-bridge state still require inspection. The reference download stays outside version control; no third-party document is reattributed to jayis1.

Reference: https://www.st.com/resource/en/user_manual/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf

## Review and limitations

This was standalone-owner execution with advisory review, not full collective verification. A separate read-only review found no concrete policy or sparse-bound defect and identified the missing verification record before this file was added. The owner performed the writes, builds, GUI/export checks and CAD validation. No peer was delegated repository-writing work.

Physical assembly, firmware programming, input voltage/loading, oscillator accuracy, actual capture timing, missed-pulse behavior, watchdog recovery on silicon, USB interoperability, enclosure durability, ESD, EMC and regulatory compliance remain unverified. Only the passive carrier is implemented in CAD; the MCU, USB bridge, regulation and SWD belong to the external Nucleo module. Passive ERC cannot validate that module or its power arrangement.

Endpoint validation is necessary rather than a complete proof of reachability or hidden-history ordering. CRC is not authentication. There is no persistent boot identity, secure update path or cryptographic evidence. All live identities must be actual eligible cleanup candidates; otherwise the fairness interpretation is invalid. Advancing halted timestamps are transport progress, not continuing acquisition. No claim of physical erasure, exploitability, elapsed-time fairness or worldwide novelty is made.
