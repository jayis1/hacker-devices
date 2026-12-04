# Writer Fence verification

Author: jayis1.

This report covers recovered interrupted work from the same authorized device-design task. Verification was performed in standalone-owner mode; advisory peer reports are not independent acceptance tests. The destination is jayis1/hacker-devices, default branch main. No other repository was modified.

## Executed software checks

- `make -C writer-fence/firmware clean all test` passed with Arm GCC 14.2.1 and native GCC 14.2.0, using warnings as errors. The Cortex-M4 target linked and produced a binary: 3240 bytes text, zero initialized data, 1664 bytes BSS. This is cross-compilation, not execution on an STM32.
- The production engine/encoder host test passed under AddressSanitizer and UndefinedBehaviorSanitizer. It checks all 256 ordered stable input-vector pairs, legitimate reader sharing, pending-writer fencing, nonpreemptive incumbents, tied changes, overlap during unrelated chatter, qualification loss and baseline recovery, timestamp wrap, transactional exhaustion, and bounded serialization.
- Serial-driver host tests passed for bounds, timeout, recovery, and timestamp wrap. Scheduler tests passed for periodic late-attachment policy, one-shot boot reporting, and watchdog-failed startup.
- `xvfb-run -a /usr/bin/python3 -m unittest discover -s writer-fence/tests -p test_app.py -v` passed all nine tests with Python 3.13.5. The real C encoder supplies synthetic fixtures; the real Tk event loop receives them through Linux pseudo-terminals. Tests cover retained summaries, three screen tabs, replay, reconnect clearing, hangup, failed connection, duplicate/reset detection, invalid CRC-valid evidence, partial framing, freshness/backlog, private export, overwrite refusal, bounded files, and FIFO rejection.
- Review found that disconnect silently retained an incomplete final frame. A regression failed with zero errors instead of one before the fix. Disconnect now counts and clears the partial tail exactly once without discarding accepted evidence or its provenance. A separate injected-flush-failure test verifies restoration of terminal attributes after constructor failure.
- `python3 -m py_compile writer-fence/app/*.py` passed. No external Python package is required by the application.

## Executed hardware checks

`/usr/bin/python3 writer-fence/tools/check_hardware.py` passed with KiCad 9.0.2:

- Schematic electrical-rule check: zero violations.
- PCB design-rule check: zero violations and zero unconnected items.
- Fresh exported schematic netlist, saved netlist, PCB pads, and connectivity manifest agree: fourteen components, thirty pads, nine nets. Component values and footprint identifiers agree as well.
- The schematic was exported to PDF and SVG, rendered, and visually inspected. The four series-resistor/pulldown paths, signal headers, ground-only header, MCU-side header, net labels, and author/title block are legible and consistent with the documented harness.

These checks validate the authored passive carrier, not the external Nucleo's power configuration, target electrical compatibility, supplier dimensions, or manufacturing yield. Standard footprint geometry retains upstream provenance.

## Scope and release gates

Repository inventory covered 159 device README files including this recovered design. Writer-preference / pending-writer / reader-barging searches found only Writer Fence. The closest Read Share and Admission Priority contracts were read and compared: neither checks this combination of reader sharing and fresh-reader fencing by a pending writer. This is repository-local differentiation, not worldwide novelty.

`python3 writer-fence/tools/check_release.py` checks the README minimum of 2000 words, the minimum of 500 substantive production C lines after removing comments and blanks, required KiCad files, author attribution in every deliverable, private-key markers, and diff whitespace. The measured README has 3433 words; production C has 537 substantive lines, excluding headers and tests. Every authored deliverable credits jayis1. Build outputs, Python caches, and KiCad local preferences are ignored rather than published.

## Not physically verified

No board was fabricated; no MCU was flashed; no physical target or serial USB device was attached. All acquisition traces and PTY traffic in tests are synthetic and must not be described as measured captures. Electrical loading, ground offsets, thresholds, back-powering, oscillator accuracy, cross-port skew, brownout, watchdog behavior on silicon, enclosure fit, ESD, EMC, and regulatory suitability remain bench acceptance work. The README supplies the authorized-use limits and physical acceptance procedure. CRC and plausibility validation do not authenticate evidence or reconstruct every hidden sparse history. This release is an unbuilt engineering prototype, not a production-ready security enforcement device.
