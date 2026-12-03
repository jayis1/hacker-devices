# Bridge Drain — Live-Interval Teardown Witness

Author and creator: jayis1. Hardware revision A. Wire protocol GD1, contract revision 1.

Status: unbuilt engineering prototype. This package provides target-linked C firmware, a working Linux graphical companion and a routed passive KiCad carrier. Executed checks are recorded in VERIFICATION.md. No fabrication, physical programming, electrical qualification, calibrated timing or real-target interoperability is claimed. This is a diagnostic observer, not a memory allocator, protective interlock, access controller or security certification.

Original firmware, application and tests: GPL-2.0-only. Original CAD generation/checking utilities: MIT. Original passive carrier: CERN-OHL-S-2.0. Installed tools, standard footprint libraries and purchased modules retain their upstream licensing and provenance.

## Purpose and practical value

Bridge Drain asks whether a cleanup service tears a hole in the middle of a currently live interval. It observes four slow diagnostic wires from an owner-controlled target: two identity bits, an allocation indication and a release indication. The four identities form the nonwrapping line zero—one—two—three. Admission of any vacant identity is permitted. Release must remove an endpoint of one of the currently occupied runs, not an interior identity whose two immediate neighbors are still occupied.

A motivating target is a laboratory security gateway that manages four adjacent diagnostic aperture segments. Its teardown routine promises to shrink each live aperture from its edges, keeping intermediate live segments connected during staged cleanup. A wrong-index cancellation, stale occupancy bitmap or error-recovery shortcut can release an interior segment. Simple resource conservation still holds: each release matches an admission, no tag has two owners, and the total occupancy is correct. Those checks do not establish the no-split promise. Bridge Drain preserves the topology at the first contradictory release without reading addresses, permissions, credentials or application payloads.

The contract is deliberately conditional. Ordinary allocators often permit arbitrary releases; they should not be judged against this rule. The owner must explain why contiguous teardown is required in the system under test and map each diagnostic identity to an adjacent unit with that meaning. The prototype does not discover memory maps, inspect actual page tables or establish the existence of an exploitable hole. It observes declared boundaries. A finding becomes security evidence only when correlated with the trusted adapter and an independently demonstrated consequence.

An authorized red team can request a reduced harmless recovery workload that exposes a faulty teardown path. Security researchers can compare owner-provided correct and deliberately defective cleanup implementations. Penetration testers can repeat the same diagnostic sequence after remediation and export the retained contradiction or clean coverage. The instrument does not generate exploits, manipulate the target's aperture, retrieve secret data or send commands to the target.

## Exact contract, examples and counterexamples

The operator establishes all four resources vacant before the run. ALLOCATE means the owner adapter has committed admission of the named identity, not merely requested it. RELEASE reports the agreed completed teardown boundary, not the beginning of asynchronous cleanup. Both operation strobes must initially be low. Quiet wires establish an electrical baseline only: they cannot prove the target pool is empty.

A live run is a maximal contiguous sequence of occupied identities. A singleton is its own endpoint. On release, reject a vacant identity as an orphan. Otherwise the release is legal if removing that identity does not increase the number of connected occupied components. On a line, this is equivalent to permitting an outer endpoint, or an identity with at least one vacant immediate neighbor. Identities zero and three are never adjacent. Both ends of every run have equal priority, regardless of length, numeric order, arrival order or past use.

For example, admit zero, one and two. The occupied interval is [0,1,2]. Releasing zero or two is legal. Releasing one is a split finding because it would create [0] and [2]. After a legal release of zero, releasing one becomes legal. This is not a permanent ban on interior numeric identities: one can be an endpoint of a smaller current run, and a singleton one can be admitted and returned repeatedly.

Admission is unrestricted apart from exclusivity. Admit one into an empty pool: this is legal. Admit three: the disconnected singleton runs [1] and [3] are also legal. Admit two: the runs merge into [1,2,3], and two is now ineligible for release. Thus a new admission can revoke release eligibility, while a neighboring return can restore it. The device does not demand that all occupancy be one interval, nor does it constrain admission fragmentation.

Full occupancy [0,1,2,3] permits either zero or three to return first. Alternating endpoint removals and taking all removals from the same end are both legal. With [0,1] and [3] occupied, zero remains releasable: treating three as its circular neighbor would be a bug. History, idle time, complete drain and lifetime use counts do not influence eligibility. A tag may be reused immediately after a legal return. Duplicate admission is still a fault even if the topology would otherwise permit a newly occupied bit.

The first interface ambiguity, lifecycle contradiction or acquisition discontinuity halts interpretation. A rejected operation leaves the last coherent occupancy unchanged. The real target may already have performed that operation; the retained set is explanatory evidence rather than a claim about its current state. Export the context and investigate. Resetting the observer clears volatile history and requires the owner to establish a new target baseline; it does not reset or repair the target itself.

## Repository-relative originality and reuse

The configured jayis1/hacker-devices main branch was pulled before development. Existing device directories and README introductions were inventoried, relevant README text was searched for teardown splitting and contiguous release, and the closest Edge Fit, Rank Drain and Release Balance contracts were read. No global originality, prior-art clearance or patentability claim is made. The contribution is a distinct release-topology observation contract and its evidence workflow within this repository.

Edge Fit prevents allocation from splitting a free run and permits arbitrary occupied release. Bridge Drain permits arbitrary vacant allocation and prevents release from splitting a live run. These contracts accept different traces: an initial admission of one is legal here but rejected by Edge Fit; filling zero, one and two and releasing one is rejected here but allowed by Edge Fit. Rank Drain requires the highest live numeric tag to return first; Bridge Drain allows zero to return from a fully occupied pool. Release Balance compares cumulative releases among residents; Bridge Drain ignores that history and constrains topology instead. Merely renaming an existing eligibility display would not implement these differences.

The passive resistor carrier, STM32 startup, register definitions, qualification framework, bounded UART, CRC framing and Tk transport reuse jayis1-authored Release Balance infrastructure. These are not claimed as new electrical inventions. Device-specific work includes the occupied-neighbor predicate, interval display, retained split-fault context, sparse continuous-neighbor constraint, independent component-count oracle and operating documentation. Internal UQ-prefixed symbols are inherited implementation details. GD1 is the distinct public compatibility marker. The directory is self-contained and imports no sibling implementation at build or runtime.

## Attack surface, trust boundaries and authorized use

Use only on equipment you own or have explicit written authorization to assess. Scope must include diagnostic firmware modifications, opening enclosures, attaching grounds, harmless workloads, interruption, recovery and evidence retention. Permission for network testing alone does not authorize hardware attachment. Begin with a low-energy development fixture disconnected from production services and hazardous outputs. Keep the harness visible and supervised. Stop if connection changes operating behavior, voltage, temperature or reset frequency.

The investigated surface is teardown bookkeeping: stale occupied sets, wrong identity indexing, accidental circular adjacency, premature interior cleanup, duplicate allocation, omitted admission and orphan release. The diagnostic adapter must report every committed boundary in order, without collapsing multiple resource identities into one tag. Taking the low two bits of arbitrary pointers does not establish a unique four-resource mapping. A target that deliberately omits or forges indications can evade the observer.

Trusted components are the operator, adapter, installed observer image, purchased MCU module, harness and workstation. CRC detects accidental corruption, not authenticity. A malicious serial source can generate plausible records and a malicious host can rewrite exports. There is no secure element, signed evidence, encryption, persistent boot identifier, secure boot, remote updater or trusted wall clock. Physical ST-LINK access can replace firmware. The GPIO is receive-only under this image, not an irreversible hardware data diode: replacement firmware could drive the same pins through the resistors.

There is no radio, network service, packet interception, payload storage, covert persistence or target command path. Even so, common ground, short circuits, passive loading and back-power can disturb equipment. Never connect this unqualified prototype to mains-referenced circuits, vehicles, medical equipment, occupied access controls, deployed industrial machinery or unknown field wiring. It is not a safety instrument. Occupancy metadata may be sensitive; keep exports within the engagement's approved storage and retention policy. Ordinary file deletion does not guarantee erasure from flash storage.

## Hardware specifications and bill of materials

The active module is an external ST NUCLEO-F401RE, MB1136 family, containing STM32F401RET6 Cortex-M4 with 512 KiB flash and 96 KiB SRAM. Firmware assumes reset-default nominal 16 MHz HSI, nominal one-millisecond SysTick and USART2 transmit at 115200 baud, eight data bits, no parity, one stop bit. PA2 reaches the module's ST-LINK virtual COM bridge. The purchased module supplies USB, regulation, decoupling, reset and SWD; those are not omitted components on a purported standalone MCU carrier.

The custom carrier is an 80 by 70 mm two-layer board, nominally 1.6 mm thick, with 0.3 mm tracks. Fourteen through-hole components supply thirty electrical pads on nine named nets. Short labelled cables connect it to the external module; it does not mechanically stack onto the Nucleo. There is no FPGA, radio, antenna, battery, charger, analog sensor, removable storage, active buffer, level shifter or isolated supply. No enclosure or mounting holes are supplied. Provide insulated supports, underside protection and harness strain relief.

| Reference | Specification | Purpose |
| --- | --- | --- |
| External module | ST NUCLEO-F401RE | MCU, USB bridge, regulation, SWD |
| R1, R3, R5, R7 | 100 kOhm, 1%, quarter-watt axial | MCU-node pulldowns |
| R2, R4, R6, R8 | 1 kOhm, 1%, quarter-watt axial | Input series resistance |
| J1, J3–J6 | Vertical 1x2, 2.54 mm through-hole | Ground and target connectors |
| J2 | Vertical 1x4, 2.54 mm through-hole | MCU signal harness |

Resistors use DIN0207 footprints with 7.62 mm lead spacing. Check purchased body dimensions, lead diameters, drill fit and mating orientation before fabrication. Prices and component availability are not verified. Reserve a conservative 5 V, 500 mA source allowance for the module and bridge, subject to jumper configuration and USB requirements. This is planning headroom, not measured current or a USB compliance result. The carrier contains no supply rail and cannot power the target.

| Signal | Target contact | MCU contact | External module endpoint |
| --- | --- | --- | --- |
| TAG0 | J3.1 | J2.1 | CN8.1 / A0 / PA0 |
| TAG1 | J4.1 | J2.2 | CN8.2 / A1 / PA1 |
| ALLOCATE | J5.1 | J2.3 | CN8.3 / A2 / PA4 |
| RELEASE | J6.1 | J2.4 | CN8.4 / A3 / PB0 |

Each target header's second contact is ground. Both J1 contacts are ground, never supply. J2 contains no ground pin; separately connect module ground to J1. Every target signal passes through 1 kOhm to the MCU node, which has a 100 kOhm pulldown. A disconnected wire reads low and cannot be distinguished from an intentionally low signal. Continuity verification is a required setup step, not an optional convenience.

Only known common-ground push-pull nominal zero-to-3.3 V diagnostics are supported. Five-volt, negative, differential, 1.8 V and unknown field interfaces are excluded. The resistors are not dedicated ESD protection, galvanic isolation or a guaranteed overvoltage barrier. Power the observer before enabling target outputs; disable those outputs before removing observer power. Check cable capacitance, leakage, ground offsets and logic thresholds on the assembly. USB and target ground become common.

Authoritative references are ST UM1724 for module connectors, jumpers and virtual-COM solder bridges, RM0368 for peripheral registers and the STM32F401xD/xE datasheet for electrical limits. Manufacturer entry point: https://www.st.com/en/evaluation-tools/nucleo-f401re.html . Verify the purchased board revision and current documentation before assembly. This release checks the inherited pin mapping for internal consistency; it does not claim a fresh electrical qualification of the module. Passive-only ERC cannot establish that the external source and harness are safe.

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
              occupied-component endpoint check at release
                              |
                GD1 CRC encoder -> USART2 TX -> ST-LINK
                              |
                 Linux Ledger / History / Integrity
                              |
                        private JSON export

Firmware is C11 without RTOS, dynamic allocation, filesystem or downloaded SDK. Startup initializes data and BSS and supplies the Cortex-M vector table. The linker places firmware in flash at 0x08000000 and SRAM at 0x20000000. Drivers configure input GPIO, SysTick, USART2 TX, reset-cause capture and an independent watchdog. Target-facing pins remain inputs with internal pulls disabled, and USART reception is disabled. Firmware cannot receive a host command to alter the topology or clear a finding.

Tag bits qualify as an atomic bundle, while allocation and release strobes qualify independently. A candidate needs its initial sample plus three unchanged intervals. Five prior stable tag observations are required before an operation edge, together with raw/qualified tag agreement, a still-high selected raw strobe and absence of the opposite strobe in previous qualified, current qualified and raw states. GPIOA and GPIOB are read sequentially rather than latched together. Held strobes count once; narrow pulses can be missed.

Use a slow diagnostic adapter: with both strobes low, hold the tag for twelve nominal milliseconds, assert exactly one strobe for six, then hold both low for six. These are development margins, not measured capture bandwidth. If stretching the indications changes target scheduling enough to hide a race, the observation does not generalize to the uninstrumented product. Compare real waveforms and target logs before interpreting a result.

Interface checks precede topology checks. Fault bits are live interval split 1, orphan release 2, duplicate allocation 4, interface/setup ambiguity 8, acquisition gap 16, counter exhaustion 32 and watchdog startup failure 64. Simultaneous rising strobes count as two rejected indications rather than an invented order. WAIT ends only after a fully qualified quiet baseline; TRACK records activity. HALT is independent and preserves the last coherent model.

Every acquired sample updates a speculative copy. A checked counter exhausting rolls back the complete update before entering terminal fault. Millisecond wrap uses unsigned subtraction; repeated timestamps do nothing; a skipped sample halts rather than inventing continuous stability. After halt, uptime and transport-failure diagnostics may advance but semantic evidence freezes. The watchdog remains fed so policy failure is not intentionally erased by reboot.

The release predicate uses bounded neighboring-bit checks. It never consults cumulative uses or admission stamps. Those fields remain useful for conservation and sparse-history validation. The independent firmware test oracle instead removes the candidate from a Boolean occupancy array and counts connected components before and after. Matching that structurally different oracle guards against implementing the wrong topology while merely testing a duplicate formula.

## Companion application and evidence protocol

Run `python3 app/console.py` on Linux with Tk installed. No third-party Python packages, cloud account or network service are needed. Select a verified serial path, preferably under `/dev/serial/by-id/`, and choose New live. No arbitrary serial scanning occurs. A second connection is refused until disconnect. Terminal attributes are restored on close and setup failure where possible. Failed replacement connections preserve prior evidence. Reconnecting starts new host provenance; it neither resets MCU history nor establishes target emptiness.

Ledger displays occupancy, maximal live intervals, cumulative admissions, derived release totals, last-admission ordinals, findings and eligible release identities. All endpoints of all occupied intervals are shown. Eligibility describes retained observer state, especially after HALT, not permission to issue a target command. History shows up to 256 snapshots, including multiple records received together. Integrity shows source, replay/live provenance, compatibility, parser errors, reset information, freshness and freeze reasons. There is no green badge claiming that a target is secure.

Replay opens only a regular file of at most two MiB. FIFOs and devices are rejected without blocking, an incomplete trailing record counts as corruption, and empty or incompatible captures are rejected. Export creates a new mode-0600 JSON file and refuses overwrite and final-component symlinks. Metadata survives even without completed operations, and replay provenance survives disconnect. Exports are neither encrypted nor authenticated. Store them in an owner-controlled directory with an explicit retention schedule.

GD1 frames contain ASCII `GD1,type,decimal-fields`, an asterisk, four uppercase hexadecimal CRC digits and LF. CRC-16/CCITT-FALSE covers all bytes before the asterisk, with initial value 0xffff and polynomial 0x1021. B has one reset-flags field. P contains `[3,1,5,4,0,1]`: qualification intervals, nominal sample period, prior tag setup, identity count, nonwrapping topology selector and contract revision. P repeats approximately every second for late attachment and never acts as a reset record. B is attempted once at boot. S fields are:

    now levels valid halted faults phase active depth stable
    observed rounds attempts launched completed rejected gaps missed
    queued peak use0 use1 use2 use3 stamp0 stamp1 stamp2 stamp3 tx_fail

Launched counts accepted admissions. Completed counts accepted releases. Rounds counts closed nonempty occupancy episodes, not topology changes. Queued counts admissions while a peer was live, not a queue position. Admissions equal completed releases plus active population and the sum of per-tag uses. Attempts equal admissions plus releases plus rejected observations. Nonzero last-admission stamps are distinct and the latest ordinal remains represented even after its owner returns. These invariants protect against some malformed but checksum-valid records.

Sparse snapshots cannot reconstruct every hidden operation. The companion derives each tag's intervening releases from admission growth and occupancy change. A tag live at the earlier endpoint with zero derived releases was continuously occupied. If both immediate neighbors of an interior tag were continuously occupied, that interior tag cannot have returned, including a hidden return/reallocate cycle. A neighbor that actually returned and reentered is not assumed continuous. This is a necessary consistency bound, not a full search over hidden orderings, waveform timing or peak occupancy. Plausible sparse endpoints do not prove the actual hidden history was legal.

Status transmits approximately every hundred milliseconds if the UART is free. The bounded 768-byte UART buffer refuses overlapping submissions, services one ready byte per iteration and abandons a partial frame after a hundred-millisecond timeout rather than blocking acquisition. The parser resynchronizes on the complete GD1 marker. Rollback, contradictory duplicate timestamps, disappearing faults, changed halted evidence, long host reception pauses or excessive cumulative host/device drift freeze interpretation. Continuing TRACK must account for every elapsed acquired tick. HALT timestamps never make evidence live. Some missed resets remain indistinguishable without a persistent boot identity.

## Build, verification and physical acceptance

From this directory run `make -C firmware all test` with GNU Make, host GCC and Arm bare-metal GCC/newlib installed. Target artifacts are `firmware/build/bridge-drain.elf` and `.bin`, built for Cortex-M4 Thumb soft-float with warnings as errors. Build products are ignored by Git. Host tests use address and undefined-behavior sanitizers for the engine and undefined-behavior checks for serial and scheduler paths. Tests explore repeated operation words through depth eight against the independent occupied-component oracle, all occupancy masks, disconnected runs, mirrored endpoints, neighbor admission and release, singleton renewal, orphan/duplicate operations, raw ambiguity, gaps, wrap and transactional exhaustion.

Run `xvfb-run -a /usr/bin/python3 -m unittest discover -s tests -p 'test_*.py' -v` for companion and actual Tk event-loop tests. They exercise real C-encoder fixtures, checksum-valid impossible endpoints, legal sparse prefix pairs, serial attachment through Linux pseudo-terminals, terminal restoration, hangup, screens and private export. These are synthetic inputs, not physical GPIO or USB captures. `python3 -m compileall -q app tests tools` checks Python syntax. The attribution and length gate is `python3 tools/check_release.py`.

With KiCad 9 and Python bindings installed, `/usr/bin/python3 tools/generate_hardware.py` regenerates native symbols, schematic, routed board, project, manifest and saved XML netlist. `/usr/bin/python3 tools/check_hardware.py` runs ERC and DRC, exports a fresh netlist and compares reference, value, full footprint identity and every pad/net assignment across schematic, board and manifest. Automated checks supplement rather than replace visual schematic inspection and footprint review.

Before attaching any target, inspect the unpowered carrier for shorts, confirm resistor values and connector orientation, and verify harness continuity and the single common-ground arrangement. Check actual module jumpers, power selection and ST-LINK routing. Program with an appropriate ST-LINK tool after independently verifying the selected target. Inspect quiet policy/status output before enabling diagnostic signals. Successful target linking is not evidence that an MCU has been programmed.

Exercise interior rejection in both three-tag runs, endpoint release from full occupancy, disconnected singleton returns, unrestricted middle admission, immediate renewal, neighboring admission that revokes eligibility, neighbor release that restores it, orphan and duplicate events, raw overlap, acquisition loss and reset. Capture independent waveforms, compare event boundaries, measure input loading and timing, and test watchdog recovery. Record substitutions and module revision. Fabrication, electrical safety, mechanical packaging, ESD, EMC and regulatory qualification remain unverified until tested on the physical assembly.

A split finding is a reproducible diagnostic-contract contradiction. It is not proof of actual aperture corruption, physical erasure failure, exploitability or malicious intent. A clean record likewise does not establish those properties. Correlate findings with the adapter implementation and the owner's functional acceptance tests, preserve the pre-fault context, and report precisely which observed contract was evaluated.
