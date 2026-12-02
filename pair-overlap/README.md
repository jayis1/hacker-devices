# Pair Overlap — Per-Lifetime Partner Co-Residency Witness

Author and creator: jayis1. Hardware revision A. Protocol PO1, partner-map revision 1.

Status: unbuilt engineering prototype. This directory supplies target-linked C firmware, a Linux graphical companion, and a routed native KiCad passive carrier for an external NUCLEO-F401RE. Executed checks appear in VERIFICATION.md. Fabrication, physical programming, electrical qualification, calibrated timing and real-target interoperability remain unverified. This is an observation instrument, not an access controller, safety interlock, memory reclamation mechanism or security certificate.

Original firmware, application and tests: GPL-2.0-only. Original CAD utilities: MIT. Original carrier design: CERN-OHL-S-2.0. Purchased modules, installed toolchains and standard footprint libraries retain their upstream provenance and licenses.

## Purpose and practical value

Pair Overlap checks a lifecycle promise that cumulative counters and instantaneous occupancy cannot establish: before a resource is released, did its current lifetime ever overlap its designated partner's residency? Four exclusive resources form fixed pairs zero/one and two/three. Admission begins a lifetime. While both partners are resident, each earns a remembered overlap credit. Either can subsequently leave first. The remaining partner retains its credit, but releasing and renewing a resource starts a new lifetime with no inherited credit.

A useful security research experiment concerns coupled audit and protected-operation reservations. A development controller may promise that an operation reservation cannot retire until an associated audit reservation has existed concurrently. A cancellation branch might mistakenly treat an audit reservation from a previous lifetime as sufficient, or consult a global activity flag that another pair can satisfy. Pair Overlap exposes those narrowly defined mistakes using deliberately exported diagnostic signals. It records no audit payloads, passwords, keys, packets or protected memory.

The promise must be justified by the target owner. Co-residency does not prove successful auditing, matching transaction contents, durable storage, consent, identity, or completion. Both partners can perform unrelated work and still overlap. The instrument is useful precisely as a small independent witness of one declared condition, to be combined with source review and separate functional tests rather than promoted into proof of security.

Authorized researchers can compare a correct implementation against a benign faulty emulator. Red teams can demonstrate stale-lifetime credit reuse under an approved, non-destructive workload on a disconnected development target. Penetration testers can replay the same owner-controlled test after remediation and check that the previously observed contradiction no longer appears. The instrument itself neither generates these workloads nor sends target commands.

## Originality within this repository

The configured jayis1/hacker-devices default branch was pulled and device directories and README titles inventoried. The closest lifecycle and paired-resource contracts were inspected. Pair Overlap was recovered from interrupted output of this same scheduled task, not adopted from an unrelated project. Its directory was not already tracked on the default branch.

Paired Lead bounds the difference between partners' cumulative admissions and permits immediate release; this instrument instead demands concurrent presence during each individual lifetime. Retire Distance requires later admissions before release and cannot completely drain under its fixed contract; this design permits complete drain and requires the correct partner rather than any two later admissions. Slot Alias only checks duplicate and orphan ownership. Bank Separation forbids selected co-residency, whereas Pair Overlap requires selected co-residency to have occurred before release. These contracts distinguish concrete traces, not merely product names.

For example, allocate zero then release zero is legal for the first lifetime under Paired Lead but rejected here. Allocate zero, one, release zero, release one is legal here and fully drains the pool; it does not satisfy Retire Distance's two-subsequent-admission rule. Allocate zero, two, three, release zero remains invalid here even though unrelated resources have been active. The distinctive contribution is per-lifetime remembered partner evidence, its fault interpretation and the matching firmware and companion checks. No global prior-art or patentability claim is made.

Startup, register definitions, serial transport, CRC framing, passive carrier layout and desktop transport intentionally reuse jayis1-authored infrastructure from Retire Distance. Those platform elements are not claimed as novel electrical inventions. Internal UQ identifiers are inherited local implementation names. PO1 is the external compatibility boundary; sibling protocols are not interchangeable. All required runtime files are contained in this device directory.

## Exact state contract

The operator independently establishes that all four target resources are free before starting an observation history. Quiet diagnostic wires alone cannot prove this premise. An allocation of vacant tag t increments its cumulative use count and marks it active. The partner is t XOR 1. If that partner is already active, both current lifetimes receive overlap credit. Otherwise the new lifetime starts uncredited. An allocation of an already occupied identity is a duplicate finding, even when other conditions might also be wrong.

A release first checks occupancy. A vacant resource produces an orphan finding. An occupied resource without overlap credit produces a release-without-partner finding. An accepted release clears only that resource's occupancy and credit; it does not revoke its partner's already-earned credit. It increments completed releases. The last release from a nonempty pool increments rounds, meaning completed occupancy episodes, not matching records, synchronized pairs or completed security transactions.

Consider allocate zero, allocate one, release zero, allocate zero, release one, release zero. The first overlap credits both initial lifetimes. Zero's renewal is credited because one is still resident at that admission. One can then leave, and the renewed zero retains its credit and can leave too. By contrast, after both zero and one leave, renewing zero alone cannot inherit either earlier overlap. It must meet one again. Repeated renewals alongside a continuously resident partner are permitted; there is no one-to-one matching or consumption of the partner's credit.

The first contradiction halts semantic tracking. The observer counts the rejected indication but retains the previously accepted resource state. This does not mean the target rejected its own operation: the target may already have done something inconsistent with the promise. Diagnostic faults, acquisition loss and counter exhaustion also halt tracking. Export evidence and establish a new controlled baseline before restarting; silence does not repair lost continuity.

## Attack surface, threat model and legal boundaries

Use only on equipment you own or have explicit written authorization to assess. Written scope should cover diagnostic firmware changes, enclosure access, common-ground attachment, identity mapping, permitted workloads, stop conditions and evidence retention. Software testing permission does not automatically authorize electrical modification. Begin with an emulator or expendable low-energy development target, disconnected from actuators and production dependencies.

The investigated surface is lifecycle bookkeeping: credit retained across renewal, credit assigned to the wrong partner, global overlap substituted for pair-specific evidence, a cancellation path bypassing the check, or an adapter reporting requested rather than accepted operations. Tags must represent four unique resources. Hashing many resources into four identifiers invalidates the interpretation. The adapter must preserve all relevant operations and their ordering, including returns.

The operator, adapter, harness, MCU firmware and workstation are trusted. A malicious target can fabricate every indication. Missing pulses can conceal operations. CRC detects accidental corruption, not forgery. There is no authentication, encrypted transport, secure boot, signed evidence, trusted wall clock or persistent boot identifier. Physical ST-LINK access can replace the observer firmware. Keep debug access and evidence files within the engagement's authorized custody controls.

Receive-only refers to the supplied target-facing pin configuration and application behavior, not an irreversible hardware data diode. Reprogrammed GPIO can drive through the resistors. Common-ground attachment can load or back-power equipment. There is no galvanic isolation, dedicated ESD suppression, surge protection or safety certification. Never attach to mains-related circuits, deployed access controls, medical devices, vehicles, hazardous machinery or unknown field wiring. Stop if attachment changes behavior, signal levels, temperature or grounding conditions.

## Hardware specifications and bill of materials

The active module is ST NUCLEO-F401RE with STM32F401RET6 Cortex-M4, 512 KiB flash and 96 KiB SRAM. Firmware assumes reset-default nominal 16 MHz HSI and nominal one-millisecond SysTick. USART2 transmits at 115200 baud, eight data bits, no parity and one stop bit through PA2 to the module's ST-LINK virtual COM bridge. USART receive is disabled. The purchased module provides regulation, decoupling, reset, USB, boot configuration and SWD programming; the carrier is not presented as a standalone MCU motherboard.

The passive carrier is 80 by 70 mm, two copper layers, nominal 1.6 mm thickness, with 0.3 mm tracks. Fourteen through-hole components have thirty connected pads across nine nets. It connects through labelled harness wires, not as a mechanically stacking shield. There is no FPGA, radio, battery, charger, analog sensor, storage card or target power output. No enclosure or mounting holes are supplied; insulated supports, underside protection and cable strain relief are required.

| References | Value and purpose |
| --- | --- |
| R1, R3, R5, R7 | 100 kOhm, 1%, quarter-watt axial pulldowns |
| R2, R4, R6, R8 | 1 kOhm, 1%, quarter-watt axial series resistors |
| J1 | 1x2 2.54 mm header, both contacts ground |
| J2 | 1x4 2.54 mm header, MCU-side signals |
| J3, J4, J5, J6 | 1x2 2.54 mm headers, target signal then ground |
| External module | NUCLEO-F401RE, purchased and verified separately |

Resistors use DIN0207 footprints with 7.62 mm lead spacing. Match purchased body dimensions and lead diameters before fabrication. Headers use standard KiCad vertical single-row footprints; verify mating orientation instead of relying on wire color. Procurement availability and prices have not been checked.

| Signal | Target contact | MCU-side contact | Nucleo mapping |
| --- | --- | --- | --- |
| TAG0 | J3.1 | J2.1 | CN8.1 / A0 / PA0 |
| TAG1 | J4.1 | J2.2 | CN8.2 / A1 / PA1 |
| ALLOCATE | J5.1 | J2.3 | CN8.3 / A2 / PA4 |
| RELEASE | J6.1 | J2.4 | CN8.4 / A3 / PB0 |

Each target connector's second contact is ground. J2 has no ground contact, so separately join Nucleo ground to J1. Both J1 contacts are ground, never supply. Each target signal passes through 1 kOhm to the MCU node, with 100 kOhm from that node to ground. A disconnected input reads low and cannot be distinguished from a genuine low indication.

Only known common-ground, nominal zero-to-3.3 V push-pull logic is supported. Five-volt, negative, differential, 1.8 V and arbitrary field signals are outside scope. Power the observer before asserting target outputs and disable those outputs before removing observer power. The resistors do not make overvoltage or hot-plug safe. Cable capacitance, leakage, ground offset and input thresholds require assembled measurements. The carrier routes no supply rail and cannot power the target.

Power the module through its supported ST-LINK USB arrangement. Reserve a conservative 5 V, 500 mA source allowance for the complete module and bridge, subject to the purchased board's configuration and USB rules; this is a planning allowance, not measured consumption. Verify jumpers, solder bridges and VCP routing against ST UM1724 for the actual board revision. Additional references are RM0368 and the STM32F401xD/xE datasheet. Manufacturer reference: https://www.st.com/en/evaluation-tools/nucleo-f401re.html .

## Architecture and firmware design

    Owner-controlled diagnostic adapter: TAG0 TAG1 ALLOCATE RELEASE
                          |
             J3–J6 -> 1k series -> MCU node -> 100k to GND
                          |
             J2 harness -> PA0 PA1 PA4 PB0 on NUCLEO-F401RE
                          |
             nominal 1 ms sampling -> qualification -> lifetime ledger
                          |
             bounded PO1 CRC encoder -> USART2 TX -> ST-LINK USB
                          |
             Linux Tk companion -> Ledger / History / Integrity -> JSON

The two tag bits qualify as a bundle. Each strobe qualifies independently, preventing chatter on the other strobe from postponing qualification. Three unchanged intervals after a candidate sample establish a qualified value. The engine requires five tag-setup observations and agreement between raw and qualified tag at a rising strobe. Both strobes asserted, an opposite raw strobe or changing tag at the operation boundary is rejected as interface ambiguity instead of inventing an order.

Use a deliberately slow adapter: hold the tag with both strobes low for twelve nominal milliseconds, assert exactly one strobe for six, then hold both low for six. These are conservative experimental margins, not a maximum throughput rating. PA and PB are read separately, so acquisition is not electrically simultaneous across ports. The observer cannot capture high-speed bus transactions, prove precise pulse widths or observe events shorter than its acquisition contract.

The first fully qualified low-strobe baseline enables TRACK. Startup with a held strobe waits rather than inventing an admission. Duplicate calls at one timestamp do nothing; ordinary unsigned timer wrap is supported. A nonconsecutive acquired millisecond halts tracking because missed samples could hide a partner visit or an illegal release. It is not permissible to interpolate credit through a gap.

Each acquisition updates a speculative copy of the ledger. Counter exhaustion discards that update and halts the retained state. Thus overflow cannot publish half an allocation or revoke only one side of newly earned credit. Conservation checks require admissions equal releases plus occupancy, attempts equal admissions plus releases plus rejections, and per-tag uses sum to admissions. Active partners must both have credit, and inactive tags cannot retain it. These invariants are checked before status serialization.

The watchdog uses its independent oscillator with bounded startup checks; startup failure is reported before normal telemetry. The UART driver sends one byte per service call without waiting and abandons a stalled frame at its timeout. Telemetry attempts status every hundred milliseconds and policy every second; a busy transmitter skips an opportunity rather than blocking acquisition. A boot record reports reset flags once. Periodic policy enables late attachment without repeatedly pretending a new boot occurred.

## Protocol and companion interface

Frames start with PO1 followed by B, P or S and comma-separated unsigned decimal fields. An asterisk, four uppercase hexadecimal CRC digits and newline terminate the record. CRC-16/CCITT starts at FFFF and covers the body before the asterisk. B carries reset flags. P carries 3,1,5,4,1,1: qualification intervals, sample interval, setup observations, slot count, partner-map identifier and policy revision. CRC is integrity checking only, never session authentication.

S fields in order are now, levels, valid, halted, faults, phase, active, depth, stable, observed, rounds, attempts, launched, completed, rejected, gaps, missed, queued, peak, use0 through use3, met0 through met3, and tx_fail. Raw signal positions are represented by tag bits zero and one and strobe bits two and three in the qualified levels mask. The met fields are individual Boolean current-lifetime credits, not cumulative overlap counts. Queued counts admissions while any other resource is present; it does not represent a scheduler queue.

Fault values are release without overlap 1, orphan release 2, duplicate allocation 4, interface ambiguity 8, acquisition gap 16, exhaustion 32 and watchdog startup 64. Only the first terminal reason is retained. Halted semantic evidence freezes while timestamps and transmission diagnostics may advance. Advancing timestamps alone never establish continuing acquisition.

Run `python3 app/console.py` on Linux with Python Tk installed. No third-party Python package installation is required. The Ledger tab displays retained occupancy, cumulative uses, credits, eligible releases and findings. History displays the most recent 256 accepted snapshots. Integrity displays compatibility, parser errors, reset flags, source, connection status, freshness and rejection explanations. New live opens the selected serial path read-only; it starts host provenance without resetting the target. Disconnect preserves evidence.

Replay accepts a regular recording of at most two MiB and rejects device files and FIFOs before reading. Export JSON creates a mode-0600 file and refuses overwrite, preserving provenance and error metadata even when no useful measurements exist. The bounded history is not an archival recording service: arrange authorized raw capture separately if the full stream must be retained. No network connection or cloud storage is used.

The companion validates frame syntax, CRC, bounds, conservation and cross-snapshot consistency. Continuing nonhalted TRACK snapshots must account for every elapsed acquisition tick; timestamps cannot conceal missing observations. Exhaustion requires a retained saturated semantic counter, and watchdog-startup failure cannot follow established acquisition. A bounded search asks whether some legal ordering of admissions and releases can explain sparse endpoints, including final credits, peak occupancy and drain count. It rejects more than twelve hidden accepted operations or an exhausted search budget rather than silently approving an unchecked gap. Existence of a legal ordering is not proof of the actual hidden history or timing. The first received snapshot receives necessary invariant checks, not a complete reachability proof from boot: an unreachable initial state can pass those checks. Earlier activity is neither authenticated nor fully reconstructed.

Live interpretation requires advancing acquired-observation counts and recent acquisition, not just serial reception. Duplicate timestamps cannot refresh progress. Reception pauses and excessive host/device time divergence freeze live interpretation to avoid presenting backlog as fresh evidence. Without persistent boot identity, some resets remain indistinguishable from forward traffic. Disconnect and reconnect explicitly after uncertainty, retaining the earlier export as a separate experiment.

## Reproducible software and CAD checks

From this directory run `make -C firmware clean all test`, `python3 -m unittest discover -s tests -p 'test_app.py' -v`, and `xvfb-run -a python3 tests/test_gui.py`. Firmware requires GNU Arm Embedded GCC and newlib; host tests use GCC sanitizers. The Makefile supplies startup, linker script, register definitions and the Cortex-M4 target; host compilation is not substituted for target linking.

With KiCad 9 and its system Python bindings installed, run `/usr/bin/python3 tools/check_hardware.py`. It performs ERC, DRC and fresh schematic-netlist export, then compares each reference, value, footprint identifier and pin/net assignment against actual PCB pads and the connectivity manifest. `tools/generate_hardware.py` regenerates the authored carrier sources when needed. Inspect generated diffs before publication. `tools/check_release.py` checks README length, substantive production C lines, attribution and required deliverables; those size gates supplement rather than replace behavioral tests.

## Physical bring-up and evidence procedure

Before fabrication inspect the rendered schematic, routing, outline, connector orientation, footprint dimensions and manufacturing rules. Before connecting any target measure continuity, resistance and ground offset; verify there are no unintended supply paths. Program the intended module with its supported SWD tooling and the target image. Check GPIO modes, UART bitrate, acquisition timing and watchdog behavior with an independent calibrated analyzer. Fabrication, programming and these electrical tests remain outstanding.

After electrical qualification, establish an independently known empty target pool. Record target and adapter revisions, identity mapping, observer image, harness diagram and workload authorization. Exercise the legal rolling example, complete drain, renewal without the partner, wrong-pair activity and both release orders. Compare the first finding against target logs and logic-analyzer traces. Test USB unplug, partial serial frames, power interruption and sampling loss on a harmless fixture before drawing conclusions from a real target.

Export before resetting either side. A remediation comparison must preserve the same diagnostic boundaries and workload; changing instrumentation can manufacture apparent improvement. Retain evidence only for the agreed period, restrict access to the workstation and delete exports according to the owner's policy. A passing observation means only that the retained diagnostic evidence did not contradict this specific contract within its stated coverage and limitations.
