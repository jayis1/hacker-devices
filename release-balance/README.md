# Release Balance — Least-Released Live-Resource Witness

Author and creator: jayis1. Hardware revision A. Wire protocol RB1, policy revision 1.

Status: unbuilt engineering prototype. This package supplies target-linked firmware, a Linux graphical companion and a routed passive KiCad carrier. Executed software and CAD checks are recorded in VERIFICATION.md. No fabrication, physical programming, calibrated timing, electrical qualification or real-target interoperability is claimed. This is a diagnostic observer, not a scheduler, protective interlock or certification of security.

Original firmware, application and tests: GPL-2.0-only. Original CAD utilities: MIT. Original carrier design: CERN-OHL-S-2.0. Installed tools, purchased modules and standard footprint libraries retain their upstream provenance and licenses.

## Purpose and practical value

Release Balance investigates whether a four-identity reclamation service repeatedly completes cleanup for a heavily served identity while a less-served identity remains outstanding. The instrument observes accepted allocation and release declarations on four slow diagnostic wires. It reconstructs exclusive occupancy and retains each identity's cumulative completed-release count through vacancy and complete pool drain. At each release it compares only currently live identities. A release is consistent with the declared policy when its prior completed-release count is tied for the smallest among those candidates.

The motivating target is an owner-controlled embedded cleanup scheduler with four interchangeable deferred-work identities. Admission can come from independent clients, while a common reclamation worker chooses which live identity to retire next. A faulty fast path might repeatedly service a recently returned identity after it is admitted again, bypassing a less-served outstanding identity. Every allocation can be unique, every return can have a matching allocation, and the total pool size can remain correct. Those elementary checks miss the selection bias. Release Balance preserves the particular release-history obligation needed to expose it.

This policy requires all live identities to be eligible cleanup candidates at the declared release boundary. If a live object still awaits an external dependency, it must not be included in this experiment without changing the model. The instrument has no readiness mask and cannot distinguish an unavailable live object from an unfairly bypassed one. It also cannot prove fairness in time: a scheduler could stop indefinitely while obeying every observed selection. Define an additional progress or deadline test if bounded service latency is part of the target's promise.

An authorized red team can use a harmless owner-supplied workload to expose reclamation concentration without retrieving payloads or credentials. A researcher can compare alternative cleanup policies under repeated cancellation and reentry. A penetration tester can replay the same bounded diagnostic workload after a fix and retain the evidence of corrected release selection. None of these uses requires an exploit generator or an active electrical attacker. The device never drives the supplied target-facing signals under the supplied firmware.

## Exact contract and examples

Start with all four target identities independently known vacant and with release history zero for the experiment. Two tag bits name identities zero through three. ALLOCATE means the owner adapter has committed admission of that identity. RELEASE means the agreed cleanup boundary has completed. These are declarations of completed operations, not requests that the target might deny. Quiet strobes do not establish an empty pool or a reset history. The operator must establish those premises independently.

Admission of any vacant identity is legal. Admission of an already live identity is a duplicate finding. Release of a vacant identity is an orphan finding. Otherwise compare the selected identity's completed releases, before this release, with every other live identity's completed releases. If any live peer has a lower total, record a balance finding. If none does, remove the selected identity and increment its completed-release history. All ties are legal. Numeric rank, arrival order, elapsed time and last-admission recency do not determine the selection.

For example, admit three, admit one, release one is legal because both have zero prior releases. Admit one again: that admission is also legal. Releasing one now is not legal because one has already completed a release and continuously live three has not. Releasing three first removes that barrier. The trace admit three, admit one, release one, admit one, release three, release one is legal. It demonstrates both tie freedom and why a later admission must not erase the identity's earlier release history.

Vacant identities never participate in the comparison. Repeated singleton admit-zero/release-zero episodes are legal even if the other identities have never been admitted. Therefore a global count-spread limit would be incorrect. After four such singleton episodes, admitting zero and then one makes one the next eligible release, because its completed-release count is lower. Draining the pool earlier does not erase this obligation. Similarly, a continuously resident identity with three past releases can permit another identity to catch up through four releases, but blocks a fifth: each release compares the count before incrementing it.

At the first interface ambiguity, lifecycle contradiction or acquisition discontinuity, the observer halts semantic interpretation. A rejected operation does not modify the last coherent occupancy or release totals. The target may already have performed the operation; retained state is explanatory evidence, not the current target state or permission to continue. Resetting the observer discards volatile history and requires a newly established target baseline. It is not a command that clears the target's obligations.

## Originality within this repository

The configured jayis1/hacker-devices main branch was pulled before work. Device directories and README titles were inventoried, close contracts were read and README text was searched for release balancing and least-released selection. No worldwide novelty or patentability claim is made. The contribution is this distinct live-candidate release-history measurement, its firmware implementation, independent release-ticket oracle, sparse evidence constraints and operator-facing workflow.

Wear Balance compares cumulative admissions among vacant candidates at allocation time. Release Balance permits every vacant admission and instead compares completed releases among live candidates at retirement time. The distinction matters when reclamation, rather than allocation, is the contested resource. Rank Drain requires the highest numeric live identity to return first, whereas this device accepts either first release when histories tie. Queue Overtake derives release order from admission order. Retire Distance requires intervening admissions before a resident may leave; this device permits immediate singleton release and retains history across separate occupancy episodes. None of those conditions substitutes for the contract here.

The electrical carrier, startup, register definitions, qualification framework, CRC framing, bounded UART and Tk transport deliberately reuse jayis1-authored Rank Drain infrastructure. Those platform elements are not claimed as new electrical inventions. Design-specific changes are the live minimum comparison, fault interpretation, derived release totals, sparse continuous-incumbent bound, fresh test oracle and documentation. Internal UQ-prefixed symbols are inherited implementation details. RB1 is a separate wire compatibility boundary. The directory is self-contained and imports no sibling implementation at build or runtime.

## Attack surface, threat model and legal restrictions

Use only on equipment you own or have explicit written authorization to assess. Scope must include diagnostic firmware modifications, physical attachment, ground connections, harmless workloads, interruption, recovery and retention of evidence. Network-test authorization does not automatically permit opening an enclosure or connecting laboratory instruments. Begin on a low-energy development fixture disconnected from production services and hazardous outputs. Keep the harness visible, labelled and supervised. Stop immediately if attachment changes behavior or produces unexpected voltage or heating.

The investigated attack surface is cleanup selection and accounting: repeated fast-path preference, counters reset on drain, wrong-identity updates, forgotten history after return, duplicate admission or an orphan completion. The trusted boundary includes the operator, diagnostic adapter, harness, MCU image and workstation. Each tag must map to exactly one exclusive identity. Truncating arbitrary pointers to two bits or merging several resources into one tag destroys the contract. The adapter must report all committed boundaries in order and must not hide a denied request behind an accepted-operation strobe.

A malicious target can forge or omit declarations, and a malicious host can rewrite exports. CRC detects accidental corruption, not authenticity. There is no secure element, signed evidence, encryption, persistent boot identifier, authenticated time, secure boot or remote update service. Debug access through ST-LINK can replace firmware. Receive-only GPIO configuration is not an irreversible hardware data diode; other firmware could drive the same pins through the series resistors. No clean trace proves that all target behavior was observed or that cleanup actually erased secrets.

There is no radio, packet interception, credential collection, autonomous exploitation, covert persistence or target command interface. Nevertheless common ground, shorts, passive loading and back-power can disturb equipment. Do not connect this prototype to mains-referenced circuits, vehicles, medical equipment, occupied access controls, deployed industrial machinery or unknown field wiring. It is not a safety instrument. Occupancy metadata can still be sensitive; retain exports only within the engagement's approved storage and deletion policy. Ordinary file deletion does not guarantee secure erasure on flash storage.

## Hardware specifications and bill of materials

The active module is ST NUCLEO-F401RE, MB1136 family, containing STM32F401RET6 Cortex-M4 with 512 KiB flash and 96 KiB SRAM. Firmware assumes reset-default nominal 16 MHz HSI, nominal one-millisecond SysTick and USART2 transmit at 115200 baud, eight data bits, no parity, one stop bit. PA2 reaches the board's ST-LINK virtual COM bridge. The external purchased module supplies regulation, decoupling, reset, USB, SWD and oscillator facilities; these are not claimed as components on the passive carrier.

The carrier is an 80 by 70 mm two-layer board, nominally 1.6 mm thick, with 0.3 mm tracks. Fourteen through-hole components supply thirty electrical pads on nine named nets. It uses short labelled cables rather than stacking mechanically on the Nucleo. There is no FPGA, radio, antenna, battery, charger, analog sensor, removable storage, active buffer, level shifter or isolated supply. No enclosure or mounting holes are supplied. Provide insulated supports, underside protection and harness strain relief.

| Reference | Part specification | Purpose |
| --- | --- | --- |
| External module | ST NUCLEO-F401RE | MCU, USB bridge, regulation, SWD |
| R1, R3, R5, R7 | 100 kOhm, 1%, quarter-watt axial | MCU-node pulldowns |
| R2, R4, R6, R8 | 1 kOhm, 1%, quarter-watt axial | Input series resistance |
| J1, J3–J6 | Vertical 1x2, 2.54 mm through-hole | Ground and target connectors |
| J2 | Vertical 1x4, 2.54 mm through-hole | MCU signal harness |

Resistors use DIN0207 footprints with 7.62 mm lead spacing. Check purchased body dimensions, lead diameters, drill fit and mating orientation before fabrication. Stock and prices are not verified. Reserve a conservative 5 V, 500 mA source allowance for the purchased module and bridge, subject to board jumper configuration and USB requirements. This is planning headroom, not measured current or a USB compliance result. The carrier contains no supply rail and cannot power the target.

| Signal | Target contact | MCU contact | External module connection |
| --- | --- | --- | --- |
| TAG0 | J3.1 | J2.1 | CN8.1 / A0 / PA0 |
| TAG1 | J4.1 | J2.2 | CN8.2 / A1 / PA1 |
| ALLOCATE | J5.1 | J2.3 | CN8.3 / A2 / PA4 |
| RELEASE | J6.1 | J2.4 | CN8.4 / A3 / PB0 |

Each target header's second contact is ground. Both J1 contacts are ground, never supply. J2 contains no ground pin; separately connect module ground to J1. Every target signal passes through 1 kOhm to the MCU node, which has a 100 kOhm pulldown. A disconnected wire reads low and cannot be distinguished from an intentionally low signal. A continuity check is therefore part of setup, not an optional diagnostic convenience.

Only known common-ground, push-pull, nominal zero-to-3.3 V signals are supported. Five-volt, negative, differential, 1.8 V and unknown field interfaces are excluded. The resistors are not dedicated ESD protection, galvanic isolation or a guaranteed overvoltage barrier. Power the observer before enabling target outputs; disable those outputs before removing observer power. Check cable capacitance, leakage, ground offsets and logic thresholds on the actual assembly. USB and target ground become common.

Authoritative references are ST UM1724 for board connectors, jumpers and virtual-COM solder bridges, RM0368 for peripheral registers and the STM32F401xD/xE datasheet for electrical limits. Manufacturer entry point: https://www.st.com/en/evaluation-tools/nucleo-f401re.html . Verify the purchased board revision before assembly. Passing passive-only ERC cannot establish that the external module is configured correctly or has a safe power arrangement.

## Architecture and firmware decisions

    Owner-controlled committed-operation diagnostic adapter
                  TAG0 TAG1 ALLOCATE RELEASE
                              |
                 J3–J6 -> 1k series -> MCU nodes
                              |          |
                        J2 harness   100k to ground
                              |
                 PA0 PA1 PA4 PB0 / NUCLEO-F401RE
                              |
             continuity -> qualification -> occupancy ledger
                              |
                least-released-live comparison at release
                              |
                RB1 CRC encoder -> USART2 TX -> ST-LINK
                              |
                 Linux Ledger / History / Integrity
                              |
                        private JSON export

The firmware is C11 without RTOS, dynamic allocation, filesystem or downloaded SDK. Startup initializes data and BSS and supplies the Cortex-M vector table. The linker places firmware in flash at 0x08000000 and SRAM at 0x20000000. Drivers configure input GPIO, SysTick, USART2 TX, reset-cause capture and an independent watchdog. The target-facing pins remain inputs with internal pulls disabled, and USART reception is disabled. Firmware cannot receive a host command to alter the policy or clear a finding.

Tag bits qualify as an atomic bundle, while allocation and release strobes qualify independently. A candidate requires its initial sample plus three unchanged intervals. Five prior stable tag observations are required before an operation edge, together with raw/qualified tag agreement, a still-high selected raw strobe and absence of the opposite strobe in previous qualified, current qualified and raw states. GPIOA and GPIOB are read sequentially rather than latched together. Held strobes count once; narrow pulses can be missed.

Use a slow diagnostic adapter: with both strobes low, hold the tag for twelve nominal milliseconds, assert exactly one strobe for six, then hold both low for six. These are conservative development margins, not measured capture bandwidth. If the adapter changes target scheduling enough to hide a race, the observation does not generalize to the uninstrumented product. Compare real waveforms and target logs before interpreting a result.

Interface checks precede policy checks. Fault bits are release bias 1, orphan release 2, duplicate allocation 4, interface/setup ambiguity 8, acquisition gap 16, counter exhaustion 32 and watchdog startup failure 64. Simultaneous rising strobes count as two rejected indications rather than an invented order. WAIT ends only after a fully qualified quiet baseline; TRACK records policy activity. HALT is independent and preserves the last coherent model.

Every acquired sample updates a speculative copy. A checked counter exhausting rolls back the complete update before entering terminal fault. Millisecond wrap uses unsigned subtraction; repeated timestamps do nothing; a skipped sample halts instead of inventing continuous stability. After halt, uptime and transport-failure diagnostics may advance but semantic evidence freezes. The watchdog remains fed so policy failure is not intentionally erased by reboot.

For each identity, completed releases equal cumulative admissions minus current occupancy. This identity avoids an unnecessary second mutable counter array. Among live candidates each occupancy is one, so comparing admission totals produces the same minimum as comparing completed-release totals. The independent test oracle instead stores explicit release tickets, checking that the optimization agrees with the declared contract rather than merely repeating the implementation formula.

## Application interface and evidence protocol

Run `python3 app/console.py` on Linux with Tk installed. No third-party Python packages, cloud account or network service are needed. Select a verified serial path, preferably under `/dev/serial/by-id/`, and choose New live. No arbitrary serial scanning occurs. A second connection is refused until disconnect. Terminal attributes are restored on close and setup failure. Failed replacement connections preserve prior evidence. Reconnecting starts new host provenance; it does not reset MCU history or establish a target baseline.

Ledger displays occupancy, cumulative admissions, derived release totals, last-admission ordinals, findings and eligible release identities. All tied minima appear. Eligibility describes retained observer state, especially after HALT, not permission to issue a target command. History shows up to 256 snapshots, including multiple records received together. Integrity shows source, replay/live provenance, compatibility, parser errors, reset information, freshness and freeze reasons. There is intentionally no green badge claiming the target is secure.

Replay opens only a regular file of at most two MiB. FIFOs and devices are rejected without blocking, an incomplete trailing record counts as corruption, and empty or incompatible captures are rejected. Export creates a new mode-0600 JSON file and refuses overwrite and final-component symlinks. Metadata is retained even without completed operations, and replay provenance survives disconnect. Exports are neither encrypted nor authenticated. Store them in an owner-controlled directory with an explicit retention schedule.

RB1 frames contain ASCII `RB1,type,decimal-fields`, an asterisk, four uppercase hexadecimal CRC digits and LF. CRC-16/CCITT-FALSE covers all bytes before the asterisk, with initial value 0xffff and polynomial 0x1021. B has one reset-flags field. P contains `[3,1,5,4,0,1]`: qualification intervals, nominal sample period, prior tag setup, identity count, allowed pre-release excess over the live minimum and policy revision. P repeats approximately every second for late attachment and never acts as a reset record. B is sent once at boot. S fields are:

    now levels valid halted faults phase active depth stable
    observed rounds attempts launched completed rejected gaps missed
    queued peak use0 use1 use2 use3 stamp0 stamp1 stamp2 stamp3 tx_fail

Launched counts accepted admissions. Completed counts accepted releases. Rounds counts closed nonempty occupancy episodes, not fairness rounds. Queued counts admissions while a peer was live, not a queue position. Admissions equal completed releases plus active population, and equal the sum of per-tag uses. Attempts equal admissions plus releases plus rejected observations. Last-admission stamps are distinct when nonzero and the latest ordinal remains represented even after its owner returns. These invariants protect against some malformed but CRC-valid records.

Sparse snapshots cannot reconstruct all hidden operations. The companion derives each identity's intervening releases from admission growth and occupancy change. A previously live peer with zero derived releases was continuously resident, with a constant release count. Any other identity released during the interval must finish with at most that peer's count plus one. The check uses absolute retained totals, not merely the number of releases in the gap. A peer that actually released and reentered is not assumed continuously resident. These are necessary endpoint constraints, not proof of hidden-event ordering or authenticity.

Status transmits approximately every hundred milliseconds if the UART is free. The bounded 768-byte UART buffer refuses overlapping submissions, services one ready byte per iteration and abandons a partial frame after a hundred-millisecond timeout rather than blocking acquisition. The parser resynchronizes on the complete RB1 marker. Rollback, contradictory duplicate timestamps, disappearing faults, changed halted evidence, long host reception pauses or excessive cumulative host/device drift freeze interpretation. Advancing timestamps indicate transport progress, not continuing acquisition after HALT. Some missed resets remain indistinguishable without a persistent boot identity.

## Build and verification workflow

From this directory run `make -C firmware all test` with GNU Make, host GCC and Arm bare-metal GCC/newlib installed. The target artifacts are `firmware/build/release-balance.elf` and `.bin`, built for Cortex-M4 Thumb soft-float with warnings as errors. Build products are ignored by Git. Host tests use address and undefined-behavior sanitizers for the engine and undefined-behavior checks for serial and scheduler paths. Tests explore repeated operation words through depth eight against independent live flags and explicit release tickets, plus occupancy/history cubes, ties, bias, orphan/duplicate operations, drain retention, raw ambiguity, gaps, wrap and transactional exhaustion.

Run `xvfb-run -a /usr/bin/python3 -m unittest discover -s tests -p 'test_*.py' -v` for companion and actual Tk event-loop tests. They exercise real C-encoder fixtures, checksum-valid impossible endpoints, independent legal sparse prefix pairs, serial attachment through Linux pseudo-terminals, terminal restoration, hangup, screens and private export. These are synthetic inputs, not physical GPIO or USB captures. `python3 -m compileall -q app tests tools` checks Python syntax. The author and length gate is `python3 tools/check_release.py`.

With KiCad 9 and Python bindings installed, `/usr/bin/python3 tools/generate_hardware.py` regenerates native symbols, schematic, routed board, project, manifest and saved XML netlist. `/usr/bin/python3 tools/check_hardware.py` runs ERC and DRC, exports a fresh netlist and compares reference, value, full footprint identity and every pad/net assignment across schematic, board and manifest. Automated checks supplement, rather than replace, visual schematic inspection and footprint review.

## Physical acceptance and interpretation checklist

Before attaching any target, inspect the unpowered carrier for shorts, confirm resistor values and connector orientation, and verify harness continuity and the single common-ground arrangement. Check the actual module jumpers, power selection and ST-LINK routing. Program with an appropriate ST-LINK tool after independently verifying its selected target. Inspect quiet policy/status output before enabling diagnostic signals. Do not infer firmware deployment merely because the ELF links successfully.

Exercise a tied first release, blocked repeated release beside an unserved incumbent, incumbent release followed by legal reentry, singleton renewal, complete drain with retained history, orphan and duplicate events, raw overlap, acquisition loss and reset. Capture independent waveforms, compare event boundaries, measure input loading and timing, and test watchdog recovery. Record purchased component substitutions and actual module revision. Fabrication, electrical safety, mechanical packaging, ESD, EMC and regulatory qualification remain unverified until tested on the physical assembly.

A release-balance finding is a reproducible diagnostic-contract contradiction. It is not proof of physical erasure failure, exploitability, unfairness in elapsed time or malicious intent. A clean record likewise does not establish those properties. Correlate findings with the trusted adapter implementation and the owner's functional acceptance tests, preserve the pre-fault context, and report precisely which observed policy was evaluated.
