# WARBLE machine development

The machine lives at the repository root. Use the public [Open-XY SDK](https://github.com/etcetc000/open-xy) header APIs only. Consult the SDK's API, UX, build, profiling, and catalog guides before changing the interface or submitting a release. Preserve parameter order and mappings, the machine ID, and the MIT licence.

Run the SDK machine test and native compile; extend the tests for every behavioral change. Audio callbacks must not allocate, block, log, I/O, or call graphics. Preserve the fixed buffer bounds and per-send isolation. Read QA.md and confirm device testing before claiming hardware validation. The host CPU estimate is not a measured percentage; catalog draft/published entries require the complete hardware CPU record for the exact tagged commit, including peak and average. Keep firmware and build packages outside every checkout; no stock firmware or proprietary assets in Git. Device operations require explicit user authorization.
