# OrderBook-C – browser demo
Educational simulation recreated from the supplied slide deck, not the original repository. No real trading, exchange connections or money.

Open index.html directly in a browser. It contains a compiled WebAssembly copy of orderbook.c, so no compiler or server is required to view the demo. Upload index.html, orderbook.c, orderbook.wasm and README.md to the root of a GitHub repository, then enable Pages > Deploy from a branch > main > /(root).

Run worked example reproduces slide 5: #7 fills 60 @ 100.10 and 10 @ 100.20; #8 fills 40 @ 99.90. Limit/market orders, FIFO, cancellation, order pool and direct-indexed price ladder run in C. This demo uses a bounded direct ID lookup rather than the original hash table, up to 4096 active orders and 100000 submitted IDs before reset. It does not implement the original CLI, live random generator, reference engine, fuzz suite or benchmark results.

Rebuild with clang supporting wasm32:
```
clang --target=wasm32 -O2 -ffreestanding -fno-builtin -nostdlib -Wl,--no-entry -Wl,--export-all -Wl,--strip-all -o orderbook.wasm orderbook.c
```
If modifying C, also replace the base64 WASM string inside index.html with the new wasm binary encoded as base64.
