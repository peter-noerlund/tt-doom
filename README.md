# TT DOOM

TT DOOM is a port of DOOM for the SoC's in Tiny Tapeout.

The plan is to at least support the following:

* Imp SoC (TTSKY26d)
* TinyQV Asteroids (TTSKY25a)

## Optimization history

| Commit     | Demo 1 | Demo 2 | Demo 3 | Description                                                          |
|------------|-------:|-------:|-------:|----------------------------------------------------------------------|
| `a71bb6f3` |  0.150 |  0.147 |  0.148 | Reference with no optimization at all                                |
| `10691adf` |  0.279 |  0.268 |  0.269 | Use DOOM palette direcly, bypassing DOOM generic RGB conversion      |
| `6a765002` |  0.353 |  0.360 |  0.343 | Optimization of video encoding using looktables and a fast path      |
| `4d12516e` |  0.394 |  0.402 |  0.392 | Optimized version of `FixedMul`                                      |
| `b1629cc1` |  0.415 |  0.421 |  0.408 | Optimized version of `__mulsi3`                                      |
| `07cd14ad` |  0.455 |  0.461 |  0.447 | No global variables in draw loops                                    |
| `bea0501b` |  0.511 |  0.522 |  0.506 | Do not render invisible columns                                      |
| `afca50e8` |  0.524 |  0.534 |  0.519 | Faster memcpy/mmeset                                                 |
| `e329a7a4` |  0.539 |  0.547 |  0.532 | Skip invisible columns in `R_DrawMaskedColumn` and `R_DrawVisSprite` |
| `b0b649c7` |  0.542 |  0.551 |  0.535 | Skip range checks                                                    |
| `e1d72da8` |  0.570 |  0.576 |  0.559 | Removed global from `R_DrawSpan` loop                                |
| `fd83f2a6` |  0.661 |  0.666 |  0.634 | Skip rendering span on invisible lines                               |
| `736f4c6e` |  0.706 |  0.712 |  0.678 | Process 8 bits/loop in FixedMul                                      |
| `00fc0503` |  1.037 |  1.029 |  0.981 | Refactored to make entire engine run at reduced resolution           |
