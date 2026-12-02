# Cohort Once verification record

Author: jayis1.

## Maturity and scope

Build-validated firmware and companion; design-rule-validated passive carrier. Unbuilt engineering prototype, not hardware-validated. This run used standalone-owner execution with advisory review, not a full collective approval. No physical target was accessed, no MCU was programmed, and no fabricated assembly was measured. All diagnostic traces were synthetic.

## Executed gates

- Repository: jayis1/hacker-devices, configured remote default main. Started clean and ran `git pull --ff-only`; it reported already up to date at 385b01c97e76b80a5c2a0c98852be4840e3160d4. Device directories and README titles were inventoried before concept selection. Close Sealed Batch, Replay Sieve and Pair Overlap contracts were read. Repository-local distinction and platform provenance are documented in README.md.
- Test-first engine gate: compiling the new test before implementation failed because engine.h did not yet exist. After implementation, `make -C firmware all test` passed with warnings as errors.
- ARM target: arm-none-eabi GCC 14.2.1 20241119, Cortex-M4 Thumb soft-float, newlib nosys linking. ELF size output: text 3748 bytes, data 0 bytes, BSS 1692 bytes. Both ELF and binary were produced locally under ignored firmware/build.
- C policy oracle: 103,885 independently represented legal prefixes through operation depth nine, with all outgoing operations checked. AddressSanitizer and UndefinedBehaviorSanitizer enabled. Fresh joins after returns, reentry findings, singleton drain/reuse, ambiguity, acquisition gaps, transactional exhaustion, timer wrap and serializer bounds passed.
- Serial driver: host register-model bounds, busy refusal, timeout, timeout consumption, recovery and timer wrap passed. This is not a physical USART measurement.
- Main scheduler: production loop with controlled board functions passed lost-boot, periodic compatibility, late-attachment, transmission-timeout and watchdog-startup tests. These are host simulations, not hardware-in-the-loop tests.
- Python: 3.13.5. `python3 -m unittest discover -s tests -p test_app.py -v` passed all 11 tests. They cover real C-encoder fixtures, all sparse fixture endpoint pairs, checksum-valid disappearing cohort history, prohibited hidden renewal behind a continuous resident, permitted renewal after drain, compatibility, malformed framing, bounded replay, FIFO rejection, private no-overwrite export, acquisition freshness, reset and terminal freeze.
- GUI: `xvfb-run -a python3 tests/test_gui.py` passed actual Tk event-loop integration with real C frames delivered through a Linux pseudo-terminal. Ledger, History and Integrity tabs, reentry finding display, admission eligibility, replay, JSON export, terminal-attribute restoration, second-open refusal, failed /dev/null connection, reconnect clearing and hangup were exercised. No physical USB device was tested.
- CAD: KiCad CLI 9.0.2 and system pcbnew bindings generated native schematic, PCB, project, authored symbol library, XML netlist and connectivity manifest. `tools/check_hardware.py` reported zero ERC violations, zero DRC violations and zero unconnected items. Fresh schematic export, saved netlist, PCB and manifest matched for 14 components, 30 pads and 9 nets, including values and full footprint identities. No ERC/DRC exceptions were used.
- Visual review: exported the schematic as SVG and rendered it with rsvg-convert. Inspected ground-only J1, the four signal contacts of J2, four target signal/ground headers, labelled series/pulldown circuits and author/title block. Labels were readable without pin-number overlap. The optional CairoSVG renderer was unavailable; rsvg-convert completed the visual path instead.
- Content gate: README contains 3405 whitespace-delimited words. Production .c files contain 605 nonblank lines after comments are stripped; tests and headers are excluded. Firmware is substantive but intentionally reuses the established platform, as disclosed in README.md. Every deliverable contains jayis1 attribution in a format-appropriate field or comment. Generated build/cache files are ignored.
- Advisory read-only review found no blocking correctness issues in the firmware, companion contract or tests. Its one outstanding documentation finding was this then-missing verification record; this file resolves it. The owner performed the actual builds, GUI and CAD checks and remains responsible for publication.

Commands above are relative to cohort-once unless explicitly run from the repository root. Host compiler: GCC 14.2.0. Python uses standard-library modules including Tk, with no third-party runtime Python dependencies. CAD generation requires the installed KiCad libraries and bindings; Xvfb is only needed for headless GUI testing. The compiler and operating-system dependencies are externally installed rather than vendored.

## Limitations retained in the release

Endpoint checks are necessary consistency gates, not a proof of boot reachability or device authenticity. Sparse path search proves only that some legal ordering fits the observations and is deliberately bounded. Late attachment loses the earlier history. Some resets cannot be distinguished without persistent identity. Acquisition timing uses the uncalibrated HSI and separate GPIO port reads. The common-ground carrier has no isolation, dedicated ESD suppression, overvoltage protection, continuity sensing or irreversible output-disable hardware.

Fabrication, assembly, power sequencing, pin thresholds, connector orientation on the purchased module, calibrated bandwidth, watchdog behavior on silicon, grounding/loading, real-adapter mapping and actual security impact still require the physical validation procedure in README.md. Passing software and CAD checks does not make the prototype safe for arbitrary field equipment. Use only in an explicitly authorized low-energy development environment.
