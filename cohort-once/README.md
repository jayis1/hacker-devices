# Cohort Once — Drain-Bounded Identity Reentry Witness

Author and creator: jayis1. Hardware revision A. Wire protocol CO1, contract revision 1.

Status: unbuilt engineering prototype. This directory provides target-linked firmware, a working Linux graphical companion, tests and a routed passive KiCad carrier. Executed checks are recorded in VERIFICATION.md. No fabricated board, physical MCU programming, electrical measurements, calibrated timing or real-target interoperability is claimed. This instrument is an observer, not a memory allocator, protective interlock, access controller or proof of secure reclamation.

Original firmware, application and tests: GPL-2.0-only. Original CAD utilities: MIT. Original carrier design: CERN-OHL-S-2.0. Purchased modules, installed tools and standard KiCad footprint libraries retain their upstream provenance and licenses.

## Purpose and practical value

Cohort Once asks a narrow lifecycle question: does a resource identity enter more than once while its surrounding resource pool has remained continuously nonempty? Four exact resource identities are represented by two diagnostic tag bits. Separate allocation and release strobes describe committed target operations. The observer retains both current occupancy and the identities used since the most recent complete drain. Returning an individual resource does not erase its remembered participation. Only the return of the final resident opens a new cohort.

This matters for a class of bounded embedded designs that defer identity recycling until a quiescent pool boundary. Consider a gateway with four descriptors whose numeric handles are exposed to outstanding asynchronous callbacks. The owner may promise not to recycle a descriptor index while any old job remains in the pool. A cancellation path that frees an index directly into a reusable free list can violate that promise without ever allocating one index to two simultaneous owners. Conventional duplicate-occupancy checks miss the error because the old lifetime has already returned. Cohort Once retains the missing historical distinction.

A researcher can instrument committed descriptor transitions on a reduced development implementation, trigger normal cancellation or timeout workloads, and compare the external ledger with software logs. An authorized red team can demonstrate the consequences of premature recycling on an isolated training target without collecting credentials or protected memory. A penetration tester can use the same trace after remediation to distinguish an actual drain-boundary fix from merely delaying reuse for a few milliseconds. The device does not generate test workloads or exploit stale handles itself.

The contract is not universally appropriate. Many correct allocators intentionally reuse free identities while others remain busy, using generation numbers, references or other mechanisms to preserve safety. This instrument would flag those implementations because they do not claim its particular policy. Obtain the owner's explicit policy statement first. A clean record establishes only consistency of observed diagnostic declarations with the declared lifecycle rule, not freedom from use-after-free, stale DMA, race conditions, data leakage or incorrect callbacks.

## Exact contract and distinguishing examples

Start with all four target resources independently known to be free. Empty input strobes do not establish this premise. A first allocation opens a nonempty cohort. Any identity that has not yet appeared in this cohort may enter, regardless of earlier returns. An already active identity is a duplicate allocation. A vacant identity previously used in the current cohort is a reentry finding. Any active identity may return at any time and in any order. Returning a vacant identity is an orphan finding. When the pool becomes empty, the remembered membership clears atomically and every identity becomes eligible again.

For example, allocate zero, allocate one, release zero, allocate two is legal. Two is a new identity even though a return has already occurred. If the next operation allocates zero, it is rejected as reentry because one or two still anchors the same nonempty cohort. Instead release one and release two, then allocate zero: that is legal because complete drain ended the old cohort. Repeated singleton allocate-zero/release-zero episodes are also legal indefinitely. There is no lifetime quota, elapsed cooldown, numeric ordering, fairness condition, pair map or requirement to use all four identities.

A subtler example is allocate zero, allocate one, release zero, allocate two, release one, allocate three, release two. Only three remains, but zero, one and two are still unavailable for admission. Continuous nonemptiness carries the cohort forward even after the original residents have left. Thus a cohort is not a fixed set captured at its first admission, nor merely the set of currently present resources. It is an evolving occupancy episode with at-most-once participation. A legal episode contains at most four allocations and eventually can drain in any order.

Interface ambiguity has precedence over semantic interpretation. Simultaneous strobes cannot establish a meaningful operation order. A duplicate active identity has precedence over the reentry condition, because every active identity is necessarily already in the remembered cohort. On the first contradiction the observer halts, retaining the state before that rejected operation and counting the rejected indication. The target may have committed the operation anyway. Retained state explains the finding; it does not purport to represent the target after a contradiction.

## Repository originality and reuse

The configured jayis1/hacker-devices default branch was pulled before work. Device directories and README titles were inventoried, and the close Pair Overlap, Sealed Batch and Replay Sieve contracts were inspected. No worldwide novelty or patentability claim is made. The repository-local contribution is this distinct occupancy-derived cohort boundary and its identity-reentry test, together with the firmware, evidence model, counterexamples and operating procedure.

Sealed Batch forbids every new admission after the first return until full drain. Cohort Once permits fresh identities to join after returns; the trace zero-in, one-in, zero-out, two-in separates them. Replay Sieve uses an external session level and acceptance strobes; it neither reconstructs allocation/release occupancy nor derives session boundaries from continuous nonemptiness. Cohort Once cannot be reset by a separate session declaration. Pair Overlap requires partner co-residency before release and permits renewal alongside a resident partner. This design allows singleton release but rejects that renewal. Slot Alias's simultaneous ownership condition alone does not catch returned-identity reuse.

Startup, register definitions, serial transmission, CRC framing, input qualification, Tk transport and passive carrier topology reuse jayis1-authored Pair Overlap infrastructure. They are intentionally not presented as newly invented electrical techniques. New design-specific work includes cohort-history retention, admission eligibility, full-drain clearing, conservation bounds, independent admission-word tests and bounded companion path search. Internal UQ-prefixed symbols remain implementation details. CO1 is the compatibility boundary and is not interchangeable with sibling protocols. Every build and runtime dependency belonging to this project is local to this directory; no sibling source import is required.

## Threat model and authorized use

Use only on equipment you own or have explicit written authorization to assess. Scope should cover diagnostic firmware changes, physical enclosure access, common-ground wiring, approved workloads, interruption, recovery and retention of evidence. Application testing permission does not automatically authorize electrical attachment. Begin with an expendable, low-energy development target disconnected from production dependencies and hazardous actuators. Keep leads visible and labelled, and stop if connection changes the target's behavior.

The investigated attack surface is lifecycle bookkeeping around descriptor allocation, cancellation, timeout, completion and recycling. The trusted boundary includes the operator, diagnostic adapter, harness, MCU image and workstation. Tags must identify exactly four resources. Taking low bits of arbitrary handles or hashing larger populations into four values destroys the interpretation. The adapter must report actual committed operations in order, not intentions or callbacks that precede physical completion. A malicious or defective target can lie on every wire. Missing pulses can conceal operations without necessarily producing a sampler gap.

There is no credential capture, packet interception, radio transmission, autonomous exploitation, persistence mechanism or network listener. Serial input is read-only on the host and USART receive is disabled on the MCU. Nevertheless receive-only is a firmware property, not an irreversible hardware data diode: replacement firmware could drive the GPIO through the series resistors. Common ground and passive loading can still disturb equipment. CRC detects accidental corruption, not forgery. There is no authenticated device identity, signed evidence, encryption, secure boot, persistent boot identifier or remote update mechanism.

Do not connect this unisolated prototype to mains-referenced equipment, deployed access controls, medical devices, vehicles, moving machinery or unknown field wiring. Do not treat it as a safety monitor. Occupancy and timing metadata can still be sensitive; keep exports in engagement-controlled directories and apply the agreed retention policy. The author, jayis1, does not authorize unauthorized access, covert collection, destructive experiments or interference with third parties.

## Hardware specifications and pin map

The active module is ST NUCLEO-F401RE using STM32F401RET6, a Cortex-M4 with 512 KiB flash and 96 KiB SRAM. Firmware assumes reset-default nominal 16 MHz HSI, nominal one-millisecond SysTick and USART2 at 115200 baud, eight data bits, no parity and one stop bit. The module supplies regulation, decoupling, reset, USB, boot configuration, SWD and the ST-LINK virtual COM bridge. Those facilities are external purchased-board components, not omitted parts of a claimed standalone MCU motherboard.

The carrier is an 80 by 70 mm two-layer board, nominally 1.6 mm thick, with 0.3 mm tracks. It is cable connected rather than a mechanically stacking shield. Fourteen through-hole components supply thirty connected pads across nine named nets. There is no FPGA, radio, antenna, battery, charger, analog sensor, storage card, active level shifter, isolation or target power output. No enclosure or mounting holes are supplied; provide an insulated support, underside protection and cable strain relief.

| Reference | Part specification and purpose |
| --- | --- |
| R1, R3, R5, R7 | 100 kOhm, 1%, quarter-watt axial pulldowns |
| R2, R4, R6, R8 | 1 kOhm, 1%, quarter-watt axial series resistors |
| J1 | Vertical 1x2 2.54 mm header, both contacts ground |
| J2 | Vertical 1x4 2.54 mm header, MCU-side signal harness |
| J3–J6 | Vertical 1x2 2.54 mm headers, target signal then ground |
| External active module | ST NUCLEO-F401RE; verify purchased board revision |

Resistors use standard DIN0207 footprints with 7.62 mm lead spacing. Check purchased body dimensions, lead diameters and header mating orientation before fabrication. The generator uses installed standard KiCad footprint libraries and jayis1-authored passive symbols. Availability and prices have not been verified. This is a generic passive-component specification, not a requirement to substitute electrically incompatible package variants.

| Signal | Target contact | MCU contact | External module connection |
| --- | --- | --- | --- |
| TAG0 | J3.1 | J2.1 | CN8.1 / A0 / PA0 |
| TAG1 | J4.1 | J2.2 | CN8.2 / A1 / PA1 |
| ALLOCATE | J5.1 | J2.3 | CN8.3 / A2 / PA4 |
| RELEASE | J6.1 | J2.4 | CN8.4 / A3 / PB0 |

Each target header's second contact is ground. J2 contains no ground pin; separately connect Nucleo ground to J1. Both J1 contacts are ground, never supply. Every input passes through a 1 kOhm series resistor to the MCU node, with a 100 kOhm pulldown from that node to ground. A broken or disconnected input reads low and cannot be distinguished from an intentionally low signal.

Only known common-ground, nominal zero-to-3.3 V push-pull logic is supported. Five-volt, negative, differential, 1.8 V and arbitrary field interfaces are excluded. The resistors are not overvoltage protection, isolation or dedicated ESD suppression. Power the observer before enabling target outputs; disable those outputs before removing observer power. Check cable capacitance, leakage, ground offset and thresholds on the actual assembly. Never infer hot-plug safety from a passing design-rule check.

Power the external module through its supported ST-LINK USB arrangement. Reserve a conservative 5 V, 500 mA source allowance for the complete board and bridge, subject to the purchased board's jumper configuration and USB requirements. This allowance is not measured consumption. The carrier has no supply rail and cannot power the target. Consult ST UM1724 for connector and VCP routing, RM0368 for peripheral registers and the STM32F401xD/xE datasheet for electrical limits. Manufacturer entry point: https://www.st.com/en/evaluation-tools/nucleo-f401re.html . Verify all relevant board-revision details before attachment.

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
               qualification -> cohort/occupancy ledger
                              |
              CO1 CRC encoder -> USART2 TX -> ST-LINK
                              |
               Linux Tk Ledger / History / Integrity
                              |
                      private JSON evidence

The tag bits qualify as an atomic bundle, while each strobe qualifies independently. Three unchanged sample intervals after the candidate sample establish a qualified value. Five tag-setup observations are required before an operation edge, and raw and qualified tags must agree at the edge. An opposite raw strobe invalidates attribution rather than being ignored until it qualifies. Separate port reads mean PA and PB acquisition is not electrically simultaneous.

Use a slow diagnostic adapter: with both strobes low, hold the tag for twelve nominal milliseconds, assert exactly one strobe for six, then hold both low for six. These are conservative development margins, not measured bandwidth guarantees. The device cannot capture a high-speed bus, observe pulses shorter than its acquisition contract, or prove CPU instruction ordering. Startup with a held strobe waits for a fully qualified low-strobe baseline rather than inventing an allocation. The independent empty-pool premise still must be established by the operator.

The engine retains active membership, per-identity seen flags, cumulative use counts, admissions, releases, rejected attempts, overlap admissions, peak occupancy and completed occupancy episodes. Here queued means an admission while another resource was active, not a queue position. Rounds count completed nonempty occupancy episodes, not externally authenticated sessions. Conservation requires admissions equal releases plus current depth, and also equal rounds plus the current-nonempty indicator plus queued admissions. Each identity's uses cannot exceed completed rounds plus its current seen flag.

Every acquired update is speculative until all bounded increments succeed. Counter exhaustion rolls back the whole sample before entering terminal halt, preventing a half-cleared cohort on the final release. Timer wrap uses unsigned arithmetic. Duplicate calls at one timestamp do nothing. A missing acquired millisecond halts rather than interpolating a possible drain or forgetting historical membership. Interface, duplicate, orphan, reentry, acquisition-gap, exhaustion and watchdog-startup findings have separate terminal bits. The watchdog is fed while the diagnostic terminal state remains operational; it is not used to erase findings automatically.

The UART driver copies a bounded complete frame into static storage, refuses overlap with an active transmission, emits at most one byte per foreground call and abandons a stalled transmission after a bounded timeout. There is no dynamic allocation in firmware. The main loop sends a boot record once, a policy record periodically and status approximately every hundred milliseconds. Repeated policy records permit late attachment without pretending a new boot occurred. Startup and linker code place vectors, data and BSS explicitly and reserve stack headroom. GPIO inputs remain target-facing inputs in the supplied image.

## Wire interface and companion application

Each ASCII record begins CO1 and contains a record kind and comma-separated unsigned decimal fields, followed by an asterisk, four uppercase hexadecimal CRC digits and newline. CRC-16/CCITT-FALSE covers all bytes before the asterisk, with polynomial 0x1021 and initial 0xFFFF, without reflection or final XOR. B carries reset flags. P carries the exact compatibility tuple 3,1,5,4,1,1. S carries the ordered fields listed in app/contract.py: time, input and validity masks, terminal state, phase, occupancy, depth, setup, observation counters, lifecycle counters, diagnostics, uses, seen flags and transmission failures.

Start the desktop with `python3 app/console.py` from this directory. Python's standard-library Tk interface is appropriate here because the transport is a local Linux serial device and evidence should remain offline. No pip package, web service, cloud identity or mobile permission flow is needed. A Python installation with Tk and Linux serial-device access is required. Select the permitted device path, choose New live, and wait for a compatible periodic policy and advancing acquisition. A second connection is refused until the first is disconnected. Disconnect retains evidence and restores serial attributes when the device still exists.

The Ledger screen shows occupancy, cumulative uses, remembered cohort membership, eligible future admission identities and findings. History retains up to 256 accepted status snapshots. Integrity shows provenance, compatibility, parser errors, reset information, freshness and session-freeze reason. Eligible means eligible in retained observer state, not permission to command the target. HALT is always visible as terminal evidence, and advancing terminal timestamps do not mean acquisition resumed.

The companion validates field counts, unsigned bounds, CRC, conservation, fault context and per-identity cohort bounds. Across snapshots it derives per-tag allocations and releases, then searches for a compatible legal operation ordering including completed drains, peak occupancy and retained seen flags. The search permits at most twelve hidden operations and fifty thousand explored states; exceeding a budget freezes evidence instead of guessing. A compatible ordering is existential evidence, not reconstruction of the actual order. Endpoint invariants alone do not prove reachability from boot, especially when attaching late.

Live freshness requires device acquisition to advance, not merely serial bytes to arrive. Host/device elapsed-time divergence and long receive pauses freeze the session to avoid presenting backlog as current. Exact duplicate timestamps do not renew freshness; contradictory duplicate records, rollback, vanished sticky faults and changed terminal evidence are rejected. Without a persistent boot identifier some resets remain indistinguishable from forward traffic. This limitation must accompany exports and cannot be repaired by CRC.

Replay accepts bounded regular files up to two MiB and refuses devices or FIFOs. A partial trailing record is counted as corruption. Export JSON creates a new file exclusively with mode 0600, refuses overwrite and includes author jayis1, source, origin, connection state, compatibility, parser diagnostics, latest evidence and retained history. Export is a snapshot, not an unlimited streaming recorder. Protect raw recordings separately if a full history is required. Malformed input is counted and resynchronized at the complete CO1 marker; a later valid frame does not erase prior parser errors.

## Build, tests and reproducible checks

From this directory run `make -C firmware all test` to cross-link the Cortex-M4 binary and exercise host regressions. The Makefile uses arm-none-eabi GCC, newlib nosys linking, C11 and warnings as errors. Build products are under firmware/build and are ignored by Git. Run `python3 -m unittest discover -s tests -p test_app.py -v` for companion checks and `xvfb-run -a python3 tests/test_gui.py` for actual Tk event-loop and pseudo-terminal integration. These tests use synthetic diagnostic inputs, not a physical target.

The C oracle retains an ordered list of admitted identities since drain, independent of the production membership representation, and explores repeated operation words. Regressions separately cover new identities joining after returns, reentry rejection, singleton reuse after drain, counter-overflow rollback, ambiguous strobes, sample loss, timer wrap and serializer bounds. The GUI receives frames from the real C encoder through a Linux pseudo-terminal, tests all screens, replay, private export, failed connection, reconnection clearing and hangup. CRC-valid negative frames exercise impossible sparse histories rather than merely corrupt checksums.

Generate native CAD with `/usr/bin/python3 tools/generate_hardware.py`, using the system KiCad Python bindings. Run `/usr/bin/python3 tools/check_hardware.py` for ERC, DRC and exact reference/pin/net comparison among a fresh schematic XML export, PCB pads, saved netlist and connectivity manifest. Values and complete footprint identifiers are checked too. Render the schematic for visual review. Finally run `python3 tools/check_release.py` to check documentation length, substantive production C count, attribution and whitespace. Tool versions and executed results belong in VERIFICATION.md, not inferred success badges.

## Assembly and validation still required

Before ordering a board, inspect the schematic, layout, harness orientation and actual component dimensions. Verify the carrier unpowered with a meter: grounds must agree, every series path must match its intended channel, and no signal may be shorted to another. Then power the external module alone, confirm target-facing pins remain inputs, observe the periodic policy on its ST-LINK bridge and measure the actual logic thresholds and sample behavior using a benign signal fixture. No programming command is supplied as a substitute for checking the purchased board and programmer configuration.

Bring up one channel at a time with a current-limited, known-compatible source. Compare physical input waveforms, qualified edges, C telemetry and the desktop display. Exercise the distinguishing fresh-join and prohibited-reentry traces, then deliberately remove samples and disconnect serial transport. Measure grounding, loading, timing margin, watchdog recovery and power-sequencing effects before any engagement. Keep an independent waveform capture if operation ordering is material to the finding.

Fabrication acceptance, calibrated timing, electrical overstress behavior, ESD, regulatory compliance, target-adapter truthfulness and actual security impact remain outside software/CAD validation. The design is intentionally conservative about those limits. A useful report states the declared policy, exact diagnostic mapping, baseline evidence, observer image, accepted and rejected trace, integrity limitations and remaining physical checks rather than claiming that a passing ledger certifies the target.
