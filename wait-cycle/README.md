# Wait Cycle — Two-Client Circular-Wait Evidence Bench

Author and creator: jayis1. Hardware revision A. Wire protocol CY1, contract revision 1. Original firmware, application and tests: GPL-2.0-only. Hardware tools: MIT. Original carrier design: CERN-OHL-S-2.0. Installed component libraries and manufacturer documents retain their own attribution and licenses.

Status: unbuilt engineering prototype. The package contains target-linked STM32 firmware, an executable Linux graphical companion and a routed native KiCad carrier. VERIFICATION.md records executed software and CAD checks. Fabrication, physical programming, electrical measurements, calibrated timing and real-target interoperability are not claimed. This device observes diagnostic indications; it does not prevent deadlock, arbitrate resources, provide a safety interlock or certify security.

## Purpose and practical utility

Wait Cycle investigates an availability failure that an acquisition-order observer can miss entirely: two clients hold different resources and each waits for the resource held by the other. Neither new acquisition completes, so a log that records only successful acquisition can stop just before the interesting evidence. An independent observer can retain the two opposing wait dependencies while the target's own reporting task is blocked.

The instrument consumes four deliberately slow, owner-provided diagnostic levels. HOLD_A means client A holds resource X. HOLD_B means client B holds resource Y. WAIT_A means A is waiting for Y. WAIT_B means B is waiting for X. A directed dependency A-to-B exists when WAIT_A and HOLD_B are qualified high; the opposite dependency exists when WAIT_B and HOLD_A are qualified high. Both dependencies together form the bounded two-client circular-wait condition. A client may wait without holding its own resource, and a one-sided wait is ordinary contention rather than a cycle.

A practical example is a development appliance with separate configuration and audit resources. The configuration worker retains its resource while requesting audit capacity; an error-handling worker retains audit capacity while waiting for configuration. A regression workload can expose the opposing dependencies without producing any successful descending acquisition. Wait Cycle records observed segments, cumulative qualified cycle observations, longest segment, current segment length and segments reaching a declared persistence threshold. Independently counted one-sided dependency observations provide context: extensive contention with no circular-wait indication is different from no observed contention at all.

The device cannot prove permanent deadlock. A timeout, preemption, cancellation, external recovery path or omitted third party may break the cycle. The persistent finding means at least one hundred consecutive qualified cycle observations, not proof that the system can never recover. Likewise, an adapter exporting stale wait flags can produce a false apparent cycle. The intended output is reproducible diagnostic evidence tied to a reviewed contract, not an automatic exploit verdict.

## Repository-local originality and reuse

The repository was pulled on its configured main branch before implementation. Device directories were listed, README introductions inventoried, and the complete closest contract, Lock Rank, inspected. Searches for deadlock, circular wait and wait-for references found Lock Rank's explicit exclusion of blocked requests, Lease Watch's discussion of a heartbeat surviving application deadlock, and Read Share's disclaimer that ownership compatibility is not deadlock detection. Writer Fence was also inspected as the platform source.

Lock Rank observes completed acquisitions across two ranks and can report ordering inversions. It cannot see the waits that never acquire anything. Writer Fence checks admission of readers ahead of pending exclusive work. Wait Cycle instead observes a fixed two-vertex wait-for graph and its retained observation segments; neither successful acquisition nor a scheduling preference is required. A trace holding both original resources and asserting both opposite waits is meaningful here even if every acquisition observer remains silent. Graph cycles and circular-wait analysis are established engineering concepts; no worldwide novelty or patentability is asserted.

The startup, register definitions, board driver, bounded serial transmitter, CRC implementation, carrier topology and desktop transport are reused from jayis1's existing Writer Fence platform. The cycle engine, CY1 schema, validation rules, fixtures and measurement interpretation are new. Reuse avoids inventing another untested MCU board for a question that needs only four inputs. Each project remains self-contained: this directory does not import a sibling at runtime, build time or application startup.

## Authorized use, attack surface and threat model

Use only on equipment you own or have explicit written authorization to assess. Scope must include diagnostic firmware changes, physical attachment, permitted workload, interruption risk, stop procedure and evidence retention. A general network-testing authorization does not automatically authorize opening equipment or changing firmware. Begin on an isolated development fixture with consequential outputs disconnected. Do not attach this unisolated prototype to production access controls, medical equipment, vehicles, machinery, mains-associated circuits or unidentified field wiring.

The assessed attack surface is availability at the interaction of security-sensitive resource holders and blocked requesters. Relevant defects include opposing lock order, blocking audit operations while retaining configuration locks, and recovery code that waits on the component it must release. The instrument generates no target workload and provides no exploit payload. An owner-approved test harness is responsible for safe stimulation. There is no radio, network service, target command channel, credential capture, covert persistence or cloud upload.

The diagnostic adapter must bind HOLD signals to effective ownership, not requests or optimistic intent. WAIT must mean an outstanding request for exactly the opposite named resource, not generic busy state or a request for some other object. Only the two designated clients and resources are represented. The instrument does not identify resource addresses, generations, recursion depth or transaction identities. If the target recycles a resource identity or changes the meaning of a wire, start a new experiment with a reviewed mapping rather than combining incompatible evidence.

The adapter, operator, firmware image, harness, purchased development module and workstation are trusted. A compromised target can fabricate all four indications. CRC detects accidental corruption, not authenticity. A workstation can forge or delete exports, and physical SWD access can replace firmware. There is no signed log, persistent boot identifier, secure element, encrypted storage or authenticated updater. Receive-only is a property of the supplied implementation, not an irreversible hardware data diode: replacement firmware could configure a GPIO as output.

## Hardware specifications and bill of materials

The compute module is an external ST NUCLEO-F401RE, MB1136 family, containing an STM32F401RET6 Cortex-M4 with 512 KiB flash and 96 KiB SRAM. The firmware uses nominal reset-default 16 MHz HSI, one-millisecond SysTick and USART2 transmission at 115200 baud, eight data bits, no parity and one stop bit. PA2 routes to the module's ST-LINK virtual COM bridge. USART reception is disabled. The purchased module supplies regulation, decoupling, reset circuitry, USB interface and local SWD programming.

The custom carrier is a passive, harness-connected 80 by 70 mm board, not a stacking shield. It has two copper layers, nominal 1.6 mm thickness, 0.3 mm tracks, 0.2 mm design clearance, through vias with 0.8 mm diameter and 0.4 mm drill, fourteen components and thirty pads across nine nets. There are no mounting holes or enclosure drawings. Provide a nonconductive tray, underside insulation, strain relief and short labeled leads. The schematic intentionally contains connectors and resistors rather than pretending that the external module's MCU and power circuitry are on this PCB.

| Reference | Quantity | Specification / purchasing candidate |
| --- | --- | --- |
| External module | 1 | NUCLEO-F401RE; verify purchased revision |
| R1, R3, R5, R7 | 4 | 100 kOhm, 1%, 0.25 W axial; Yageo MFR-25FBF52-100K |
| R2, R4, R6, R8 | 4 | 1 kOhm, 1%, 0.25 W axial; Yageo MFR-25FBF52-1K |
| J1, J3–J6 | 5 | 1x2 vertical 2.54 mm header; Samtec TSW-102-07-G-S |
| J2 | 1 | 1x4 vertical 2.54 mm header; Samtec TSW-104-07-G-S |
| Support/harness | 1 set | Insulated leads, labels, tray and strain relief |

Purchasing candidates are not current stock guarantees. Check supplier dimensions against DIN0207 resistor footprints with 7.62 mm lead spacing and the selected headers before ordering. There is no FPGA, battery, charger, radio, antenna, isolated supply, active sensor or actuator. Budget a conservative 5 V USB source capable of 500 mA for the complete development assembly, subject to the Nucleo manual's power-selection rules. This is a source allowance, not measured consumption or a USB compliance claim.

## Pin map and electrical limits

| Bit | Meaning | Target pin | MCU-side pin | Nucleo connection |
| --- | --- | --- | --- | --- |
| 0 | HOLD_A: A owns X | J3.1 | J2.1 | CN8 A0 / PA0 |
| 1 | HOLD_B: B owns Y | J4.1 | J2.2 | CN8 A1 / PA1 |
| 2 | WAIT_A: A waits for Y | J5.1 | J2.3 | CN8 A2 / PA4 |
| 3 | WAIT_B: B waits for X | J6.1 | J2.4 | CN8 A3 / PB0 |
| none | Common ground | J3–J6.2 | J1, both pins | Nucleo GND |

J1 is ground only; neither pin is a power input. J2 contains four signals and no ground pin. Connect a separate Nucleo ground lead to J1. Names ending in `_IN` are target-side nodes before the series resistors. Unsuffixed names are MCU-side nodes with pulldowns. Verify connector pin one and continuity rather than relying on wire colors or visual orientation.

Only known common-ground nominal zero-to-3.3 V push-pull outputs are supported. Each asserted input sees a nominal 101 kOhm resistive path to ground, excluding leakage and source impedance. Five-volt, negative, differential, 1.8 V, unknown-voltage and unreviewed open-drain interfaces are excluded. There is no isolation, qualified overvoltage clamp, surge protection, fuse, reverse-current blocker or hot-plug guarantee. A 1 kOhm series resistor is not a sufficient protection system. A disconnected wire tends low and can hide a dependency; it is not automatically detected as broken.

Power the observer before enabling target indications, and remove indications before observer power. Otherwise MCU input protection structures may back-power the module. USB ground is target ground. Independently measure ground compatibility, loading, logic thresholds, transition shape and sequencing before interpreting evidence. Stop if attaching the fixture changes target behavior, heats a part or causes unexpected resets. Authorization does not replace electrical qualification.

## Architecture and block diagram

```text
Owner-reviewed 3.3 V diagnostic adapter
 HOLD_A    HOLD_B    WAIT_A    WAIT_B
    |         |         |         |
 J3..J6: 1k series / 100k pulldown / common ground
    |         |         |         |
 J2 -> external NUCLEO-F401RE PA0, PA1, PA4, PB0
                   |
          independent input qualification
                   |
      WAIT_A & HOLD_B       WAIT_B & HOLD_A
          A -> B                B -> A
                   \           /
                   two-edge cycle
                          |
       segment ledger / persistence / continuity faults
                          |
            CY1 + CRC16 -> USART2 TX only
                          |
           ST-LINK USB -> Linux desktop
                          |
       Ledger / History / Integrity / private JSON
```

GPIOA and GPIOB are separate reads rather than an atomic external latch. The device is not a processor-speed bus analyzer or metastability detector. Start with twenty-millisecond diagnostic plateaus and deliberate neutral intervals; corroborate the adapter with an independent trace. Qualification can shift apparent ordering, and short pulses may never be sampled. No inference about exact electrical simultaneity, unseen transitions or calibrated elapsed time is justified.

## Firmware contract and decisions

Each input is independently qualified after a candidate sample and three subsequent unchanged one-millisecond intervals. Four matching samples establish a replacement. Previously qualified levels persist while a new candidate settles. This means a rejected raw glitch does not break a qualified cycle segment. The ledger counts qualified observations, not continuous raw electrical high time. At startup and after sampling loss, validity is empty until qualification completes.

Directed dependencies are evaluated independently from their own two qualified channels. Chatter on HOLD_A cannot prevent A-to-B coverage if HOLD_B and WAIT_A are settled. The blocked_a and blocked_b counters therefore need not share the fully qualified observed denominator. They must not be added as wall time: one observation may contribute to both. Full cycle evaluation requires all four channels valid. ready means full qualification, not an empty-resource baseline, prior ordering proof or permission to operate.

Every fully qualified cycle observation increments cycle_ticks. The first observation of each segment increments starts and sets run to one. Continuing observations increment run, update maximum if necessary and leave starts unchanged. Exactly when run reaches one hundred, long_cycles increments once and the persistent finding becomes sticky. The first later fully qualified noncycle observation increments ends and clears run and active. Initial attachment into an already-existing cycle is counted as a newly observed segment, not a newly created physical deadlock. No all-low baseline is required for this level-based measurement.

A skipped acquisition tick increments gaps and missed, abandons any active segment, invalidates qualification and starts a fresh qualification window. It does not treat the missing interval as either cycle time or recovery. A continuing physical cycle may therefore appear as two observed segments separated by an abandoned segment. Historical counts and findings remain. Duplicate calls at one timestamp do nothing. Ordinary unsigned timestamp wrap is supported; an entirely unseen full timer cycle cannot be detected from modular timestamps alone.

All semantic updates occur on a speculative ledger copy. If any counter would overflow, that sample is rolled back, the previous active segment is abandoned once, and the engine halts with retained counts. Conservation guarantees space for that abandonment because an active segment is not already closed. Halt clears validity, readiness, active and run. Later timestamps and saturating transmit-failure diagnostics may advance, but measurement counters remain fixed. Watchdog startup failure also halts before telemetry; it never produces a seemingly healthy first record.

The bare-metal startup installs a real vector table, copies initialized data, clears BSS and invokes the scheduler. The linker describes F401RE flash and SRAM and reserves stack headroom. There is no RTOS, dynamic allocation, filesystem or downloaded SDK. The serial driver copies into bounded storage, services at most one ready byte per call and abandons a blocked frame after one hundred nominal milliseconds. Acquisition runs before serial service. Firmware update and recovery use the purchased board's local ST-LINK/SWD facility; no remote update protocol is provided.

## Application and serial interface

Run `python3 wait-cycle/app/console.py` from the repository root on Linux with Python Tk installed. No pip dependencies or network service are needed. Enter the serial device and select New live. The app opens read-only at 115200 8N1, flushes queued input, refuses a second simultaneous connection and restores terminal attributes when possible. A failed open preserves existing evidence. A successful new session clears old measurements immediately. Disconnect retains provenance and history but removes live status.

Ledger displays fields, named findings and qualification coverage. History holds up to 256 accepted status snapshots. Integrity shows source, live/replay origin, reset observations, parser errors, compatibility, age and any frozen-session reason. Replay accepts a regular file limited to two MiB and rejects FIFOs and device nodes before reading. Export JSON creates a new mode-0600 file, refuses overwrite and final-path symlinks, and includes metadata even when no cycle occurred. These permissions are not encryption or protection against a compromised workstation.

CY1 is ASCII with a B, P or S record kind, decimal unsigned fields, an asterisk, four uppercase hexadecimal CRC digits and LF. CRC-16/CCITT-FALSE starts at FFFF, uses polynomial 1021 and covers the body preceding the asterisk. B reports MCU reset flags once. P reports `3,1,100,1`: qualification confirmations, nominal sample milliseconds, persistence observation threshold and contract revision. Policy repeats approximately every second for late attachment and never resets evidence. Status is offered approximately every hundred milliseconds, subject to boot/policy priority and transmitter occupancy.

Status fields are ordered as follows:

```text
now levels valid halted faults gaps missed ready observed
starts ends abandoned cycle_ticks run maximum long_cycles active
blocked_a blocked_b tx_fail
```

Fault bits 1, 2, 8, 16 and 32 mean observed cycle, persistent cycle, sample gap, counter exhaustion and watchdog unavailable; bit 4 is reserved and rejected. The central conservation law is starts = ends + abandoned + active. Every segment has at least one cycle observation. Cycle exposure cannot exceed either dependency's exposure or full qualification coverage. Encoder and companion enforce these conditions, segment bounds and threshold relationships. Sparse transition validation also bounds new exposure, maximum growth, abandonment and continuing-run accounting. These are necessary consistency checks, not a proof of every hidden history or message authenticity.

Live transport indication requires a compatible policy, open connection, two advancing status timestamps and recent progress. It does not imply nonhalted acquisition; that status is displayed separately. Duplicate timestamps do not refresh liveness. Contradictory duplicates, counter rollback, disappearing sticky flags, changed halted evidence or impossible growth freeze the session. A later boot frame also freezes rather than erases evidence. Without persistent boot identity some resets remain indistinguishable from forward traffic.

Reception pauses beyond one second require reconnecting to discard backlog. Cumulative host/device progress divergence uses a half-second allowance plus five percent of elapsed host time, with the additional allowance capped at half a second. Uncalibrated oscillator drift can trigger conservative reconnects. Initial transport latency remains unknown. Truncated frames resynchronize on the complete CY1 marker; malformed records increment errors. Replay checks partial tails at EOF and requires at least one compatible status. There is no retransmission or acknowledgment.

## Build and verification

Dependencies are GNU Make, Arm embedded GCC with newlib/nosys, native GCC, Python 3 and Tk, Xvfb for headless GUI tests, and KiCad 9 CLI/Python bindings with standard footprints. From the repository root:

```sh
make -C wait-cycle/firmware clean all test
xvfb-run -a /usr/bin/python3 -m unittest discover -s wait-cycle/tests -p test_app.py -v
/usr/bin/python3 wait-cycle/tools/check_hardware.py
python3 wait-cycle/tools/check_release.py
```

To regenerate CAD use `/usr/bin/python3 wait-cycle/tools/generate_hardware.py`. Build outputs, Python caches and KiCad local preferences are ignored. Tests use synthetic inputs, register models and the actual production C encoder; none is a hardware measurement. Engine tests compare every stable before/after input pair against an independent directed-adjacency oracle and exercise persistence boundaries, gaps, startup chatter, rejected glitches, wrap, invalid serialization and exhaustion. GUI tests run the real Tk event loop against Linux pseudo-terminals, exercising all screens, connection ownership, hangup, replay, exports and setup-failure restoration.

The CAD checker requires zero ERC/DRC violations and zero unconnected items, then compares every schematic reference/pin/net, value and footprint against the PCB and manifest. The rendered schematic should also be reviewed visually. Passive ERC cannot establish that an external supply, harness or target voltage is safe. Release checks mechanically verify substantive production C length, README length, required files, attribution and whitespace.

## Research workflow and remaining acceptance

A red team can use an approved workload to demonstrate opposing waits in an isolated development build. A penetration tester can attach the resulting evidence to an independently confirmed availability finding. A security researcher can compare lock-order fixes, timeout behavior and recovery paths without collecting application contents. Start with no indications, demonstrate each dependency separately, assert both holders and both waits, retain the condition across the persistence threshold, then withdraw one wait. Confirm that the observed cycle ends while the opposite dependency may remain. Repeat with a deliberately interrupted acquisition in a software fixture to understand abandonment semantics before interpreting a real capture.

Record target build, adapter source, mapping, observer revision, wiring, workload and independent trace alongside exports. Zero cycle findings do not establish deadlock freedom: other clients, resources, short pulses, false diagnostics, disconnected leads and unobserved periods remain outside coverage. A persistent finding does not establish irreversible deadlock or an exploitable denial of service. Retain plaintext evidence under the engagement's access and deletion policy; ordinary file deletion is not guaranteed secure erasure.

Before fabrication, review supplier drawings, footprint fit, board outline and pin orientation. After assembly inspect shorts and resistor values, program an isolated Nucleo, and exercise each input independently. Measure loading, thresholds, sequencing, clock error, watchdog recovery, cross-port skew and physical USB behavior. Fabrication, flashing, electrical bring-up, brownout, ESD/EMC, enclosure fit, thermal behavior and regulatory acceptance remain outstanding. Software and CAD checks are not a production-readiness certificate.

Manufacturer references: ST UM1724 for MB1136 Nucleo-64 boards, RM0368 for STM32F401 registers, and the STM32F401xD/xE datasheet. UM1724 specifies the F401RE analog-header mapping and the default ST-LINK USART routing; verify the purchased revision, including SB13/SB14 enabled and SB62/SB63 disabled for that route. Consult current errata before deployment. Reference URL: https://www.st.com/resource/en/user_manual/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf .
