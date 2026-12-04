# Writer Fence — Pending-Writer Reader-Barging Witness

Author and creator: jayis1. Hardware revision A. Protocol WF1. Firmware, application, and tests: GPL-2.0-only. Hardware tools: MIT. Authored carrier design: CERN-OHL-S-2.0.

Status: unbuilt engineering prototype. This package provides cross-linked STM32 firmware, native KiCad schematic and routed carrier board, and a working Linux desktop companion. Software and CAD checks are documented in VERIFICATION.md. No fabricated board, flashed MCU, measured electrical behavior, or calibrated timing is claimed. This is a diagnostic observer, not a lock implementation, security enforcement point, or safety interlock.

## Purpose and practical utility

Writer Fence observes a narrow but important concurrency boundary: once a writer has declared pending work, may a new reader enter the protected resource? A writer-preference reader/writer lock normally permits existing readers to finish but prevents fresh readers from repeatedly extending their shared ownership ahead of a waiting writer. A flawed fast path can preserve perfect writer/reader mutual exclusion while still admitting those new readers. Ordinary overlap alarms miss that defect because no writer has entered yet.

The device watches four owner-provided, deliberately slow diagnostic outputs: writer pending, writer ownership, reader zero ownership, and reader one ownership. It distinguishes lawful reader sharing, continued incumbent readership, fresh reader barging, unsupported writer admission, and writer/reader ownership collision. Its ledger retains totals and coverage through ordinary policy findings. It does not generate requests or modify the target schedule.

A practical target is a laboratory appliance whose ordinary inspection workers read a configuration while a revocation or policy-update worker needs exclusive access. An attacker-controlled workload might keep generating permitted reads, exposing an admission defect that delays the update. The observer supplies bounded evidence that readers entered after pending-writer indication; it does not prove malicious intent, actual revocation failure, or a particular exploit. The owner supplies a safe workload through normal development interfaces and controls the diagnostic adapter.

An illustrative trace first admits reader zero, then reader one. Both are legitimate. The writer-pending indication rises while both remain inside: no new finding occurs because the contract is nonpreemptive. Reader zero leaves and then reenters while reader one and writer-pending remain asserted. That reentry increments reader barging. After both readers drain, a writer admission with previously established pending indication is legitimate. Removing pending indication during an already held writer does not create another admission or retroactively classify it as orphaned.

## Originality within this repository

The default branch was pulled and device directories inventoried before recovery of this interrupted design. Searches for writer-preference, writer-fence, and reader-barging contracts found no existing README equivalent. The closest full designs inspected were Read Share and Admission Priority. Read Share reconstructs tagged ownership from acquire/release strobes and permits shared readers; it has no pending-writer indication and therefore cannot detect readers extending a cohort ahead of waiting exclusive work. Admission Priority compares two request/grant pairs under fixed priority but does not permit two independent reader owners to share.

Writer Fence instead consumes persistent ownership levels for two readers and one writer, uses a fourth signal to fence only fresh readers, and separates admission classification from independently observed writer/reader overlap. Its meaningful distinction is the pending-writer rule with nonpreemptive incumbents, not a renamed overlap counter. A read-sharing trace can pass all compatibility checks and still violate this new policy. A held reader across pending assertion remains valid, while the same reader leaving and returning is a fresh admission that must be checked again.

Reader/writer locks and writer preference are established concepts. No worldwide novelty or patentability claim is made. The project reuses jayis1-authored startup, passive carrier topology, transmitter, CRC pattern, and desktop transport from Admission Priority. The new engine, contract mapping, evidence interpretation, tests, and workflow implement a different measurement. Each directory is self-contained at runtime. Standard footprint geometry retains its upstream provenance; project attribution does not claim invention of connector dimensions or manufacturer peripherals.

## Authorized use, attack surface, and threat model

Use only on equipment you own or have explicit written authorization to assess. The authorization must include diagnostic modification, physical attachment, exact test points, allowed workloads, interruption risk, and evidence retention. Network assessment permission alone does not grant permission to open an appliance. Begin with an isolated development fixture and disconnect consequential actuators. Do not attach this unisolated prototype to production access controls, medical systems, vehicles, machinery, mains-related circuits, or unidentified field wiring.

The assessed attack surface is the boundary between pending exclusive work and effective reader admission. Relevant defects include stale pending-state checks, reader fast paths bypassing a queue gate, premature pending withdrawal, and ownership handover without observable separation. The device neither creates those defects nor supplies exploitation traffic. It has no target command receiver, radio, network service, payload capture, credential collection, persistence, stealth mode, jamming, or cloud upload.

Diagnostic binding is the main trust assumption. OWNER_W and READER signals must represent effective critical-section ownership, not requests, queued tasks, or optimistic selection variables. PENDING_W must cover the interval during which new readers are contractually barred. The owner must review adapter source and corroborate it against an independent trace or functional measurement. A dishonest adapter can tell any story. A pending writer may be canceled, and ownership may remain held after request withdrawal; these are distinct from a new admission.

The operator, harness, observer image, Nucleo board, programming interface, and workstation are trusted. Replay and serial inputs are parsed as untrusted bytes. CRC detects accidental corruption, not authenticity. There is no secure element, signed log, authenticated pairing, encrypted evidence, persistent boot identifier, secure boot, or protected update system. Physical programming access can replace firmware. Receive-only describes this implementation rather than an irreversible hardware data diode.

A missing wire tends low and can masquerade as an idle input. Ground loops, shorts, loading, and back-power can disturb a target even without deliberate transmission. Stop if attaching the fixture changes target behavior, creates heat, or produces unexpected resets. A clean capture is not proof of correct locking, complete observation, absence of starvation, or exploit resistance. RAM evidence is lost on reset. Retain plaintext reports according to engagement rules; deleting a file is not a guarantee of secure erasure.

## Hardware specifications and electrical envelope

The external compute module is an ST NUCLEO-F401RE, MB1136 family, with STM32F401RET6 Cortex-M4, 512 KiB flash, and 96 KiB SRAM. Firmware assumes reset-default nominal 16 MHz HSI and a one-millisecond SysTick. USART2 sends 115200 baud, eight data bits, no parity, one stop bit through PA2 to the ST-LINK virtual COM bridge. USART reception is disabled. The purchased module supplies regulation, decoupling, reset, USB connectivity, and SWD programming. These functions are not silently omitted from the passive carrier.

The custom carrier measures 80 by 70 mm with two copper layers and nominal 1.6 mm thickness. It has fourteen through-hole components, thirty electrical pads, nine nets, a closed outline, and routed connectivity. Tracks are 0.3 mm; the project declares 0.2 mm clearance and through vias with 0.8 mm diameter and 0.4 mm drill. No enclosure or mounting holes are provided. Use a nonconductive tray, strain relief, and short labeled leads. This is a harness-connected board, not a pin-compatible stacking shield.

| Reference | Quantity | Specification |
| --- | --- | --- |
| External module | 1 | NUCLEO-F401RE; verify purchased board revision |
| R1, R3, R5, R7 | 4 | 100 kOhm, 1%, 0.25 W axial pulldown |
| R2, R4, R6, R8 | 4 | 1 kOhm, 1%, 0.25 W axial series resistor |
| J1, J3–J6 | 5 | 1x2 vertical 2.54 mm through-hole header |
| J2 | 1 | 1x4 vertical 2.54 mm through-hole header |
| Harness and support | 1 set | Insulated labeled leads and nonconductive support |

Resistor footprints use DIN0207 bodies and 7.62 mm lead spacing. Check purchased parts against supplier mechanical drawings. There is no battery, charger, FPGA, radio, antenna, analog sensor, target power output, active level shifter, or isolated supply. Plan a conservative 5 V USB source capable of 500 mA for the development assembly, subject to the Nucleo manual and jumper configuration. Actual current, USB compliance, EMC, and regulatory suitability remain unmeasured.

| Bit | Function | Target input | MCU-side header | Nucleo connection |
| --- | --- | --- | --- | --- |
| 0 | PENDING_W | J3.1 | J2.1 | CN8 A0 / PA0 |
| 1 | OWNER_W | J4.1 | J2.2 | CN8 A1 / PA1 |
| 2 | READER_0 | J5.1 | J2.3 | CN8 A2 / PA4 |
| 3 | READER_1 | J6.1 | J2.4 | CN8 A3 / PB0 |
| none | Ground | J3–J6.2 | J1, both pins | Nucleo GND |

Both J1 pins are ground, never supply inputs. J2 contains only the four signals. Connect a separate Nucleo ground lead to J1. Names ending in `_IN` denote target-side nodes before the series resistors; unsuffixed names denote MCU-side nodes with pulldowns. Confirm pin-one orientation with continuity measurements, not lead colors.

Only known common-ground nominal zero-to-3.3 V push-pull outputs are supported. Each target sees a nominal 101 kOhm resistor path to ground, before leakage, source impedance, and capacitance. The series resistor is not a qualified overvoltage barrier. There is no isolation, dedicated ESD clamp, surge protection, fuse, reverse-current blocker, or hot-plug guarantee. Five-volt, negative, 1.8 V, differential, open-drain without a reviewed pull-up, relay, and unknown-voltage signals are excluded.

Power the observer before enabling target indications; remove indications before observer power. Otherwise input protection structures may back-power the module. USB ground is connected to target ground. Verify compatible ground potential, loading, thresholds, and sequencing with independent instruments before interpreting evidence.

## Architecture and block diagram

```text
Owner-controlled lab target             Passive carrier          Nucleo
PENDING_W --- J3.1 -------------------- 1k --+--- J2.1 ----------- PA0
OWNER_W ----- J4.1 -------------------- 1k --+--- J2.2 ----------- PA1
READER_0 ---- J5.1 -------------------- 1k --+--- J2.3 ----------- PA4
READER_1 ---- J6.1 -------------------- 1k --+--- J2.4 ----------- PB0
                                             | each input
                                            100k
                                             |
Ground ------ J3..J6.2 ---------------------- GND --- J1 -------- USB GND

GPIO reads -> continuity guard -> independent input qualification
           -> independent writer/reader overlap observation
           -> all-owners-low baseline -> fresh ownership edges
           -> collision / writer setup / reader fence classification
           -> transactional counters -> WF1 CRC encoder -> USART2 TX
           -> ST-LINK USB -> Linux Ledger / History / Integrity
```

GPIOA and GPIOB are separate reads, not an atomic latch. This is not a processor-speed bus analyzer or metastability detector. Start with twenty-millisecond diagnostic plateaus, generous setup, and distinct neutral intervals, then validate the adapter waveform independently. Short pulses can disappear between samples or fail qualification. Qualification can shift apparent ordering. No inference about exact electrical simultaneity, calibrated duration, or unseen activity is justified.

## Firmware contract and design decisions

Each channel qualifies independently. A candidate is first observed and then must match for three unchanged one-millisecond intervals; four samples establish a replacement. Previously qualified levels persist while new candidates settle. Duplicate calls in one tick do nothing. Independent qualification prevents pending-writer chatter from hiding stable writer/reader overlap. It does not reconstruct events that were never sampled.

At startup admission correlation waits until every channel qualifies and all three ownership signals are low. Pending-writer may be either level. Attaching to a held owner does not invent an admission. Once established, readiness persists until acquisition loss or halt; ordinary input chatter does not erase the baseline. The separate overlap observer needs only a qualified high writer and at least one qualified high reader, so it can report conflict before pending-writer has ever qualified.

After baseline, each ownership low-to-high transition counts one admission. A simultaneous rise of all three owners counts three admissions, not one vector event. Writer admissions increment writers; either reader increments readers. Every admission belongs to exactly one class, in this precedence order:

1. Collided: incompatible ownership is high in either adjacent qualified observation. A writer conflicts with either reader; a reader conflicts only with the writer. Two readers may enter together. Direct writer/reader handover is conservatively collided even if no sampled overlap exists, because the order of release and admission is not established.
2. Orphan: a new writer lacks pending-writer high in both previous and incoming qualified observations. Simultaneous pending assertion does not prove prior request setup. Readers have no request wires and cannot produce orphan findings.
3. Barge: a new reader sees pending-writer high in either adjacent qualified observation. Both simultaneous pending arrival and withdrawal conservatively fence that new reader. This is a reader-preference violation under the declared policy, not proof of unauthorized data access.
4. Accepted: none of these conditions applies.

Existing readers are never reclassified when pending-writer changes. A held writer is not reclassified when pending is withdrawn. There is no maximum ownership duration, waiting-age counter, service deadline, writer queue reconstruction, recursive lock support, or upgrade/downgrade protocol. A stuck incumbent can delay the writer indefinitely without any fresh reader barging. A fair or phase-fair lock may intentionally admit readers under a different rule; do not use this instrument to label an incompatible policy defective.

Overlap accounting is independent of admission classes. Each new observed writer-plus-reader episode increments overlaps. Every qualified overlap observation increments overlap_ticks. Switching between readers while at least one remains high keeps the same episode. Reader-only sharing never counts as overlap. Direct handover can increment collided without overlap, and attachment into conflict can increment overlap without any counted admission. These are observation counts and segments, not calibrated milliseconds or necessarily distinct physical incidents.

A skipped acquisition tick increments gaps and missed, clears qualification and readiness, and retains history. Correlation requires a newly observed all-owners-low baseline. Held post-gap owners cannot masquerade as new admissions. Overlap observation can resume independently after its relevant channels requalify; an acquisition gap may split one physical conflict into multiple observed episodes. Unsigned timestamp wrap is supported, but an entirely unobserved full timestamp cycle cannot be detected from modular time alone.

Counters use unsigned 32-bit storage. Each sample updates a ledger copy and commits only if every increment fits. On exhaustion, the prior evidence survives, a terminal fault is set, and readiness, validity, and current overlap clear. Subsequent status timestamps and saturating transmit-failure diagnostics can advance, but measurement counters remain frozen. Watchdog startup failure also halts before telemetry. The engine does not allocate memory, schedule an RTOS, receive commands, or write a filesystem.

The bounded UART driver services at most one ready byte per call and abandons a blocked frame after one hundred milliseconds. Startup initializes data and BSS, installs the vector table, and enters the real scheduler. The linker targets F401RE flash/RAM and reserves stack headroom. Local SWD programming is the intended update/recovery mechanism; no authenticated remote updater is implemented.

## Companion application and protocol

Run `python3 writer-fence/app/console.py` from the repository root on Linux with Python Tk installed. No pip dependencies, web server, or network account are required. Enter the serial path and select New live. The app opens read-only, configures 115200 8N1, flushes queued input, refuses a second live connection, and restores terminal attributes when possible. A failed open preserves evidence. A successful new connection clears previous numeric summaries immediately. Disconnect preserves provenance and retained measurements but removes live status.

Ledger displays fields, named faults, and correlation readiness. History displays up to 256 accepted snapshots. Integrity shows source, live/replay origin, parser errors, compatibility, age, reset indications, and freeze reason. Replay accepts a regular file bounded to two MiB and cannot be mistaken for live acquisition. Export JSON creates a new mode-0600 file, refuses overwrite and final-path symlinks, and includes metadata even when no admissions occurred. Permissions are not encryption or host-compromise protection.

WF1 frames contain ASCII bodies followed by an asterisk, four uppercase hexadecimal CRC digits, and LF. CRC-16/CCITT-FALSE starts at 0xffff, uses polynomial 0x1021, and covers the body before the asterisk. B reports reset-register flags once. P reports `3,1,2,1`: qualification intervals, nominal sample period, reader count, writer count. P repeats approximately once per second for late host attachment and never resets host history. S is offered approximately every hundred milliseconds with fields in this order:

```text
now levels valid halted faults gaps missed ready observed starts accepted
orphans barges collided writers readers overlaps overlap_ticks collision_active
baselines tx_fail
```

Fault values 1, 2, 4, 8, 16, and 32 mean orphan writer, reader barging, collision/direct handover, sample gap, exhaustion, and watchdog unavailable. Starts equals accepted plus orphans plus barges plus collided, and also writers plus readers. Orphans cannot exceed writers; barges cannot exceed readers. Baselines cannot exceed gaps plus one. Observed counts fully qualified samples, whether ready or not. Encoder and companion enforce these necessary consistency conditions; they do not prove every sparse history is realizable or authenticate the source.

Live transport indication requires compatible policy, an open connection, two advancing status timestamps, and recent progress. It does not imply acquisition readiness or a healthy nonhalted engine; those fields are shown separately. Duplicate timestamps do not refresh freshness. Contradictory duplicates, counter rollback, disappearing sticky faults, impossible growth, and changing halted evidence freeze the session. A boot after evidence also freezes rather than erases the previous run. Some resets remain indistinguishable without a persistent boot identifier.

A reception pause exceeding one second freezes live evidence. Cumulative host/device progress divergence uses a half-second allowance plus five percent of elapsed host time, with the additional allowance capped at half a second. This prevents gradually growing backlog from earning unlimited tolerance, but uncalibrated HSI drift may require conservative reconnects. Initial fixed transport delay remains unknown. Malformed lines count as errors; the complete WF1 marker resynchronizes truncated frames. Replay checks partial tails at EOF and requires at least one compatible status. There is no retransmission or acknowledgment.

## Build and verification workflow

Requirements are GNU Make, Arm embedded GCC with newlib/nosys, native GCC, Python 3 and Tk, Xvfb for headless GUI tests, and KiCad 9 CLI/Python bindings with standard footprints. From the repository root:

```sh
make -C writer-fence/firmware clean all test
xvfb-run -a /usr/bin/python3 -m unittest discover -s writer-fence/tests -p test_app.py -v
/usr/bin/python3 writer-fence/tools/check_hardware.py
python3 writer-fence/tools/check_release.py
```

The target outputs are ignored ELF, binary, and map files under firmware/build. Tests execute the production engine, encoder, scheduler, and serial driver using synthetic inputs or register models. The engine oracle enumerates every stable before/after ownership vector. It covers permitted sharing, incumbent nonpreemption, fresh barging, writer setup, simultaneous edges, direct handover, gaps, startup chatter, timestamp wrap, and transactional exhaustion. This is not execution on silicon.

App tests feed the actual C encoder output into the parser and through Linux pseudo-terminals using the real Tk event loop. They exercise all three screens, paced reception, reset and duplicate handling, malformed evidence, export permissions, overwrite refusal, bounded replay, disconnect, reconnect, failed non-TTY connection, and hangup. The fixture is synthetic, not a captured measurement. CAD validation runs fatal ERC/DRC and compares every schematic netlist reference/pin/net, value, and footprint with the PCB and manifest. Passive ERC cannot validate external power or input voltage.

Manufacturer references are ST UM1724 for MB1136 Nucleo-64 boards, RM0368 for STM32F401 peripherals, and the STM32F401xD/xE datasheet. UM1724 documents default USART2 virtual COM routing with SB13/SB14 on and SB62/SB63 off; inspect the actual board revision before relying on that routing. Verify A0–A3 mapping, power selection, reset behavior, and connector orientation against the purchased module.

## Research use cases and physical acceptance

A red team can use an owner-approved read-heavy workload to test whether maintenance pending actually prevents new readership, without collecting application contents. A penetration tester can compare pre-fix and post-fix captures of the same diagnostic scenario. A security researcher can distinguish writer preference from reader preference and document whether a supposed fix merely suppresses writer/reader overlap while leaving admission bypasses intact. None of these uses automatically demonstrates privilege escalation or data disclosure.

For a controlled trial, first establish all owners low. Admit both readers and verify sharing without collision. Assert pending-writer while readers remain and confirm no retrospective barging. Release one reader and reenter it while pending persists, then verify the fresh barge. Drain both readers, retain pending, and admit the writer. Finally compare a neutral-separated handover with a direct handover to demonstrate the conservative ordering rule. Record the target revision, adapter source, observer build, workload, wiring, and independent trace alongside exported counters.

Before fabrication, review the rendered schematic, footprints, board outline, and actual supplier dimensions. Before attachment, inspect for shorts and verify every resistor and ground path. Program the isolated Nucleo through the owner's normal ST-LINK procedure, then check every input bit and serial output. Measure loading, thresholds, power sequencing, watchdog recovery, oscillator error, cross-port skew, and USB behavior. Fabrication, flashing, electrical bring-up, brownout, thermal behavior, enclosure fit, ESD/EMC, and regulatory acceptance remain separate work. Passing software and CAD checks does not make this prototype production-ready or establish that a target's security policy is correct.
